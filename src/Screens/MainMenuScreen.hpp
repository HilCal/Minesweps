#pragma once

#include "../Screen.hpp"
#include <array>
#include <string>
namespace Mine {
    class MainMenuScreen : public FullScreen {
    private:
        std::size_t selectedOption;   // 0 = Play, 1 = Exit
        std::array<std::string, 2> options{ "Play", "Exit" };

    public:
        MainMenuScreen(GameContext& context);

        void Update() override;
        void Draw() const override;
    };

}
