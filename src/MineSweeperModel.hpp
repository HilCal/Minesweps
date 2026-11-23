#pragma once
#include <vector>
#include "TileClass.hpp"

namespace Mine {

	class MineModel {
		int boardSize{9};

		int TotalMines{10};
		int MinesLeft;
		int FlagsPlaced;

	std::vector<std::vector<Tile>> TileBoard;

	public:
		void SelectDifficulty();

		std::vector<std::vector<Tile>> GenerateBoard();
	};
	
}