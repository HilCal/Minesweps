#pragma once

#include "../Screen.hpp"
#include "../SoundAsset.hpp"
#include <array>
#include <optional>
#include "MineSweeperModel.hpp"

namespace Mine {
    class GameplayScreen : public FullScreen {
    private:
         
        // Only this screen plays footsteps, so the sounds are members of this
        // screen instead of being in Assets. They load when a game starts and
        // unload when this screen is destroyed.

        SoundAsset Music{"Music.wav"};
        
        std::array<SoundAsset, 3> GameSounds{
            SoundAsset{ "Win.mp3" },
            SoundAsset{ "Explosion.wav" },
            SoundAsset{ "Lose.mp3" },
        };

        bool hasWonThisFrame{ false };
        bool hasLostThisFrame{ false };

        float screenShakeTime{ 0 };
        int xShakeDirection{ 1 };
        int yShakeDirection{ 1 };

    public:
        GameplayScreen(GameContext& context);

        MineModel::boardState lastState{ MineModel::boardState::Playing };

        void Update() override;
        void Draw() const override;
    };

}
