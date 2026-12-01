/****************************************************************************
 *
 * (c) 2009-2019 QGROUNDCONTROL PROJECT <http://www.qgroundcontrol.org>
 *
 * QGroundControl is licensed according to the terms in the file
 * COPYING.md in the root of the source code directory.
 *
 *   @brief Custom QGCCorePlugin Implementation
 *   @author Gus Grubba <gus@auterion.com>
 */

#include <QtQml>
#include <QQmlEngine>
#include <QDateTime>
#include "QGCSettings.h"
#include "MAVLinkLogManager.h"

#include "CustomPlugin.h"

#include "MultiVehicleManager.h"
#include "QGCApplication.h"
#include "SettingsManager.h"
#include "AppMessages.h"
#include "QmlComponentInfo.h"
#include "QGCPalette.h"

QGC_LOGGING_CATEGORY(CustomLog, "CustomLog")

CustomFlyViewOptions::CustomFlyViewOptions(CustomOptions* options, QObject* parent)
    : QGCFlyViewOptions(options, parent)
{

}

// This custom build does not support conecting multiple vehicles to it. This in turn simplifies various parts of the QGC ui.
bool CustomFlyViewOptions::showMultiVehicleList(void) const
{
    return false;
}

// This custom build has it's own custom instrument panel. Don't show regular one.
bool CustomFlyViewOptions::showInstrumentPanel(void) const
{
    return false;
}

CustomOptions::CustomOptions(CustomPlugin*, QObject* parent)
    : QGCOptions(parent)
{
}

QGCFlyViewOptions* CustomOptions::flyViewOptions(void)
{
    if (!_flyViewOptions) {
        _flyViewOptions = new CustomFlyViewOptions(this, this);
    }
    return _flyViewOptions;
}

// Firmware upgrade page is only shown in Advanced Mode.
bool CustomOptions::showFirmwareUpgrade() const
{
    return qgcApp()->toolbox()->corePlugin()->showAdvancedUI();
}

// Normal QGC needs to work with an ESP8266 WiFi thing which is remarkably crappy. This in turns causes PX4 Pro calibration to fail
// quite often. There is a warning in regular QGC about this. Overriding the and returning true means that your custom vehicle has
// a reliable WiFi connection so don't show that warning.
bool CustomOptions::wifiReliableForCalibration(void) const
{
    return true;
}

CustomPlugin::CustomPlugin(QGCApplication *app, QGCToolbox* toolbox)
    : QGCCorePlugin(app, toolbox)
{
    _options = new CustomOptions(this, this);
    _showAdvancedUI = false;
}

CustomPlugin::~CustomPlugin()
{
}

void CustomPlugin::setToolbox(QGCToolbox* toolbox)
{
    QGCCorePlugin::setToolbox(toolbox);

    // Allows us to be notified when the user goes in/out out advanced mode
    connect(qgcApp()->toolbox()->corePlugin(), &QGCCorePlugin::showAdvancedUIChanged, this, &CustomPlugin::_advancedChanged);
}

void CustomPlugin::_advancedChanged(bool changed)
{
    // Firmware Upgrade page is only show in Advanced mode
    emit _options->showFirmwareUpgradeChanged(changed);
}

//-----------------------------------------------------------------------------
void CustomPlugin::_addSettingsEntry(const QString& title, const char* qmlFile, const char* iconFile)
{
    Q_CHECK_PTR(qmlFile);
    // 'this' instance will take ownership on the QmlComponentInfo instance
    _customSettingsList.append(QVariant::fromValue(
        new QmlComponentInfo(title,
                QUrl::fromUserInput(qmlFile),
                iconFile == nullptr ? QUrl() : QUrl::fromUserInput(iconFile),
                this)));
}

//-----------------------------------------------------------------------------
QVariantList&
CustomPlugin::settingsPages()
{
    if(_customSettingsList.isEmpty()) {
        _addSettingsEntry(tr("General"),     "qrc:/qml/GeneralSettings.qml",     "qrc:/res/gear-white.svg");
        _addSettingsEntry(tr("Comm Links"),  "qrc:/qml/LinkSettings.qml",        "qrc:/res/waves.svg");
        _addSettingsEntry(tr("Offline Maps"),"qrc:/qml/OfflineMap.qml",          "qrc:/res/waves.svg");
        _addSettingsEntry(tr("MAVLink"),     "qrc:/qml/MavlinkSettings.qml",     "qrc:/res/waves.svg");
        _addSettingsEntry(tr("Console"),     "qrc:/qml/QGroundControl/Controls/AppMessages.qml");
#if defined(QT_DEBUG)
        //-- These are always present on Debug builds
        _addSettingsEntry(tr("Mock Link"),   "qrc:/qml/MockLink.qml");
#endif
    }
    return _customSettingsList;
}

QGCOptions* CustomPlugin::options()
{
    return _options;
}

QString CustomPlugin::brandImageIndoor(void) const
{
    return QStringLiteral("/custom/img/CustomAppIcon.png");
}

QString CustomPlugin::brandImageOutdoor(void) const
{
    return QStringLiteral("/custom/img/CustomAppIcon.png");
}

bool CustomPlugin::overrideSettingsGroupVisibility(QString name)
{
    // We have set up our own specific brand imaging. Hide the brand image settings such that the end user
    // can't change it.
    if (name == BrandImageSettings::name) {
        return false;
    }
    return true;
}

// This allows you to override/hide QGC Application settings
bool CustomPlugin::adjustSettingMetaData(const QString& settingsGroup, FactMetaData& metaData)
{
    bool parentResult = QGCCorePlugin::adjustSettingMetaData(settingsGroup, metaData);

    if (settingsGroup == AppSettings::settingsGroup) {
        // This tells QGC than when you are creating Plans while not connected to a vehicle
        // the specific firmware/vehicle the plan is for.
        if (metaData.name() == AppSettings::offlineEditingFirmwareClassName) {
            metaData.setRawDefaultValue(QGCMAVLink::FirmwareClassPX4);
            return false;
        } else if (metaData.name() == AppSettings::offlineEditingVehicleClassName) {
            metaData.setRawDefaultValue(QGCMAVLink::VehicleClassMultiRotor);
            return false;
        }
    }

    return parentResult;
}

// This modifies QGC colors palette to match possible custom corporate branding
// ----------------------------------------------------------------------------
// AERONEXT ブランドパレット（https://aeronext.co.jp/ のサイトCSSより）
//   Navy        #004986  メインのブランドカラー（ロゴ・見出し）
//   Blue        #0047a8  リンク・強調
//   Sky         #1892eb  アクセント
//   Light Sky   #009aff / #3cc2fd / #71bcff  明るいアクセント
//   Text        #313131
//   Background  #ffffff / #f7f7f7 / #f0f7ff,  Border #d8d8d8
// 緑・黄・橙・赤などの状態表示色は安全上の意味を持つため、QGC 標準のままにする。
// ----------------------------------------------------------------------------
namespace {
namespace Aero {
    // Light テーマ
    constexpr const char *Navy       = "#004986";
    constexpr const char *Blue       = "#0047a8";
    constexpr const char *Sky        = "#1892eb";
    constexpr const char *LightSky   = "#009aff";
    constexpr const char *PaleSky    = "#3cc2fd";
    constexpr const char *IceBlue    = "#f0f7ff";
    constexpr const char *Text       = "#313131";
    constexpr const char *TextMuted  = "#a0a0a0";
    constexpr const char *Bg         = "#ffffff";
    constexpr const char *BgShade    = "#f7f7f7";
    constexpr const char *Border     = "#d8d8d8";
    // Dark テーマ（Navy を暗くした紺系）
    constexpr const char *DkWindow   = "#0a1a2b";
    constexpr const char *DkShade    = "#12304d";
    constexpr const char *DkShadeDk  = "#071421";
    constexpr const char *DkButton   = "#1a3d5f";
    constexpr const char *DkBorder   = "#3a6a96";
    constexpr const char *DkMuted    = "#7d8fa3";
    constexpr const char *DkDisabled = "#2a4561";
}

void setColors(QGCPalette::PaletteColorInfo_t &info,
               const char *lightEnabled, const char *lightDisabled,
               const char *darkEnabled,  const char *darkDisabled)
{
    info[QGCPalette::Light][QGCPalette::ColorGroupEnabled]  = QColor(lightEnabled);
    info[QGCPalette::Light][QGCPalette::ColorGroupDisabled] = QColor(lightDisabled);
    info[QGCPalette::Dark][QGCPalette::ColorGroupEnabled]   = QColor(darkEnabled);
    info[QGCPalette::Dark][QGCPalette::ColorGroupDisabled]  = QColor(darkDisabled);
}
} // namespace

void CustomPlugin::paletteOverride(QString colorName, QGCPalette::PaletteColorInfo_t& colorInfo)
{
    using namespace Aero;

    //                                         Light有効      Light無効     Dark有効       Dark無効
    if (colorName == QStringLiteral("window")) {
        setColors(colorInfo,                   Bg,           BgShade,      DkWindow,      DkWindow);
    } else if (colorName == QStringLiteral("windowTransparent")) {
        setColors(colorInfo,                   "#ccffffff",  "#ccffffff",  "#cc0a1a2b",   "#cc0a1a2b");
    } else if (colorName == QStringLiteral("windowShade")) {
        setColors(colorInfo,                   BgShade,      Border,       DkShade,       DkShade);
    } else if (colorName == QStringLiteral("windowShadeDark")) {
        setColors(colorInfo,                   Border,       "#bdbdbd",    DkShadeDk,     DkShadeDk);
    } else if (colorName == QStringLiteral("text")) {
        setColors(colorInfo,                   Text,         TextMuted,    "#ffffff",     DkMuted);
    } else if (colorName == QStringLiteral("windowTransparentText")) {
        setColors(colorInfo,                   Text,         TextMuted,    "#ffffff",     DkMuted);
    } else if (colorName == QStringLiteral("button")) {
        setColors(colorInfo,                   Bg,           Bg,           DkButton,      DkDisabled);
    } else if (colorName == QStringLiteral("buttonBorder")) {
        setColors(colorInfo,                   Blue,         Border,       DkBorder,      DkDisabled);
    } else if (colorName == QStringLiteral("buttonText")) {
        setColors(colorInfo,                   Text,         TextMuted,    "#ffffff",     DkMuted);
    } else if (colorName == QStringLiteral("buttonHighlight")) {
        setColors(colorInfo,                   Blue,         "#e4e4e4",    Sky,           DkDisabled);
    } else if (colorName == QStringLiteral("buttonHighlightText")) {
        setColors(colorInfo,                   "#ffffff",    Text,         "#ffffff",     DkMuted);
    } else if (colorName == QStringLiteral("primaryButton")) {
        setColors(colorInfo,                   Navy,         Border,       LightSky,      DkDisabled);
    } else if (colorName == QStringLiteral("primaryButtonText")) {
        setColors(colorInfo,                   "#ffffff",    TextMuted,    "#ffffff",     DkMuted);
    } else if (colorName == QStringLiteral("textField")) {
        setColors(colorInfo,                   Bg,           BgShade,      "#ffffff",     DkButton);
    } else if (colorName == QStringLiteral("textFieldText")) {
        setColors(colorInfo,                   Text,         TextMuted,    "#000000",     DkMuted);
    } else if (colorName == QStringLiteral("mapButton")) {
        setColors(colorInfo,                   Navy,         "#585858",    Navy,          "#585858");
    } else if (colorName == QStringLiteral("mapButtonHighlight")) {
        setColors(colorInfo,                   Sky,          "#585858",    LightSky,      "#585858");
    } else if (colorName == QStringLiteral("mapIndicator")) {
        setColors(colorInfo,                   Sky,          "#585858",    PaleSky,       "#585858");
    } else if (colorName == QStringLiteral("mapIndicatorChild")) {
        setColors(colorInfo,                   Blue,         "#585858",    Sky,           "#585858");
    } else if (colorName == QStringLiteral("colorBlue")) {
        setColors(colorInfo,                   Blue,         Blue,         LightSky,      LightSky);
    } else if (colorName == QStringLiteral("missionItemEditor")) {
        setColors(colorInfo,                   IceBlue,      "#585858",    DkShade,       DkShadeDk);
    } else if (colorName == QStringLiteral("toolStripHoverColor")) {
        setColors(colorInfo,                   "#71bcff",    "#9d9d9d",    Sky,           DkDisabled);
    } else if (colorName == QStringLiteral("groupBorder")) {
        setColors(colorInfo,                   Blue,         Border,       DkBorder,      DkDisabled);
    } else if (colorName == QStringLiteral("brandingPurple")) {
        // ツールバー左端のメインステータス背景などに使われるブランド色
        setColors(colorInfo,                   Navy,         Navy,         Navy,          Navy);
    } else if (colorName == QStringLiteral("brandingBlue")) {
        setColors(colorInfo,                   Sky,          PaleSky,      Sky,           PaleSky);
    } else if (colorName == QStringLiteral("toolbarBackground")) {
        // 4.4 系ではツールバー背景が不透明色
        setColors(colorInfo,                   Bg,           Bg,           DkWindow,      DkWindow);
    } else if (colorName == QStringLiteral("mapMissionTrajectory")) {
        setColors(colorInfo,                   PaleSky,      PaleSky,      PaleSky,       PaleSky);
    }
}

// We override this so we can get access to QQmlApplicationEngine and use it to register our qml module
QQmlApplicationEngine* CustomPlugin::createQmlApplicationEngine(QObject* parent)
{
    QQmlApplicationEngine* qmlEngine = QGCCorePlugin::createQmlApplicationEngine(parent);
    qmlEngine->addImportPath("qrc:/Custom/Widgets");
    return qmlEngine;
}
