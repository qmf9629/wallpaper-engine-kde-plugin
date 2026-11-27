#include <QtTest>

#include "AudioSpectrum.hpp"
#include "Audio/AudioSpectrum.h"

class AudioSpectrumTest : public QObject {
    Q_OBJECT

private slots:
    void sharedMonitorLifetime() {
        auto first  = wallpaper::audio::AudioSpectrumMonitor::Acquire();
        auto second = wallpaper::audio::AudioSpectrumMonitor::Acquire();
        QCOMPARE(first.get(), second.get());

        std::weak_ptr<wallpaper::audio::AudioSpectrumMonitor> monitor = first;
        first.reset();
        QVERIFY(! monitor.expired());
        second.reset();
        QVERIFY(monitor.expired());
    }

    void silentFallbackAndWebLifecycle() {
        // This target builds the monitor without desktop audio dependencies.
        // Web wallpapers must still receive silent frames with the same API.
        QVERIFY(! wallpaper::audio::AudioSpectrumMonitor::Available());
        wekde::AudioSpectrum bridge;
        QVERIFY(! bridge.available());
        QSignalSpy frames(&bridge, &wekde::AudioSpectrum::frame);
        QSignalSpy activeChanges(&bridge, &wekde::AudioSpectrum::activeChanged);
        QTest::qWait(80);
        QCOMPARE(frames.count(), 0);

        auto monitor = wallpaper::audio::AudioSpectrumMonitor::Acquire();
        std::weak_ptr<wallpaper::audio::AudioSpectrumMonitor> shared = monitor;
        bridge.setActive(true);
        bridge.setActive(true);
        QCOMPARE(activeChanges.count(), 1);
        monitor.reset();
        QVERIFY(! shared.expired());
        QTRY_VERIFY_WITH_TIMEOUT(frames.count() >= 2, 1000);
        const QVariantList frame = frames.last().first().toList();
        QCOMPARE(frame.size(), qsizetype(128));
        for (const QVariant& band : frame) QCOMPARE(band.toDouble(), 0.0);

        bridge.setActive(false);
        QVERIFY(shared.expired());
        QCOMPARE(activeChanges.count(), 2);
        const qsizetype stoppedCount = frames.count();
        QTest::qWait(80);
        QCOMPARE(frames.count(), stoppedCount);

        bridge.setActive(true);
        QTRY_VERIFY_WITH_TIMEOUT(frames.count() > stoppedCount, 1000);
    }
};

QTEST_GUILESS_MAIN(AudioSpectrumTest)
#include "tst_audiospectrum.moc"
