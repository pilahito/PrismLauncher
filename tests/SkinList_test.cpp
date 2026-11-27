// SPDX-License-Identifier: GPL-3.0-only
#include <QTest>
#include <QTemporaryDir>
#include <QImage>
#include "minecraft/auth/MinecraftAccount.h"
#include "minecraft/skins/SkinList.h"

class SkinListTest : public QObject {
    Q_OBJECT
private slots:
    void editedSkinIsImmediatelyAvailableAndKeepsSlimModel() {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        auto account = MinecraftAccount::createBlankMSA();
        const auto library = directory.filePath("library");
        SkinList skins(nullptr, library, account);
        QImage image(64, 64, QImage::Format_ARGB32);
        image.fill(Qt::blue);
        const auto source = directory.filePath("edited.PNG");
        QVERIFY(image.save(source, "PNG"));
        QString key;
        QVERIFY(skins.installSkin(source, {}, &key).isEmpty());
        QVERIFY(!key.isEmpty());
        auto skin = skins.skin(key);
        QVERIFY(skin);
        skin->setModel(SkinModel::SLIM);
        skins.updateSkin(skin);
        skins.save();
        SkinList reloaded(nullptr, library, account);
        QVERIFY(reloaded.skin(key));
        QCOMPARE(reloaded.skin(key)->getModel(), SkinModel::SLIM);
        QString second;
        QVERIFY(skins.installSkin(source, {}, &second).isEmpty());
        QVERIFY(second != key);
        QCOMPARE(skins.rowCount(), 2);
    }
    void pngWithWrongDimensionsIsRejected() {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        SkinList skins(nullptr, directory.filePath("library"), MinecraftAccount::createBlankMSA());
        QImage image(8, 8, QImage::Format_ARGB32);
        image.fill(Qt::red);
        const auto path = directory.filePath("invalid.png");
        QVERIFY(image.save(path));
        QVERIFY(!skins.installSkin(path).isEmpty());
        QCOMPARE(skins.rowCount(), 0);
    }
};

QTEST_MAIN(SkinListTest)
#include "SkinList_test.moc"
