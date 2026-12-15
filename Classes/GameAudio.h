#pragma once

#include "audio/include/AudioEngine.h"

namespace GameAudio {
    inline int& backgroundMusicId() {
        static int audioId = -1;
        return audioId;
    }

    inline void playBackgroundMusic(float volume) {
        backgroundMusicId() =
            cocos2d::experimental::AudioEngine::play2d(
                "bgm_v1.mp3", true, volume
            );
    }

    inline void setVolume(float volume) {
        if (backgroundMusicId() != -1) {
            cocos2d::experimental::AudioEngine::setVolume(
                backgroundMusicId(), volume
            );
        }
    }
}
