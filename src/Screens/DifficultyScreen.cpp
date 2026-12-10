#include "DifficultyScreen.hpp"
#include "OptionsOverlay.hpp"
#include "GameplayScreen.hpp"
#include "GameContext.hpp"
#include <raylib.h>
#include "MainMenuScreen.hpp"
#include "MineSweeperModel.hpp"

namespace Mine {
    DifficultyScreen::DifficultyScreen(GameContext& context)
        : FullScreen{ context }, selectedOption{ 0 } {
    }

    void DifficultyScreen::Update() {
        // Navigate menu
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            // Adding options.size() before subtracting 1 wraps from the first
            // option to the last without ever going below zero.
            selectedOption = (selectedOption + options.size() - 1) % options.size();
        }
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_A)) {
            selectedOption = (selectedOption + 1) % options.size();
        }

        // Select option
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
            switch (selectedOption) {
                case 0:  // Easy
                    GetContext().game.modelReference.SelectDifficulty(MineModel::Easy);
                    RequestScreenChange<GameplayScreen>();
                    break;
                case 1:  // Medium
                    GetContext().game.modelReference.SelectDifficulty(MineModel::Medium);
                    RequestScreenChange<GameplayScreen>();
                    break;
                case 2:  // Hard
                    GetContext().game.modelReference.SelectDifficulty(MineModel::Hard);
                    RequestScreenChange<GameplayScreen>();
                    break;
                case 3:  // Extreme
                    GetContext().game.modelReference.SelectDifficulty(MineModel::Extreme);
                    RequestScreenChange<GameplayScreen>();
                    break;
                case 4:
                    RequestScreenChange<MainMenuScreen>();
                    break;
            }
        }

        if (IsKeyPressed(KEY_ESCAPE)) {
            RequestScreenChange<MainMenuScreen>();
        }
    }

    void DifficultyScreen::Draw() const {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), DARKGRAY);

        int titleWidth{ MeasureText("Chose Game Difficulty", 60) };
        DrawText("Chose Game Difficulty",
            GetScreenWidth() / 2 - titleWidth / 2,
            50,
            60,
            RED);

        // Draw menu options
        int startY{ 200 };
        int spacing{ 80 };

        for (std::size_t i{ 0 }; i < options.size(); i++) {
            int y{ startY + static_cast<int>(i) * spacing };
            Color textColor{ (i == selectedOption) ? YELLOW : WHITE };
            const char* prefix{ (i == selectedOption) ? "> " : "  " };
            DrawText(prefix, 300, y, 40, textColor);
            DrawText(options[i].c_str(), 350, y, 40, textColor);
        }
    }

}
