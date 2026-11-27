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

		bool hasLost{false};
	private:
		int boardWidth{9};
		int boardHeight{9};

		int TotalMines{10};
		int MinesLeft{0};
		int FlagsPlaced{0};

		bool bombsGenerated{ false };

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

		Vector2 HoveredIndex{ 0,0 };

		std::vector<std::vector<Tile>> TileBoard;

		//A function that clears everthing around a certaic coordinate, Can call itself recurively on a "0" to allow for the zero cascade
		// Used for chording and zero cascades.
		void ClearsAdjacents(int,int);
	
		void SetDisallowedTiles(int,int);

		void BombOpened();

		void PlaceBombs();

		void CheckWin();

	public:
		void SelectDifficulty(difficulty);

		int GetTotalMines();
		int GetBoardWidth();
		int GetBoardHeight();

		void SetTileFlag(int,int,bool);
		void OpenTile(int,int);

		Tile GetTile(int,int);

		void SetHovered(int, int);
		Vector2 GetHovered();

		std::vector<std::vector<Tile>> GenerateBoard();
		
	};
	
}