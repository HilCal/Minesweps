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
#include <iostream>
#include <random>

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

        hasWonThisFrame = false;
        hasLostThisFrame = false;

        //Check to see if the player won or lost this frame
        // Only runs the frame they
        if((game.modelReference.GetPlayState() == MineModel::Lost || game.modelReference.GetPlayState() == MineModel::Won)&& lastState != game.modelReference.GetPlayState()){
            if (game.modelReference.GetPlayState() == MineModel::Lost) {
                PlaySound(GameSounds[1]);
                PlaySound(GameSounds[2]);
                hasLostThisFrame = true;
            }
            else if (game.modelReference.GetPlayState() == MineModel::Won) {
                PlaySound(GameSounds[0]);
                hasWonThisFrame = true;
            }

            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<int> distribX(0, 1);
            std::uniform_int_distribution<int> distribY(0, 1);

            if (distribX(gen) == 0) {
                xShakeDirection = -1;
            }
            else {
                xShakeDirection = 1;
            }

            if (distribY(gen) == 0) {
                yShakeDirection = -1;
            }
            else {
                yShakeDirection = 1;
            }
            screenShakeTime = 5;
        }

        if (screenShakeTime > 0) {
            screenShakeTime *= 0.9f;
        }
        else if (screenShakeTime <= 0.01f) {
            screenShakeTime = 0;
        }
        

        lastState = game.modelReference.GetPlayState();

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

        game.viewReference.DrawBoard(Window::ScreenShakeAmount * screenShakeTime * xShakeDirection, Window::ScreenShakeAmount * screenShakeTime * yShakeDirection,hasWonThisFrame,hasLostThisFrame);
        game.uiViewReference.DrawUI();
    }

}
