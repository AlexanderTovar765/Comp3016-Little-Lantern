#pragma once
#include <memory>
#include <string>

#include "audio/Audio.h"

namespace sr {

// This part of the code - macOS sound (added for testing on a Mac): Apple's own AVFoundation, which is part of
// macOS rather than a third-party library. Only compiled on Apple; Windows uses irrKlang.
// Returns nullptr if the sound files can't be opened.
std::unique_ptr<IAudio> createMacAudio(const std::string& soundDirectory);

} // This part of the code is for the namespace sr
