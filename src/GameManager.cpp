#include "GameManager.hpp"
#include "BoardView.hpp"
#include "MineSweeperModel.hpp"


namespace Mine {
    GameManager::GameManager(MineModel::difficulty newDifficulty) : 
        model(newDifficulty),
        gameInput(model),
        view(model),
        uiView(model,gameInput),
        modelReference{ model },
        inputReference{gameInput},
        viewReference{ view },
        uiViewReference{uiView} 
    {};


    void GameManager::StartGame() {
        gameStarted = true;
    }

    void GameManager::RunGame() {
        gameInput.HandleInput();
        model.IncrementTime();
    }

}
