#include "audio/Audio.h"

#include <cstdio>
#include <string>
#include <utility>

#ifdef SR_USE_IRRKLANG
#include <irrKlang.h>
#elif defined(SR_USE_MAC_AUDIO)
#include "audio/MacAudio.h"
#endif

namespace sr {

const char* soundFileName(Sound s) {
    switch (s) {
    case Sound::Jump:       return "jump.wav";
    case Sound::Land:       return "land.wav";
    case Sound::Collect:    return "collect.wav";
    case Sound::Bounce:     return "bounce.wav";
    case Sound::Fall:       return "fall.wav";
    case Sound::PortalOpen: return "portal.wav";
    case Sound::Win:        return "win.wav";
    case Sound::ExtraLife:  return "extra_life.wav";
    case Sound::Crumble:    return "crumble.wav";
    case Sound::GameOver:   return "game_over.wav";
    }
    return "";
}

namespace {


class SilentAudio final : public IAudio {
public:
    void play(Sound) override {}
    void startAmbience() override {}
    bool hasSound() const override { return false; }
    void setMuted(bool muted) override { m_muted = muted; }
    bool isMuted() const override { return m_muted; }

private:
    bool m_muted = false;
};

#ifdef SR_USE_IRRKLANG
class IrrKlangAudio final : public IAudio {
public:
    IrrKlangAudio(irrklang::ISoundEngine* engine, std::string dir) : m_engine(engine), m_dir(std::move(dir)) {
        // This part of the code - Preload so the first play of each effect has no disk hitch.
        for (Sound s : {Sound::Jump, Sound::Land, Sound::Collect, Sound::Bounce, Sound::Fall, Sound::PortalOpen,
                        Sound::Win, Sound::ExtraLife, Sound::Crumble, Sound::GameOver}) {
            m_engine->addSoundSourceFromFile((m_dir + soundFileName(s)).c_str(), irrklang::ESM_AUTO_DETECT, true);
        }
    }
    ~IrrKlangAudio() override { m_engine->drop(); }

    void play(Sound s) override { m_engine->play2D((m_dir + soundFileName(s)).c_str(), false); }

    void startAmbience() override {
        if (!m_ambienceStarted) {
            loop("wind_loop.wav", 0.25f);
            // This part of the code - Added after playtest round 2: cosy holiday music. music.ogg is the normal
            // file; music.wav is what tools/gen_audio.py writes if ffmpeg wasn't there to
            // compress it. It plays quietly under the effects.
            if (!loop("music.ogg", 0.4f)) {
                loop("music.wav", 0.4f);
            }
            m_ambienceStarted = true;
        }
    }
    bool hasSound() const override { return true; }

    void setMuted(bool muted) override {
        m_muted = muted;
        m_engine->setSoundVolume(muted ? 0.0f : 1.0f);
    }
    bool isMuted() const override { return m_muted; }

private:
    // This part of the code - Starts a looping, streamed sound; false if the file couldn't be played.
    bool loop(const char* file, float volume) {
        irrklang::ISound* sound = m_engine->play2D((m_dir + file).c_str(), true, false, true);
        if (!sound) {
            return false;
        }
        sound->setVolume(volume);
        sound->drop(); // This part of the code - we don't keep a handle; the engine owns it
        return true;
    }

    irrklang::ISoundEngine* m_engine;
    std::string m_dir;
    bool m_muted = false;
    bool m_ambienceStarted = false;
};
#endif

} // This part of the code is for the namespace

std::unique_ptr<IAudio> createAudio(const std::string& soundDirectory) {
#ifdef SR_USE_IRRKLANG
    if (irrklang::ISoundEngine* engine = irrklang::createIrrKlangDevice()) {
        std::printf("Audio: irrKlang\n");
        return std::make_unique<IrrKlangAudio>(engine, soundDirectory);
    }
    std::fprintf(stderr, "Audio: irrKlang device failed to start, continuing without sound\n");
#elif defined(SR_USE_MAC_AUDIO)
    // This part of the code - macOS: irrKlang's Mac library predates Apple-chip Macs, so Macs use Apple's own
    // AVFoundation instead (see MacAudio.mm). Windows always uses irrKlang above.
    if (std::unique_ptr<IAudio> mac = createMacAudio(soundDirectory)) {
        std::printf("Audio: macOS (AVFoundation)\n");
        return mac;
    }
    std::fprintf(stderr, "Audio: macOS audio failed to start, continuing without sound\n");
#else
    (void)soundDirectory;
    std::printf("Audio: built without irrKlang - no sound. Unzip the irrKlang SDK into external/ (or set IRRKLANG_ROOT) and rebuild; see README, Sound.\n");
#endif
    return std::make_unique<SilentAudio>();
}

} // This part of the code is for the namespace sr
