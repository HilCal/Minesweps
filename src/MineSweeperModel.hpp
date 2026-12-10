#pragma once
#include <vector>
#include "TileClass.hpp"
#include <map>
#include <raylib.h>
#include "SoundAsset.hpp"
#include <array>

namespace Mine {

	class MineModel {
	public:
		// Public enums to allow for the other scripts to reference them
		enum difficulty {
			Easy,
			Medium,
			Hard,
			Extreme,
		};

		enum boardState {
			Playing,
			Paused,
			Lost,
			Won,
		};

	private:
		// Game Board Values
		int boardWidth{0};
		int boardHeight{0};
		int totalMines{0};

		//Tracking values
		int flagsPlaced{0};
		int tilesRevealed{0};

		int totalLeftClicks{ 0 };
		int totalRightClicks{ 0 };
		int totalChords{ 0 };

		float elapsedTime{ 0 };

		//Game State Values
		bool bombsGenerated{ false };
		boardState playState{Playing};

		// Difficulty Related Values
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

		//Sounds for when the player has either lost or won
		std::array<SoundAsset, 3> GameSounds{
			SoundAsset{ "Win.mp3" },
			SoundAsset{ "Lose.mp3" },
			SoundAsset{ "Explosion.wav" },
		};

		// The position of the board where the player is currently selecting 
		// (either hovered over with the mouse or currently selected witht they keyboard)
		Vector2 SelectedIndex{ 0,0 };

		// A 2D array of tiles that make upm the game board.
		std::vector<std::vector<Tile>> TileBoard;
	
		//A function that clears everthing around a certaic coordinate, Can call itself recurively on a "0" to allow for the zero cascade
		// Used for chording and zero cascades.
		void ClearsAdjacents(int, int);
	
		//Opens every tile and set every wrong flag to be highlighted when they are drawn.
		void BombOpened();
		
		//Checks if all the tiles except the bombs are open, if so the the player wins
		void CheckWin();

		// Sets tiles in a 3x3 area where bombs are not allowed to be placed (this allows the player to always have a good start when playing).
		void SetDisallowedTiles(int, int);

		// Resets the board
		std::vector<std::vector<Tile>> GenerateBoard(); 

		//Iterates through the board and places the bombs randomly, this is done seperately to always have a safe first click.
		void PlaceBombs(); 
		

	public:
		MineModel(difficulty setDifficulty);

		// Game Related Functions
		void ResetGame();
		void PauseGame();

		void TryChord(int, int);
		void OpenTile(int, int);

		void IncrementTime();
		void IncrementLeftClicks();
		void IncrementRightClicks();
		void UpdateFlagsPlaced(int);

		// Getters
		int GetTotalMines();
		int GetBoardWidth();
		int GetBoardHeight();
		boardState GetPlayState();
		difficulty GetChosenDifficulty();
		Tile GetTile(int, int);
		Vector2 GetSelected();
		int GetMinesLeft();
		int GetTotalLeftClicks();
		int GetTotalRightClicks();
		int GetTotalChords();
		float GetElapsedTime();

		// Setters
		void SetTileState(int,int,Tile::TileState);
		void SetSelected(int, int);
		void SetDifficulty(difficulty);

		
	};
	
}