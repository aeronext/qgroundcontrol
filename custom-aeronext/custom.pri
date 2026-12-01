message("Adding Custom Plugin")

#-- Version
#   本家 QGC と同じバージョン表記（git describe の v4.4.5 系）をそのまま使う。
#   ただしタグ v4.4.5-aeronext.N からは VERSION = 4.4.5.aeronext が作られ、Windows の
#   リソース(.rc)のバージョンは数値のみのためビルドが失敗する。数値の 3 桁だけを残す。
VERSION = $$section(VERSION, ".", 0, 2)

# ArduPilot 機も使うため、本家サンプルにある APM 無効化（QGC_DISABLE_APM_*）は行わない。
# 無効化すると ArduPilot 機が汎用プラグイン扱いになり「Guided mode not supported by Vehicle.」になる。

# PX4 機も本家と同じ動作にするため、PX4 プラグインファクトリも無効化しない
# （本家サンプルの独自ファクトリは飛行モードを Hold/RTL/Mission に絞るなどの見本用の挙動だった）。

# Branding

DEFINES += CUSTOMHEADER=\"\\\"CustomPlugin.h\\\"\"
DEFINES += CUSTOMCLASS=CustomPlugin

TARGET   = NextControl
DEFINES += QGC_APPLICATION_NAME='"\\\"NextControl\\\""'

DEFINES += QGC_ORG_NAME=\"\\\"qgroundcontrol.org\\\"\"
DEFINES += QGC_ORG_DOMAIN=\"\\\"org.qgroundcontrol\\\"\"

QGC_APP_NAME        = "NextControl"
QGC_BINARY_NAME     = "NextControl"
QGC_ORG_NAME        = "AERONEXT"
QGC_ORG_DOMAIN      = "jp.co.aeronext"
QGC_ANDROID_PACKAGE = "jp.co.aeronext.nextcontrol"
QGC_APP_DESCRIPTION = "NextControl"
QGC_APP_COPYRIGHT   = "Copyright (C) 2020 QGroundControl Development Team. All rights reserved."

# Our own, custom resources
RESOURCES += \
    $$PWD/custom.qrc

QML_IMPORT_PATH += \
   $$PWD/res

# Our own, custom sources
SOURCES += \
    $$PWD/src/CustomPlugin.cc \

HEADERS += \
    $$PWD/src/CustomPlugin.h \

INCLUDEPATH += \
    $$PWD/src \

#-------------------------------------------------------------------------------------
# AERONEXT アイコン（qgroundcontrol.pro の既定値をここで上書きする）

MacBuild {
    ICON = $$PWD/res/icons/custom_qgroundcontrol.icns
}

WindowsBuild {
    RC_ICONS                    = $$PWD/deploy/windows/WindowsQGC.ico
    QGC_INSTALLER_ICON          = $$system_path($$PWD/deploy/windows/WindowsQGC.ico)
    QGC_INSTALLER_HEADER_BITMAP = $$system_path($$PWD/deploy/windows/installheader.bmp)
}
