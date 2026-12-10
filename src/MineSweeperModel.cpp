
#include "MineSweeperModel.hpp"
#include <vector>
#include "TileClass.hpp"
#include <iostream>
#include <random>

namespace Mine {
		
		MineModel::MineModel(difficulty chosenDifficulty) {
			SetDifficulty(chosenDifficulty);
			GenerateBoard();
		}

		//Resets all game values to imitate a fresh load of the game.
		void MineModel::ResetGame() {
			SetSelected(0, 0);
			flagsPlaced = 0;
			tilesRevealed = 0;
			GenerateBoard();
			bombsGenerated = false;
			playState = Playing;

			totalLeftClicks = 0;
			totalRightClicks = 0;
			totalChords = 0;

			elapsedTime = 0;
		}

		std::vector<std::vector<Tile>>  MineModel::GenerateBoard() {
			std::vector<std::vector<Tile>> Tiles;
			TileBoard = Tiles;
			
			//Builds the rows of tthe tiles and pushes it into the board 2d array.
			for (int i{ 0 }; i < boardWidth;i++) {

				std::vector<Tile> row;

				for (int j{ 0 }; j < boardHeight;j++) {
					row.push_back(Tile());
				}

				TileBoard.push_back(row);
			}
			return TileBoard;
		}

		void MineModel::PlaceBombs() {
			int MinesMade{ 0 };
			// Randomly atttempts to place the bomb in a valid place within the board until its placed enough
			do {
				//Random Number generation to get a random position in the board
				std::random_device rd;
				std::mt19937 gen(rd());
				std::uniform_int_distribution<int> distribX(0, boardWidth - 1);
				std::uniform_int_distribution<int> distribY(0, boardHeight - 1);

				int xIndex{ distribX(gen) };
				int yIndex{ distribY(gen) };
				
				//checks if the tile is a valid area to place a new mine
				if (TileBoard[xIndex][yIndex].GetIsMine() == false && TileBoard[xIndex][yIndex].GetIsDisallowed() == false) {
					TileBoard[xIndex][yIndex].SetIsMine(true);

					//Increments the Mine Counts for the Adjacent cells
					for (int x{ -1 }; x <= 1;x++) {
						for (int y{ -1 }; y <= 1;y++) {
							if ((xIndex + x < boardWidth && xIndex + x >= 0) &&
								(yIndex + y < boardHeight && yIndex + y >= 0) &&
								(TileBoard[xIndex + x][yIndex + y].GetIsMine() == false))
							{
								TileBoard[xIndex + x][yIndex + y].IncrementAdjacentMines();
							}

						}
					}

					MinesMade++;
				}

			} while (MinesMade < totalMines);
		}

		void MineModel::PauseGame(){
			switch (playState) {
				case Paused:
					playState = Playing;
					break;
				case Playing:
					playState = Paused;
					break;
			}
		}

		void MineModel::OpenTile(int xIndex, int yIndex) {
			// Checks if the tile is a valid place on the board
			if (xIndex < 0 || xIndex > boardWidth - 1 || yIndex < 0 || yIndex > boardHeight - 1) {
				return;
			}

			// Places the bombs on the board if its the first input of the game
			// This allows for the first click to always be safe.
			if (bombsGenerated == false) {
				SetDisallowedTiles(xIndex, yIndex);
				PlaceBombs();
				bombsGenerated = true;
			}

			//Checks to see if the seleceted tile is a flag which disallows it to be opened
			if (TileBoard[xIndex][yIndex].GetState() == Tile::Hidden || TileBoard[xIndex][yIndex].GetState() == Tile::Question) {
				TileBoard[xIndex][yIndex].SetState(Tile::Open);

				// Checks if the newly opened tile is a mine, if so lose the game.
				if (TileBoard[xIndex][yIndex].GetIsMine()) {
					TileBoard[xIndex][yIndex].SetHightlighted();
					BombOpened();
					return;
				}

				// If the tile opened is a zero, it is safe to open all tiles around it.
				if (TileBoard[xIndex][yIndex].GetAdjacentMines() == 0 && TileBoard[xIndex][yIndex].GetIsMine() == false) {
					ClearsAdjacents(xIndex, yIndex);
				}
				CheckWin();
			}
		}

		
		void MineModel::TryChord(int xIndex, int yIndex) {
			// Attempts to chord at the input position on the board.
			if (TileBoard[xIndex][yIndex].GetState() != Tile::Open) {
				return;
			}

			// Counts to see if the flags around the tile at the selected position matches the number of bombs around it.
			// If they match exactly its a valid chord position.
			int adjacentFlags{ 0 };
			for (int x{ -1 }; x <= 1;x++) {
				for (int y{ -1 }; y <= 1;y++) {
					if ((xIndex + x < boardWidth && xIndex + x >= 0) &&
						(yIndex + y < boardHeight && yIndex + y >= 0)) {
						if (TileBoard[xIndex + x][yIndex + y].GetState() == Tile::Flagged) {
							adjacentFlags++;
						}
					}
				}
			}

			// If its a valid chord, open all adjacent tiles.
			if (adjacentFlags == TileBoard[xIndex][yIndex].GetAdjacentMines()) {
				ClearsAdjacents(xIndex, yIndex);
			}
			totalChords++;
		}

		void MineModel::ClearsAdjacents(int xIndex, int yIndex) {
			// Opens all tile around the input position
			// This can be called recursively from open tile to allow for a zero cascade.
			for (int x{ -1 }; x <= 1;x++) {
				for (int y{ -1 }; y <= 1;y++) {
					if ((xIndex + x < boardWidth && xIndex + x >= 0) &&
						(yIndex + y < boardHeight && yIndex + y >= 0)) {
						OpenTile(xIndex + x, yIndex + y);
					}

				}
			}
		}

		void MineModel::CheckWin() {
			//Checks if the all of the tiles without bombs are open
			tilesRevealed++;
			if (tilesRevealed >= (boardWidth * boardHeight) - totalMines) {
				for (int i{ 0 }; i < boardWidth;i++) {
					for (int j{ 0 }; j < boardHeight;j++) {
						if (TileBoard[i][j].GetIsMine() == true)
						{
							TileBoard[i][j].SetState(Tile::Flagged);
						}
					}
				}
				PlaySound(GameSounds[0]);
				playState = Won;
			}

		}

		void MineModel::BombOpened() {
			// Iterates through the board, Opens every tile and set every wrong flag to be highlighted when they are drawn.
			playState = Lost;
			PlaySound(GameSounds[1]);
			PlaySound(GameSounds[2]);
			for (int x{ 0 }; x < boardWidth;x++) {
				for (int y{ 0 }; y < boardHeight;y++) {

					if (TileBoard[x][y].GetState() == Tile::Flagged && TileBoard[x][y].GetIsMine() == false) {
						TileBoard[x][y].SetHightlighted();
					}
					else {
						TileBoard[x][y].SetState(Tile::Open);
					}

				}
			}
		}

		void MineModel::IncrementTime() {
			if (bombsGenerated == true && playState == Playing) {
				elapsedTime += GetFrameTime();
			}
		}

		void MineModel::IncrementLeftClicks() {
			totalLeftClicks++;
		}

		void MineModel::IncrementRightClicks() {
			totalRightClicks++;
		}

		void MineModel::UpdateFlagsPlaced(int flagDelta) {
			flagsPlaced += flagDelta;
		}

		//Getters
		Tile MineModel::GetTile(int x, int y) {
			return TileBoard[x][y];
		}

		int MineModel::GetTotalLeftClicks() {
			return totalLeftClicks;
		}
		int MineModel::GetTotalRightClicks() {
			return totalRightClicks;
		}
		int MineModel::GetTotalChords() {
			return totalChords;
		}

		float MineModel::GetElapsedTime() {
			return elapsedTime;
		}

		int MineModel::GetTotalMines() {
			return Difficulties.at(selectedDifficulty).numOfMines;
		}

		int MineModel::GetMinesLeft() {
			return Difficulties.at(selectedDifficulty).numOfMines - flagsPlaced;
		}
	
		int MineModel::GetBoardWidth() {
			return boardWidth;
		}

		int MineModel::GetBoardHeight() {
			return boardHeight;
		}

		Vector2 MineModel::GetSelected() {
			return SelectedIndex;
		}

		MineModel::boardState MineModel::GetPlayState() {
			return playState;
		}

		//Setters
		void MineModel::SetDisallowedTiles(int xIndex, int yIndex) {
			//Iterates in a 3x3 area to disallow any bombs to be placed in that area.
			for (int x{ -1 }; x <= 1;x++) {
				for (int y{ -1 }; y <= 1;y++) {
					if ((xIndex + x < boardWidth && xIndex + x >= 0) &&
						(yIndex + y < boardHeight && yIndex + y >= 0)) {
						TileBoard[xIndex + x][yIndex + y].SetDisallowed();
					}
				}
			}
		}

		void MineModel::SetTileState(int xIndex, int yIndex, Tile::TileState newState) {
			TileBoard[xIndex][yIndex].SetState(newState);
		}

		void MineModel::SetSelected(int xIndex, int yIndex) {
			SelectedIndex = Vector2{ (float)xIndex,(float)yIndex };
		}

		void MineModel::SetDifficulty(difficulty chosenDifficulty) {
			selectedDifficulty = chosenDifficulty;

			boardWidth = Difficulties.at(selectedDifficulty).width;
			boardHeight = Difficulties.at(selectedDifficulty).height;
			totalMines = Difficulties.at(selectedDifficulty).numOfMines;
			ResetGame();
		}

		
}