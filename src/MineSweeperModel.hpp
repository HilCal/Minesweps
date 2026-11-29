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

		enum boardState {
			Playing,
			Lost,
			Won,
		};
	private:
		int boardWidth{0};
		int boardHeight{0};

		int TotalMines{0};
		int MinesLeft{0};
		int FlagsPlaced{0};
		int tilesRevealed{0};

		bool bombsGenerated{ false };

		boardState playState{Playing};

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

		void SetDisallowedTiles(int,int);

		//A function that clears everthing around a certaic coordinate, Can call itself recurively on a "0" to allow for the zero cascade
		// Used for chording and zero cascades.
		void ClearsAdjacents(int, int);

		void BombOpened();

		void PlaceBombs();

		void CheckWin();

		void ResetModel();

		void SelectDifficulty(difficulty);
		std::vector<std::vector<Tile>> GenerateBoard();

	public:
		MineModel(difficulty setDifficulty);

		void TryChord(int, int);
		void OpenTile(int, int);
		
		int GetTotalMines();
		int GetBoardWidth();
		int GetBoardHeight();
		boardState GetPlayState();
		Tile GetTile(int, int);
		Vector2 GetHovered();
		difficulty GetChosenDifficulty();

		void SetTileState(int,int,Tile::TileState);
		void SetHovered(int, int);





		
		
	};
	
}