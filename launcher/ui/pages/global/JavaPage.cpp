// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Prism Launcher - Minecraft Launcher
 *  Copyright (c) 2022 Jamie Mansfield <jmansfield@cadixdev.org>
 *  Copyright (C) 2022 Sefa Eyeoglu <contact@scrumplex.net>
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * This file incorporates work covered by the following copyright and
 * permission notice:
 *
 *      Copyright 2013-2021 MultiMC Contributors
 *
 *      Licensed under the Apache License, Version 2.0 (the "License");
 *      you may not use this file except in compliance with the License.
 *      You may obtain a copy of the License at
 *
 *          http://www.apache.org/licenses/LICENSE-2.0
 *
 *      Unless required by applicable law or agreed to in writing, software
 *      distributed under the License is distributed on an "AS IS" BASIS,
 *      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *      See the License for the specific language governing permissions and
 *      limitations under the License.
 */

#include "JavaPage.h"
#include "BuildConfig.h"
#include "JavaCommon.h"
#include "java/JavaInstall.h"
#include "ui/dialogs/CustomMessageBox.h"
#include "ui/java/InstallJavaDialog.h"
#include "ui_JavaPage.h"

#include <QCheckBox>
#include <QDir>
#include <QFileDialog>
#include <QMessageBox>
#include <QStringListModel>
#include <QTabBar>
#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include "InstanceList.h"

#include "ui/dialogs/VersionSelectDialog.h"

#include "java/JavaInstallList.h"
#include "java/JavaUtils.h"

#include <FileSystem.h>
#include "Application.h"
#include "settings/SettingsObject.h"

JavaPage::JavaPage(QWidget* parent) : QWidget(parent), ui(new Ui::JavaPage)
{
    ui->setupUi(this);

    auto rust = new QWidget(this);
    auto form = new QFormLayout(rust);
    auto explanation = new QLabel(tr("Horizon · Minecraft en Rust (experimental)\n"
        "Elige la instancia que arrancará con Horizon. Usa su versión compatible de Minecraft.\n"
        "Sus mundos se guardan en una carpeta separada; los mods Java no se trasladan.\n"
        "El primer arranque importa los archivos de la instancia de Prism con JDK 25.\n"
        "Deja la instalación alternativa vacía para usar Prism."), rust);
    explanation->setWordWrap(true);
    form->addRow(explanation);
    auto instance = new QComboBox(rust);
    instance->addItem(tr("Desactivado — usar Java"), QString());
    for (int i = 0; i < APPLICATION->instances()->count(); ++i) {
        auto item = APPLICATION->instances()->at(i);
        instance->addItem(item->name(), item->id());
    }
    auto settings = APPLICATION->settings();
    const auto selected = settings->get("HorizonInstance").toString();
    const int index = instance->findData(selected);
    instance->setCurrentIndex(index < 0 ? 0 : index);
    form->addRow(tr("Instancia Horizon"), instance);
    auto fields = std::make_shared<QMap<QString, QLineEdit*>>();
    auto field = [this, rust, form, fields, settings](const QString& key, const QString& label, bool file) {
        auto row = new QWidget(rust);
        auto layout = new QHBoxLayout(row);
        layout->setContentsMargins(0, 0, 0, 0);
        auto edit = new QLineEdit(settings->get(key).toString(), row);
        auto browse = new QPushButton(tr("Elegir…"), row);
        layout->addWidget(edit, 1);
        layout->addWidget(browse);
        connect(browse, &QPushButton::clicked, this, [this, edit, file] {
            const auto path = file ? QFileDialog::getOpenFileName(this, tr("Seleccionar archivo"), edit->text())
                                   : QFileDialog::getExistingDirectory(this, tr("Seleccionar carpeta"), edit->text());
            if (!path.isEmpty()) edit->setText(path);
        });
        fields->insert(key, edit);
        form->addRow(label, row);
    };
    field("HorizonBinary", tr("Ejecutable horizon-client"), true);
    field("HorizonRoot", tr("Código / recursos de Horizon"), false);
    field("HorizonMinecraftDir", tr("Instalación alternativa (opcional)"), false);
    field("HorizonServerJar", tr("server.jar (solo alternativa)"), true);
    field("HorizonJavaHome", tr("Carpeta de JDK 25 (preparación)"), false);
    auto credits = new QLabel(tr("Motor: Horizon y sus colaboradores · MIT\nIntegración con Prism: David") +
        "<br><a href=\"https://github.com/horizon-rust/horizon\">github.com/horizon-rust/horizon</a>", rust);
    credits->setOpenExternalLinks(true);
    form->addRow(credits);
    saveHorizon = [instance, fields, settings] {
        settings->set("HorizonInstance", instance->currentData().toString());
        for (auto it = fields->cbegin(); it != fields->cend(); ++it) settings->set(it.key(), it.value()->text().trimmed());
    };
    ui->tabWidget->insertTab(0, rust, tr("Rust · Horizon"));
    ui->tabWidget->setCurrentIndex(0);

    if (BuildConfig.JAVA_DOWNLOADER_ENABLED) {
        ui->managedJavaList->initialize(new JavaInstallList(this, true));
        ui->managedJavaList->setResizeOn(2);
        ui->managedJavaList->selectCurrent();
        ui->managedJavaList->setEmptyString(tr("No managed Java versions are installed"));
        ui->managedJavaList->setEmptyErrorString(tr("Couldn't load the managed Java list!"));
    } else
        ui->tabWidget->tabBar()->hide();
}

JavaPage::~JavaPage()
{
    delete ui;
}

void JavaPage::retranslate()
{
    ui->retranslateUi(this);
}

bool JavaPage::apply()
{
    saveHorizon();
    ui->javaSettings->saveSettings();
    JavaCommon::checkJVMArgs(APPLICATION->settings()->get("JvmArgs").toString(), this);
    return true;
}

void JavaPage::on_downloadJavaButton_clicked()
{
    auto jdialog = new Java::InstallDialog({}, nullptr, this);
    jdialog->exec();
    ui->managedJavaList->loadList();
}

void JavaPage::on_removeJavaButton_clicked()
{
    auto version = ui->managedJavaList->selectedVersion();
    auto dcast = std::dynamic_pointer_cast<JavaInstall>(version);
    if (!dcast) {
        return;
    }
    QDir dir(APPLICATION->javaPath());

    auto entries = dir.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (auto& entry : entries) {
        if (dcast->path.startsWith(entry.canonicalFilePath())) {
            auto response = CustomMessageBox::selectable(this, tr("Confirm Deletion"),
                                                         tr("You are about to remove  the Java installation named \"%1\".\n"
                                                            "Are you sure?")
                                                             .arg(entry.fileName()),
                                                         QMessageBox::Warning, QMessageBox::Yes | QMessageBox::No, QMessageBox::No)
                                ->exec();

            if (response == QMessageBox::Yes) {
                FS::deletePath(entry.canonicalFilePath());
                ui->managedJavaList->loadList();
            }
            break;
        }
    }
}
void JavaPage::on_refreshJavaButton_clicked()
{
    ui->managedJavaList->loadList();
}
