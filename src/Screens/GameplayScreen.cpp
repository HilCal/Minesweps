#include "GameplayScreen.hpp"
#include "MainMenuScreen.hpp"
#include "GameOverScreen.hpp"
#include "PauseOverlay.hpp"
#include "../GameContext.hpp"
#include "../GameManager.hpp"
#include <raylib.h>
#include "Window.hpp"
#include "MineSweeperModel.hpp"
#include "BoardView.hpp"
#include "TopBarView.hpp"


namespace Mine {
    GameplayScreen::GameplayScreen(GameContext& context): 
        FullScreen{ context } {
    }

    // Update is acting as the Controller and the GameManager is the Model.
    void GameplayScreen::Update() {
        if (!IsSoundPlaying(Music)) {
            PlaySound(Music);
        }
        if (GetContext().game.modelReference.GetPlayState() == MineModel::Lost) {
            StopSound(Music);
        }
        auto& game = GetContext().game;
        game.StartGame();

        if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
            RequestScreenChange<PauseOverlay>();
            return;
        }
    }


    // Draw is acting as the View for the GameManager.
    void GameplayScreen::Draw() const {
        const auto& game = GetContext().game;
        DrawRectangle(0, 0, Window::Width, Window::Height, BLUE);
        DrawRectangle(0, 0, Window::Width, Window::TopMargin, DARKGRAY);

        game.viewReference.DrawBoard();
        game.uiViewReference.DrawUI();
    }

}
