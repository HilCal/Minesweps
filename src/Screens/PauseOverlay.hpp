#pragma once

#include "../Screen.hpp"
namespace Mine {
    class PauseOverlay : public Overlay {
    public:
        PauseOverlay(GameContext& context);

        void Update() override;
        void Draw() const override;
    };

}
