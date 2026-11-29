#include "GameManager.hpp"
#include "BoardView.hpp"
#include "MineSweeperModel.hpp"

namespace Mine {
    GameManager::GameManager(MineModel::difficulty newDifficulty) : model(newDifficulty), gameInput(model), view(model), viewReference{view}, inputReference{ gameInput }, modelReference{ model } {

    }


    void GameManager::StartGame() {
        gameStarted = true;
    }


}
