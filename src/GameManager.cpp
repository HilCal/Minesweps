#include "GameManager.hpp"
#include "BoardView.hpp"

namespace Mine {
    GameManager::GameManager(BoardView& boardView) : board{ boardView } {

    }

    void GameManager::StartGame() {
        gameStarted = true;
    }

    BoardView& GameManager::GetBoard() {
        return board;
    }

}
