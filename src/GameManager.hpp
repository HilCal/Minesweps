#pragma once
// Game state manager and model for the gameplay mechanics.
//
// This GameManager class is the "Model" in an MVC pattern.
// GameplayScreen's Update() acts as the "Controller" and
// GameplayScreen's Draw() acts as the "View".
//
// The properties and behaviour of the game manager will depend
// on your game. This manager tracks:
//   - Player score
//   - Game timer (countdown to game over)
//   - Game state (started/not started)
//   - Player activity (for idle detection/animations)
//
// A screen can fetch a reference to the game manager like this:
//   auto& game = GetContext().game;

#include "BoardView.hpp"
#include "Input.hpp"
#include "MineSweeperModel.hpp"
#include "TopBarView.hpp"

namespace Mine {
    class GameManager {
    private:
        bool gameStarted{ false };
        MineModel model;
        Input gameInput;
        BoardView view;
        TopView uiView;

        bool accessibleFont;
        bool accessibleColours;
        
    public:
        GameManager(MineModel::difficulty);
        // Game logic methods
        void StartGame();

        BoardView& viewReference;
        Input& inputReference;
        MineModel& modelReference;
        TopView& uiViewReference;

        void RunGame();

        void SetAccesibleFont();
        void SetAccesibleColours();

        // Getters for UI/rendering
        bool HasStarted() const { return gameStarted; }
    };

}
