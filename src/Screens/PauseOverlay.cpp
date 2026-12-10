#include "PauseOverlay.hpp"
#include <raylib.h>
#include "MainMenuScreen.hpp"
namespace Mine {
    PauseOverlay::PauseOverlay(GameContext& context)
        : Overlay{ context } {
    }

    void PauseOverlay::Update() {
        // Resume on P or ESC
        if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
            RequestClose();
        }
        if (IsKeyPressed(KEY_BACKSPACE)) {
            RequestScreenChange<MainMenuScreen>();
        }
    }

    void PauseOverlay::Draw() const {
        // Draw semi-transparent overlay
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Color{ 0, 0, 0, 150 });

        int pauseTextWidth{ MeasureText("PAUSED", 60) };
        DrawText("PAUSED",
            GetScreenWidth() / 2 - pauseTextWidth / 2,
            GetScreenHeight() / 2 - 30,
            60,
            YELLOW);

        int instructWidth{ MeasureText("Press P or ESC to resume", 20) };
        DrawText("Press P or ESC to resume",
            GetScreenWidth() / 2 - instructWidth / 2,
            GetScreenHeight() / 2 + 50,
            20,
            WHITE);

        int exitWidth{ MeasureText("Press Backspace to exit", 20) };
        DrawText("Press Backspace to exit",
            GetScreenWidth() / 2 - exitWidth / 2,
            GetScreenHeight() / 2 + 75,
            20,
            WHITE);

        int difficultyWidth{ MeasureText("Press 1,2,3,4 in game to quickly change difficulty", 50) };
        DrawText("Press 1,2,3,4 in game to quickly change difficulty",
            GetScreenWidth() / 2 - difficultyWidth / 2,
            GetScreenHeight() / 2 + 350,
            50,
            WHITE);

        int ResetWidth{ MeasureText("Press R in game to quickly Restart", 50) };
        DrawText("Press R in game to quickly Restart",
            GetScreenWidth() / 2 - ResetWidth / 2,
            GetScreenHeight() / 2 + 300,
            50,
            WHITE);
    }

}
