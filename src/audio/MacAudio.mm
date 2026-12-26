// This part of the code - macOS sound for Little Lantern, using Apple's AVFoundation (part of macOS, not a
// third-party library). Only compiled on Apple; Windows and Linux use irrKlang.
// Objective-C++, compiled with ARC (automatic reference counting), so the AVAudioPlayer
// objects are released automatically when the class is destroyed.
#import <AVFoundation/AVFoundation.h>

#include "audio/MacAudio.h"

#include <array>
#include <cstdio>
#include <iterator>
#include <utility>

namespace sr {

namespace {

constexpr int kVoices = 3; // This part of the code - players per effect, so quick repeats (several sparks in a row) can overlap

class MacAudio final : public IAudio {
public:
    explicit MacAudio(std::string dir) : m_dir(std::move(dir)) {
        for (Sound s : kAllSounds) {
            NSMutableArray<AVAudioPlayer*>* voices = [NSMutableArray arrayWithCapacity:kVoices];
            for (int v = 0; v < kVoices; ++v) {
                if (AVAudioPlayer* player = load(soundFileName(s))) {
                    [voices addObject:player];
                }
            }
            m_effects[index(s)] = voices;
        }
    }

    bool loaded() const {
        for (NSMutableArray<AVAudioPlayer*>* voices : m_effects) {
            if (voices.count == 0) {
                return false;
            }
        }
        return true;
    }

    void play(Sound s) override {
        NSMutableArray<AVAudioPlayer*>* voices = m_effects[index(s)];
        if (voices.count == 0) {
            return;
        }
        // This part of the code - Use the next voice in turn; if it is still playing, start it again from the top.
        AVAudioPlayer* player = voices[m_next[index(s)]];
        m_next[index(s)] = (m_next[index(s)] + 1) % static_cast<int>(voices.count);
        player.currentTime = 0;
        player.volume = m_muted ? 0.0f : 1.0f;
        [player play];
    }

    void startAmbience() override {
        if (m_ambienceStarted) {
            return;
        }
        m_wind = loop("wind_loop.wav", kWindVolume);
        // This part of the code - macOS can't play OGG, so the Mac uses music.m4a (made alongside music.ogg by
        // tools/gen_audio.py), or music.wav if ffmpeg wasn't there to compress it.
        m_music = loop("music.m4a", kMusicVolume);
        if (!m_music) {
            m_music = loop("music.wav", kMusicVolume);
        }
        m_ambienceStarted = true;
    }

    void setMuted(bool muted) override {
        m_muted = muted;
        m_wind.volume = muted ? 0.0f : kWindVolume;
        m_music.volume = muted ? 0.0f : kMusicVolume;
    }
    bool isMuted() const override { return m_muted; }
    bool hasSound() const override { return true; }

private:
    static constexpr float kWindVolume = 0.25f; // This part of the code - the same mix as the irrKlang version
    static constexpr float kMusicVolume = 0.4f;

    static size_t index(Sound s) { return static_cast<size_t>(s); }

    AVAudioPlayer* load(const char* file) const {
        NSString* path = [NSString stringWithUTF8String:(m_dir + file).c_str()];
        NSError* error = nil;
        AVAudioPlayer* player = [[AVAudioPlayer alloc] initWithContentsOfURL:[NSURL fileURLWithPath:path] error:&error];
        if (!player) {
            return nil;
        }
        [player prepareToPlay]; // This part of the code - load it now, so the first play has no delay
        return player;
    }

    AVAudioPlayer* loop(const char* file, float volume) {
        AVAudioPlayer* player = load(file);
        if (player) {
            player.numberOfLoops = -1; // This part of the code - forever
            player.volume = m_muted ? 0.0f : volume;
            [player play];
        }
        return player;
    }

    std::string m_dir;
    std::array<NSMutableArray<AVAudioPlayer*>*, std::size(kAllSounds)> m_effects{};
    std::array<int, std::size(kAllSounds)> m_next{};
    AVAudioPlayer* m_wind = nil;
    AVAudioPlayer* m_music = nil;
    bool m_muted = false;
    bool m_ambienceStarted = false;
};

} // This part of the code is for the namespace

std::unique_ptr<IAudio> createMacAudio(const std::string& soundDirectory) {
    auto audio = std::make_unique<MacAudio>(soundDirectory);
    if (!audio->loaded()) {
        std::fprintf(stderr, "Audio: couldn't open the sound files in %s\n", soundDirectory.c_str());
        return nullptr;
    }
    return audio;
}

} // This part of the code is for the namespace sr
