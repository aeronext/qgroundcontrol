#include "CustomPlugin.h"
#include "CustomSettings.h"
#include "PerimeterScanComplexItem.h"
#include "PerimeterScanPlanCreator.h"
#include "QGCLoggingCategory.h"
#include "QGCPalette.h"
#include "QGCMAVLink.h"
#include "AppSettings.h"
#include "SettingsManager.h"

#include <QtCore/QApplicationStatic>
#include <QtQml/QQmlApplicationEngine>
#include <QtQml/QQmlFile>

QGC_LOGGING_CATEGORY(CustomLog, "Custom.CustomPlugin")

Q_APPLICATION_STATIC(CustomPlugin, _customPluginInstance);

CustomFlyViewOptions::CustomFlyViewOptions(CustomOptions* options, QObject* parent)
    : QGCFlyViewOptions(options, parent)
{
    qCDebug(CustomLog) << this;
}

CustomOptions::CustomOptions(CustomPlugin *plugin, QObject *parent)
    : QGCOptions(parent)
    , _plugin(plugin)
    , _flyViewOptions(new CustomFlyViewOptions(this, this))
{
    Q_CHECK_PTR(_plugin);
}

/*===========================================================================*/

CustomPlugin::CustomPlugin(QObject *parent)
    : QGCCorePlugin(parent)
    , _options(new CustomOptions(this, this))
{
    qCDebug(CustomLog) << this;

    _showAdvancedUI = false;
    (void) connect(this, &QGCCorePlugin::showAdvancedUIChanged, this, &CustomPlugin::_advancedChanged);
}

QGCCorePlugin *CustomPlugin::instance()
{
    return _customPluginInstance();
}

void CustomPlugin::_advancedChanged(bool changed)
{
    // Firmware Upgrade page is only show in Advanced mode
    emit _options->showFirmwareUpgradeChanged(changed);
}

void CustomPlugin::registerCustomSettings(SettingsManager *settingsManager)
{
    settingsManager->registerCustomSettingsGroup(QStringLiteral("customSettings"), new CustomSettings());
}

void CustomPlugin::adjustSettingMetaData(const QString& settingsGroup, FactMetaData& metaData, bool &userVisible)
{
    QGCCorePlugin::adjustSettingMetaData(settingsGroup, metaData, userVisible);

    if (settingsGroup == AppSettings::settingsGroup) {
        // This tells QGC than when you are creating Plans while not connected to a vehicle
        // the specific firmware/vehicle the plan is for.
        if (metaData.name() == AppSettings::offlineEditingFirmwareClassName) {
            metaData.setRawDefaultValue(QGCMAVLink::FirmwareClassPX4);
            userVisible = false;
            return;
        } else if (metaData.name() == AppSettings::offlineEditingVehicleClassName) {
            metaData.setRawDefaultValue(QGCMAVLink::VehicleClassMultiRotor);
            userVisible = false;
            return;
        }
    }
}

// ----------------------------------------------------------------------------
// AERONEXT ブランドパレット（https://aeronext.co.jp/ のサイトCSSより）
//   Navy        #004986  メインのブランドカラー（ロゴ・見出し）
//   Blue        #0047a8  リンク・強調
//   Sky         #1892eb  アクセント
//   Light Sky   #009aff / #3cc2fd / #71bcff  明るいアクセント
//   Text        #313131
//   Background  #ffffff / #f7f7f7 / #f0f7ff,  Border #d8d8d8
// エラー・警告・成功・緑/黄/橙/赤などの状態表示色は安全上の意味を持つため、QGC 標準のままにする。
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
    constexpr const char *TextSub    = "#707070";
    constexpr const char *TextMuted  = "#a0a0a0";
    constexpr const char *Bg         = "#ffffff";
    constexpr const char *BgShade    = "#f7f7f7";
    constexpr const char *Border     = "#d8d8d8";
    // Dark テーマ（Navy を暗くした紺系）
    constexpr const char *DkWindow   = "#0a1a2b";
    constexpr const char *DkPanel    = "#0f2338";
    constexpr const char *DkCard     = "#12304d";
    constexpr const char *DkInset    = "#071421";
    constexpr const char *DkBorder   = "#3a6a96";
    constexpr const char *DkSubtle   = "#1d3a57";
    constexpr const char *DkText     = "#e8eef5";
    constexpr const char *DkTextSub  = "#9fb3c8";
    constexpr const char *DkMuted    = "#5f7690";
    constexpr const char *DkDisabled = "#2a4561";
    constexpr const char *DkAccentBg = "#0d3358";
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

void CustomPlugin::paletteOverride(const QString &colorName, QGCPalette::PaletteColorInfo_t& colorInfo)
{
    using namespace Aero;

    // clang-format off
    //                                         Light有効      Light無効     Dark有効       Dark無効
    if (colorName == QStringLiteral("window")) {
        setColors(colorInfo,                   BgShade,      BgShade,      DkWindow,      DkWindow);
    } else if (colorName == QStringLiteral("windowTransparent")) {
        setColors(colorInfo,                   "#ccf7f7f7",  "#ccf7f7f7",  "#cc0a1a2b",   "#cc0a1a2b");
    } else if (colorName == QStringLiteral("windowPanel")) {
        setColors(colorInfo,                   Bg,           Bg,           DkPanel,       DkPanel);
    } else if (colorName == QStringLiteral("windowCard")) {
        setColors(colorInfo,                   IceBlue,      BgShade,      DkCard,        DkCard);
    } else if (colorName == QStringLiteral("windowInset")) {
        setColors(colorInfo,                   Bg,           BgShade,      DkInset,       DkInset);
    } else if (colorName == QStringLiteral("borderSubtle")) {
        setColors(colorInfo,                   Border,       "#e8e8e8",    DkSubtle,      DkInset);
    } else if (colorName == QStringLiteral("textPrimary")) {
        setColors(colorInfo,                   Text,         TextMuted,    DkText,        DkMuted);
    } else if (colorName == QStringLiteral("textSecondary")) {
        setColors(colorInfo,                   TextSub,      TextMuted,    DkTextSub,     DkMuted);
    } else if (colorName == QStringLiteral("accent")) {
        // 選択中ボタン・強調表示
        setColors(colorInfo,                   Blue,         "#e4e4e4",    Sky,           DkDisabled);
    } else if (colorName == QStringLiteral("accentSubtle")) {
        setColors(colorInfo,                   IceBlue,      BgShade,      DkAccentBg,    DkPanel);
    } else if (colorName == QStringLiteral("accentText")) {
        setColors(colorInfo,                   "#ffffff",    Text,         "#ffffff",     DkMuted);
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
        setColors(colorInfo,                   IceBlue,      "#585858",    DkCard,        DkInset);
    } else if (colorName == QStringLiteral("toolStripHoverColor")) {
        setColors(colorInfo,                   "#71bcff",    "#9d9d9d",    Sky,           DkDisabled);
    } else if (colorName == QStringLiteral("brandPrimary")) {
        // ツールバー左端のメインステータス背景などに使われるブランド色
        setColors(colorInfo,                   Navy,         Navy,         Navy,          Navy);
    } else if (colorName == QStringLiteral("brandAccent")) {
        setColors(colorInfo,                   Sky,          PaleSky,      Sky,           PaleSky);
    } else if (colorName == QStringLiteral("mapMissionTrajectory")) {
        setColors(colorInfo,                   PaleSky,      PaleSky,      PaleSky,       PaleSky);
    }
    // clang-format on
}

QQmlApplicationEngine* CustomPlugin::createQmlApplicationEngine(QObject* parent)
{
    _qmlEngine = QGCCorePlugin::createQmlApplicationEngine(parent);
    _qmlEngine->addImportPath("qrc:/qml/Custom/Widgets");
    _qmlEngine->addImportPath("qrc:/qml/Custom/Plan");
    // TODO: Investigate _qmlEngine->setExtraSelectors({"custom"})

    _urlInterceptor = new CustomOverrideInterceptor();
    _qmlEngine->addUrlInterceptor(_urlInterceptor);

    return _qmlEngine;
}

void CustomPlugin::destroyQmlApplicationEngine(QQmlApplicationEngine *qmlEngine)
{
    if (qmlEngine && (qmlEngine == _qmlEngine)) {
        qmlEngine->removeUrlInterceptor(_urlInterceptor);
        delete _urlInterceptor;
        _urlInterceptor = nullptr;
        _qmlEngine = nullptr;
    }

    QGCCorePlugin::destroyQmlApplicationEngine(qmlEngine);
}

/*===========================================================================*/

CustomOverrideInterceptor::CustomOverrideInterceptor()
    : QQmlAbstractUrlInterceptor()
{

}

QUrl CustomOverrideInterceptor::intercept(const QUrl &url, QQmlAbstractUrlInterceptor::DataType type)
{
    switch (type) {
    case QQmlAbstractUrlInterceptor::QmlFile:
    case QQmlAbstractUrlInterceptor::UrlString:
        if (url.scheme() == QStringLiteral("qrc")) {
            const QString origPath = url.path();
            const QString overrideRes = QStringLiteral(":/Custom%1").arg(origPath);
            if (QFile::exists(overrideRes)) {
                const QString relPath = overrideRes.mid(2);
                QUrl result;
                result.setScheme(QStringLiteral("qrc"));
                result.setPath('/' + relPath);
                return result;
            }
        }
        break;
    default:
        break;
    }

    return url;
}

/*===========================================================================*/

QVariantList CustomPlugin::complexMissionItemNames(Vehicle *vehicle)
{
    // Start with the standard set, then append our custom item.
    QVariantList items = QGCCorePlugin::complexMissionItemNames(vehicle);

    QVariantMap entry;
    entry[QStringLiteral("canonicalName")]  = QString(PerimeterScanComplexItem::canonicalName);
    entry[QStringLiteral("translatedName")] = PerimeterScanComplexItem::tr(PerimeterScanComplexItem::canonicalName);
    items.append(entry);

    return items;
}

ComplexMissionItem *CustomPlugin::createComplexMissionItem(const QString &complexItemType,
                                                            PlanMasterController *masterController,
                                                            bool flyView,
                                                            const QString &kmlOrShpFile)
{
    if (complexItemType == PerimeterScanComplexItem::canonicalName
            || complexItemType == PerimeterScanComplexItem::jsonComplexItemTypeValue) {
        return new PerimeterScanComplexItem(masterController, flyView, kmlOrShpFile);
    }
    // Fall back to the built-in factory for all standard item types.
    return QGCCorePlugin::createComplexMissionItem(complexItemType, masterController, flyView, kmlOrShpFile);
}

QList<PlanCreator *> CustomPlugin::planCreators(PlanMasterController *planMasterController)
{
    // Start with the standard creators, then add ours.
    QList<PlanCreator *> creators = QGCCorePlugin::planCreators(planMasterController);
    creators.append(new PerimeterScanPlanCreator(planMasterController));
    return creators;
}
