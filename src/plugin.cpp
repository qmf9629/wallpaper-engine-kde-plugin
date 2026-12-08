#include <QQmlExtensionPlugin>
#include <QQmlEngine>
#include <array>
#include "MpvBackend.hpp"
#include "SceneBackend.hpp"
#include "MouseGrabber.hpp"
#include "TTYSwitchMonitor.hpp"
#include "PluginInfo.hpp"
#include "FileHelper.hpp"
#include "GamemodeMonitor.hpp"
#include "WallpaperSyncBus.hpp"
#include "WallpaperEngineFollower.hpp"
#include "GlobalConfigStore.hpp"
#include "AudioSpectrum.hpp"
#include "Audio/AudioSpectrum.h"

constexpr std::array<uint, 2> WPVer { 1, 2 };

class Port : public QQmlExtensionPlugin {
    Q_OBJECT
    Q_PLUGIN_METADATA(IID QQmlExtensionInterface_iid)

public:
    void initializeEngine(QQmlEngine* engine, const char*) override {
        auto*      config    = wekde::GlobalConfigBackend::instance();
        const auto applyGain = [config] {
            wallpaper::audio::AudioSpectrumMonitor::SetGain(
                config->value(QStringLiteral("AudioResponseGain"), 1.0f).toFloat());
        };
        applyGain();
        QObject::connect(config,
                         &wekde::GlobalConfigBackend::changed,
                         engine,
                         [applyGain](const QString& key, const QVariant&) {
                             if (key == QStringLiteral("AudioResponseGain")) applyGain();
                         });
    }

    void registerTypes(const char* uri) override {
        if (strcmp(uri, "com.github.catsout.wallpaperEngineKde") != 0) return;
        qmlRegisterType<wekde::PluginInfo>(uri, WPVer[0], WPVer[1], "PluginInfo");
        qmlRegisterType<wekde::MouseGrabber>(uri, WPVer[0], WPVer[1], "MouseGrabber");
        qmlRegisterType<scenebackend::SceneObject>(uri, WPVer[0], WPVer[1], "SceneViewer");
        std::setlocale(LC_NUMERIC, "C");
        qmlRegisterType<mpv::MpvObject>(uri, WPVer[0], WPVer[1], "Mpv");
        qmlRegisterType<wekde::TTYSwitchMonitor>(uri, WPVer[0], WPVer[1], "TTYSwitchMonitor");
        qmlRegisterType<wekde::FileHelper>(uri, WPVer[0], WPVer[1], "FileHelper");
        qmlRegisterType<wekde::GamemodeMonitor>(uri, WPVer[0], WPVer[1], "GamemodeMonitor");
        qmlRegisterType<wekde::WallpaperSyncBus>(uri, WPVer[0], WPVer[1], "WallpaperSyncBus");
        qmlRegisterType<wekde::WallpaperEngineFollower>(
            uri, WPVer[0], WPVer[1], "WallpaperEngineFollower");
        qmlRegisterType<wekde::GlobalConfig>(uri, WPVer[0], WPVer[1], "GlobalConfig");
        qmlRegisterType<wekde::AudioSpectrum>(uri, WPVer[0], WPVer[1], "AudioSpectrum");
    }
};

#include "plugin.moc"
