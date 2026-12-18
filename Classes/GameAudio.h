#pragma once

#include "audio/include/AudioEngine.h"

namespace GameAudio {
    inline int& backgroundMusicId() {
        static int audioId = -1;
        return audioId;
    }

    inline void playMusic(const char* file, float volume) {
        if (backgroundMusicId() != -1) {
            cocos2d::experimental::AudioEngine::stop(backgroundMusicId());
        }
        backgroundMusicId() =
            cocos2d::experimental::AudioEngine::play2d(file, true, volume);
    }

    inline void playBackgroundMusic(float volume) {
        playMusic("bgm_v1.mp3", volume);
    }

    inline void setVolume(float volume) {
        if (backgroundMusicId() != -1) {
            cocos2d::experimental::AudioEngine::setVolume(
                backgroundMusicId(), volume
            );
        }
    }
}
