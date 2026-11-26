#pragma once

#include "../Screen.hpp"
namespace Mine {
    class GameOverScreen : public FullScreen {
    public:
        GameOverScreen(GameContext& context);

        void Update() override;
        void Draw() const override;
    };

}
