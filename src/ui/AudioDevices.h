#pragma once
#include <QAudioDevice>
#include <QMediaDevices>
#include "core/Settings.h"

namespace kl {

// Where KlipIt plays its own sounds (the clip beep and the video editor).
// "" in the settings means the Windows default.
inline QAudioDevice chosenOutput() {
    const QByteArray id = Settings::instance().s("audio.outputDevice").toUtf8();
    if (!id.isEmpty())
        for (const QAudioDevice &d : QMediaDevices::audioOutputs())
            if (d.id() == id) return d;
    return QMediaDevices::defaultAudioOutput();   // not set, or unplugged: the Windows default
}

} // namespace kl
