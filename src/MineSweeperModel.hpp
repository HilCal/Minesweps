#pragma once
#include <vector>
#include "TileClass.hpp"

namespace Mine {

	class MineModel {
		//int boardSize;

	//int TotalMines;
	//int MinesLeft;
	//int FlagsPlaced;

	//std::vector<std::vector<Tile>> TileBoard;

	public:
		std::vector<std::vector<Tile>> GenerateBoard();
	};
	
}