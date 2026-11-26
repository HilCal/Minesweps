#pragma once
#include <vector>
#include "TileClass.hpp"
#include <map>
#include <raylib.h>

namespace Mine {

	class MineModel {
	public:
		enum difficulty {
			Easy,
			Medium,
			Hard,
			Extreme,
		};
	private:
		int boardWidth{9};
		int boardHeight{9};

		int TotalMines{10};
		int MinesLeft{0};
		int FlagsPlaced{0};

		difficulty selectedDifficulty{Easy};

		struct difficultyValues {
			int width;
			int height;
			int numOfMines;
		};


		const std::map<difficulty, difficultyValues> Difficulties = {
			{ Easy,{9,9,10} },
			{ Medium,{16,16,40} },
			{ Hard,{30,16,99} },
			{ Extreme,{30,30,225 } }

		};

	std::vector<std::vector<Tile>> TileBoard;

	public:
		void SelectDifficulty(difficulty);

		int GetTotalMines();
		int GetBoardWidth();
		int GetBoardHeight();

		void FlagTile(Vector2 Index);
		void OpenTIle(Vector2 Index);

		Tile GetTile(int,int);

		//A function that clears everthing around a certaic coordinate, Can call itself recurively on a "0" to allow for the zero cascade
		// Used for chording and zero cascades.
		void ClearsAdjacents();

		std::vector<std::vector<Tile>> GenerateBoard();
	};
	
}