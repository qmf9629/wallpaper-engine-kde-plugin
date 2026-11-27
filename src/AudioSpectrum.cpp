#include "AudioSpectrum.hpp"
#include "Audio/AudioSpectrum.h"
#include <algorithm>

using namespace wekde;
using wallpaper::audio::AudioSpectrumMonitor;

AudioSpectrum::AudioSpectrum(QObject* parent): QObject(parent) {
    m_timer.setInterval(33); // ~30 frames/s, plenty for bars
    m_timer.setTimerType(Qt::CoarseTimer);
    connect(&m_timer, &QTimer::timeout, this, &AudioSpectrum::tick);
}

AudioSpectrum::~AudioSpectrum() = default;

bool AudioSpectrum::available() const { return AudioSpectrumMonitor::Available(); }

void AudioSpectrum::setInterval(int ms) {
    ms = std::max(10, ms);
    if (ms == m_timer.interval()) return;
    m_timer.setInterval(ms);
    emit intervalChanged();
}

void AudioSpectrum::setActive(bool v) {
    if (v == m_active) return;
    m_active = v;
    if (m_active) {
        if (! m_capture) m_capture = AudioSpectrumMonitor::Acquire();
        m_timer.start();
    } else {
        m_timer.stop();
        m_capture.reset(); // releases the shared capturer when nobody else holds it
    }
    emit activeChanged();
}

void AudioSpectrum::tick() {
    if (! m_capture) return;
    const auto   sp = m_capture->latest();
    QVariantList out;
    out.reserve(static_cast<qsizetype>(sp.left.size() + sp.right.size()));
    for (float v : sp.left) out.append((double)v);
    for (float v : sp.right) out.append((double)v);
    emit frame(out);
}
