#include <QtTest>
#include <algorithm>
#include <cmath>
#include <limits>

#include "Audio/AudioSpectrum.h"

using wallpaper::audio::AudioSpectrum;
using wallpaper::audio::AudioSpectrumMonitor;

class LiveAudioSpectrumTest : public QObject {
    Q_OBJECT

private slots:
    void gainUsesTheSameStereoCapture() {
        QVERIFY(AudioSpectrumMonitor::Available());
        const float originalGain = AudioSpectrumMonitor::Gain();
        const auto  restore      = qScopeGuard([originalGain] {
            AudioSpectrumMonitor::SetGain(originalGain);
        });
        auto        monitor      = AudioSpectrumMonitor::Acquire();
        auto        other        = AudioSpectrumMonitor::Acquire();
        QCOMPARE(monitor.get(), other.get());
        AudioSpectrumMonitor::SetGain(1.0f);
        const auto nonzero = [&] {
            const auto frame = monitor->latest();
            return *std::max_element(frame.left.begin(), frame.left.end()) > 0.001f ||
                   *std::max_element(frame.right.begin(), frame.right.end()) > 0.001f;
        };
        QTRY_VERIFY_WITH_TIMEOUT(nonzero(), 8000);

        int checked = 0;
        for (int attempt = 0; attempt < 100 && checked < 10; ++attempt) {
            AudioSpectrumMonitor::SetGain(1.0f);
            const auto raw = monitor->latest();
            AudioSpectrumMonitor::SetGain(3.0f);
            const auto amplified = other->latest();
            AudioSpectrumMonitor::SetGain(1.0f);
            const auto after = monitor->latest();
            // Retry if the recorder published a new FFT while reading.
            if (raw.left != after.left || raw.right != after.right) continue;
            for (size_t i = 0; i < 64; ++i) {
                QCOMPARE(amplified.left[i], std::min(raw.left[i] * 3.0f, 1.0f));
                QCOMPARE(amplified.right[i], std::min(raw.right[i] * 3.0f, 1.0f));
            }
            ++checked;
            QTest::qWait(25);
        }
        QCOMPARE(checked, 10);
        AudioSpectrumMonitor::SetGain(0.0f);
        const auto silent = monitor->latest();
        for (float value : silent.left) QCOMPARE(value, 0.0f);
        for (float value : silent.right) QCOMPARE(value, 0.0f);
        AudioSpectrumMonitor::SetGain(std::numeric_limits<float>::quiet_NaN());
        QCOMPARE(AudioSpectrumMonitor::Gain(), 1.0f);
    }
};

QTEST_GUILESS_MAIN(LiveAudioSpectrumTest)
#include "tst_audiospectrum_live.moc"
