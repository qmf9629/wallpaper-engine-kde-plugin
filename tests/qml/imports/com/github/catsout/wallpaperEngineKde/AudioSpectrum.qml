import QtQuick

QtObject {
    id: spectrum
    objectName: "fixtureAudioSpectrum"
    property bool active: false
    property int framesSent: 0
    signal frame(var audioArray)

    // Exercise the real QML wrapper and WebChannel with deterministic stereo data.
    property Timer frameTimer: Timer {
        interval: 10
        running: spectrum.active
        repeat: true
        onTriggered: {
            const values = [];
            for (let i = 0; i < 128; ++i) values.push(i / 128);
            ++spectrum.framesSent;
            spectrum.frame(values);
        }
    }
}
