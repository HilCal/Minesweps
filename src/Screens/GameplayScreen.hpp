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
        std::array<SoundAsset, 3> footsteps{
            SoundAsset{ "footstep00.ogg" },
            SoundAsset{ "footstep01.ogg" },
            SoundAsset{ "footstep02.ogg" },
        };

        // The shortest time between two footsteps, in seconds. Each footstep is
        // about a quarter of a second long, so without this, mashing SPACE plays
        // overlapping footsteps.

    public:
        GameplayScreen(GameContext& context);

        void Update() override;
        void Draw() const override;
    };

}
