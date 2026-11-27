// SPDX-License-Identifier: GPL-3.0-only
#pragma once

#include <QDir>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QTimer>
#include "Application.h"
#include "launch/LaunchTask.h"
#include "minecraft/PackProfile.h"
#include "minecraft/auth/AuthSession.h"
#include "minecraft/auth/AccountList.h"
#include "settings/SettingsObject.h"
#include "icons/IconList.h"
#ifdef Q_OS_WIN
#include <qt_windows.h>
#endif

// Adaptador de la Launch API 0.1 de Horizon. La sesión viaja solo por stdin.
class HorizonLaunch : public LaunchStep {
public:
    HorizonLaunch(LaunchTask* parent, AuthSessionPtr session)
        : LaunchStep(parent), m_session(std::move(session))
    {
        connect(&m_process, &QProcess::readyReadStandardOutput, this, [this] {
            const auto data = m_process.readAllStandardOutput();
            if (m_stage == ClientApi || m_stage == PrepareApi) m_output += data;
            else emit logLine(QString::fromUtf8(data), MessageLevel::Launcher);
        });
        connect(&m_process, &QProcess::readyReadStandardError, this, [this] {
            emit logLine(QString::fromUtf8(m_process.readAllStandardError()), MessageLevel::Launcher);
        });
        connect(&m_process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError error) {
            if (error == QProcess::FailedToStart) fail(tr("No se pudo iniciar Horizon: %1").arg(m_process.errorString()));
        });
        connect(&m_process, &QProcess::started, this, [this] {
            if (m_stage != Game) return;
            m_parent->setPid(m_process.processId());
            m_parent->instance()->setMinecraftRunning(true);
            QJsonObject session{{"name", m_session->player_name}, {"uuid", m_session->uuid},
                                {"access_token", m_session->access_token}, {"user_type", "msa"}};
            m_process.write(QJsonDocument(session).toJson(QJsonDocument::Compact));
            m_process.closeWriteChannel();
#ifdef Q_OS_WIN
            m_windowIcon = APPLICATION->icons()->getIcon("grass").pixmap(48, 48).toImage().toHICON();
            m_windowTimer.start(1000);
#endif
        });
        connect(&m_process, qOverload<int, QProcess::ExitStatus>(&QProcess::finished), this,
                [this](int code, QProcess::ExitStatus status) { finished(code, status); });
        m_timeout.setSingleShot(true);
#ifdef Q_OS_WIN
        connect(&m_windowTimer, &QTimer::timeout, this, [this] {
            EnumWindows([](HWND window, LPARAM data) -> BOOL {
                auto self = reinterpret_cast<HorizonLaunch*>(data);
                DWORD pid = 0;
                GetWindowThreadProcessId(window, &pid);
                if (pid != static_cast<DWORD>(self->m_process.processId()) || !IsWindowVisible(window) || GetWindow(window, GW_OWNER))
                    return TRUE;
                SetWindowTextW(window, L"Minecraft · Rust");
                DWORD_PTR result = 0;
                SendMessageTimeoutW(window, WM_SETICON, ICON_BIG, reinterpret_cast<LPARAM>(self->m_windowIcon), SMTO_ABORTIFHUNG, 100, &result);
                SendMessageTimeoutW(window, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(self->m_windowIcon), SMTO_ABORTIFHUNG, 100, &result);
                return TRUE;
            }, reinterpret_cast<LPARAM>(this));
        });
#endif
        connect(&m_timeout, &QTimer::timeout, this, [this] {
            m_process.kill();
            fail(tr("Horizon no respondió al consultar su interfaz de arranque."));
        });
    }

    ~HorizonLaunch() override {
        if (m_process.state() != QProcess::NotRunning) m_process.kill();
#ifdef Q_OS_WIN
        m_windowTimer.stop();
        if (m_windowIcon) DestroyIcon(m_windowIcon);
#endif
    }
    bool canAbort() const override { return true; }
    bool abort() override {
        m_timeout.stop();
        m_process.kill();
        fail(tr("Arranque de Horizon cancelado."));
        return true;
    }
    void executeTask() override {
        auto account = APPLICATION->accounts()->getAccountByProfileName(m_session->player_name);
        if (!account || !account->ownsMinecraft() || m_session->user_type != "msa" ||
            m_session->launchMode != LaunchMode::Normal || m_session->access_token.isEmpty()) {
            fail(tr("Horizon necesita una cuenta Microsoft con Minecraft Java y una sesión en línea."));
            return;
        }
        auto settings = APPLICATION->settings();
        m_root = settings->get("HorizonRoot").toString();
        m_binary = settings->get("HorizonBinary").toString();
        m_prepare = QDir(QFileInfo(m_binary).absolutePath()).filePath(
#ifdef Q_OS_WIN
            "horizon-prepare.exe"
#else
            "horizon-prepare"
#endif
        );
        if (!QFileInfo(m_binary).isFile() || !QFileInfo(m_prepare).isFile()) {
            fail(tr("Faltan horizon-client y/o horizon-prepare. Revisa sus rutas en Ajustes → Rust / Java."));
            return;
        }
        m_home = QDir(m_parent->instance()->instanceRoot()).absoluteFilePath("horizon");
        m_resources = QDir(m_home).filePath("resources");
        if (!QDir().mkpath(m_home)) { fail(tr("No se pudo crear la carpeta de Horizon.")); return; }
        m_process.setWorkingDirectory(m_home);
        start(ClientApi, m_binary, {"--launch-api"});
    }
    void proceed() override {
        if (!m_ready || m_done) return;
        m_ready = false;
        start(Game, m_binary, {"--resources", m_resources, "--game-dir", m_home, "--home", m_home, "--session-stdin"});
    }

private:
    enum Stage { ClientApi, PrepareApi, Check, Prepare, Recheck, Game };
    void start(Stage stage, const QString& program, const QStringList& arguments) {
        m_stage = stage;
        m_output.clear();
        m_process.start(program, arguments);
        if (stage == ClientApi || stage == PrepareApi) m_timeout.start(30000);
    }
    QStringList prepareArgs(const QStringList& arguments) const {
        return QStringList{"--root", m_root, "--output", m_resources} + arguments;
    }
    bool supports(const QJsonObject& api, const QStringList& required) {
        if (!api.value("launch_api").toString().startsWith("0.1.")) return false;
        QStringList options;
        for (const auto& value : api.value("options").toArray()) options << value.toObject().value("name").toString();
        for (const auto& name : required) if (!options.contains(name)) return false;
        return true;
    }
    void fail(const QString& message) {
        if (m_done) return;
        m_done = true;
#ifdef Q_OS_WIN
        m_windowTimer.stop();
#endif
        m_parent->setPid(-1);
        m_parent->instance()->setMinecraftRunning(false);
        emitFailed(message);
    }
    void finished(int code, QProcess::ExitStatus status) {
        m_timeout.stop();
        if (m_done) return;
        if (status != QProcess::NormalExit) { fail(tr("Horizon terminó inesperadamente.")); return; }
        if (m_stage == Game) {
#ifdef Q_OS_WIN
            m_windowTimer.stop();
#endif
            m_parent->setPid(-1);
            m_parent->instance()->setMinecraftRunning(false);
            if (code) fail(tr("Horizon terminó con el código %1. Consulta el registro de la instancia.").arg(code));
            else { m_done = true; emitSucceeded(); }
            return;
        }
        if (m_stage == ClientApi || m_stage == PrepareApi) {
            const auto api = QJsonDocument::fromJson(m_output).object();
            const QStringList required = m_stage == ClientApi
                ? QStringList{"--resources", "--game-dir", "--home", "--session-stdin"}
                : QStringList{"--root", "--output", "--check", "--prepare", "--complete", "--prism-dir", "--minecraft-dir", "--server-jar", "--java-home"};
            if (code || !supports(api, required)) { fail(tr("Esta compilación de Horizon no ofrece una Launch API compatible.")); return; }
            if (m_stage == ClientApi) { start(PrepareApi, m_prepare, {"--root", m_root, "--launch-api"}); return; }
            const auto version = m_parent->instance()->getPackProfile()->getComponentVersion("net.minecraft");
            if (api.value("minecraft").toString() != version) {
                fail(tr("Este Horizon necesita Minecraft %1; la instancia seleccionada usa %2.")
                     .arg(api.value("minecraft").toString(), version));
                return;
            }
            start(Check, m_prepare, prepareArgs({"--check"}));
            return;
        }
        if (m_stage == Check && code != 0) {
            auto settings = APPLICATION->settings();
            const auto minecraft = settings->get("HorizonMinecraftDir").toString();
            const auto server = settings->get("HorizonServerJar").toString();
            auto arguments = prepareArgs({"--prepare", "--complete"});
            if (minecraft.isEmpty()) {
                arguments << "--prism-dir" << QFileInfo(m_parent->instance()->instanceRoot()).absoluteFilePath();
            } else {
                if (!QDir(minecraft).exists() || !QFileInfo(server).isFile()) {
                    fail(tr("La instalación alternativa necesita una carpeta de Minecraft y un server.jar válidos."));
                    return;
                }
                arguments << "--minecraft-dir" << minecraft << "--server-jar" << server;
            }
            const auto java = settings->get("HorizonJavaHome").toString();
            if (!java.isEmpty()) arguments << "--java-home" << java;
            emit logLine(tr("Preparando Horizon con los archivos de tu copia de Minecraft…"), MessageLevel::Launcher);
            start(Prepare, m_prepare, arguments);
            return;
        }
        if (code) { fail(tr("No se han podido preparar los recursos de Horizon. Consulta el registro.")); return; }
        if (m_stage == Prepare) { start(Recheck, m_prepare, prepareArgs({"--check"})); return; }
        m_ready = true;
        emit readyForLaunch();
    }
    AuthSessionPtr m_session;
    QProcess m_process;
    QTimer m_timeout;
#ifdef Q_OS_WIN
    QTimer m_windowTimer;
    HICON m_windowIcon = nullptr;
#endif
    QByteArray m_output;
    QString m_root, m_binary, m_prepare, m_home, m_resources;
    Stage m_stage = ClientApi;
    bool m_ready = false, m_done = false;
};
