#pragma once
#pragma once

#include "../Screen.hpp"
#include <array>
#include <string>
namespace Mine {
    class DifficultyScreen : public FullScreen {
    private:
        std::size_t selectedOption;   // 0 = Easy, 1 = Medium, 2 = Hard, 3 = Extreme
        std::array<std::string, 5> options{ 
            "Easy (9x9) (10 Mines)",
            "Medium (16x16) (40 Mines)",
            "Hard (30x16) (99 Mines)",
            "Extreme (30x30) (225 Mines)",
            "Back To Main Menu"
        };

    public:
        DifficultyScreen(GameContext& context);

        void Update() override;
        void Draw() const override;
    };

}
