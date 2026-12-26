#pragma once
#include <memory>
#include <string>

namespace sr {

enum class Sound { Jump, Land, Collect, Bounce, Fall, PortalOpen, Win, ExtraLife, Crumble, GameOver };

// This part of the code - Audio interface. The game only talks to this, so the irrKlang backend can
// be swapped for a silent one (no SDK installed, automated tests) without
// touching game code.
class IAudio {
public:
    virtual ~IAudio() = default;
    virtual void play(Sound sound) = 0;
    virtual void startAmbience() = 0;   // This part of the code - the music ("Lantern Waltz") and the wind, both looping
    virtual bool hasSound() const = 0;   // This part of the code - false when built without irrKlang (e.g. on a Mac)
    virtual void setMuted(bool muted) = 0;
    virtual bool isMuted() const = 0;
};

// This part of the code - The file each sound effect is stored in (inside assets/sounds/), shared by every backend.
const char* soundFileName(Sound sound);
constexpr Sound kAllSounds[] = {Sound::Jump,       Sound::Land, Sound::Collect,   Sound::Bounce,  Sound::Fall,
                                Sound::PortalOpen, Sound::Win,  Sound::ExtraLife, Sound::Crumble, Sound::GameOver};

// This part of the code - Returns the irrKlang implementation when built with SR_USE_IRRKLANG and the
// device opens (Windows, Linux), Apple's AVFoundation on macOS, otherwise a silent one.
std::unique_ptr<IAudio> createAudio(const std::string& soundDirectory);

} // This part of the code is for the namespace sr
