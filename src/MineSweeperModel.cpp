
#include "MineSweeperModel.hpp"
#include <vector>
#include "TileClass.hpp"
#include <iostream>
#include <random>

namespace Mine {
		
		MineModel::MineModel(difficulty chosenDifficulty) {
			SelectDifficulty(chosenDifficulty);
			GenerateBoard();
		}


		void MineModel::ResetGame() {
			SetHovered(0, 0);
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

		
		void MineModel::SelectDifficulty(difficulty chosenDifficulty) {
			selectedDifficulty = chosenDifficulty;

			boardWidth = Difficulties.at(selectedDifficulty).width;
			boardHeight = Difficulties.at(selectedDifficulty).height;
			totalMines = Difficulties.at(selectedDifficulty).numOfMines;
			ResetGame();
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

		Tile MineModel::GetTile(int x,int y) {
			return TileBoard[x][y];
		}

		void MineModel::SetHovered(int xIndex, int yIndex) {
			HoveredIndex = Vector2{ (float)xIndex,(float)yIndex };
		}

		Vector2 MineModel::GetHovered() {
			return HoveredIndex;
		}

		void MineModel::SetTileState(int xIndex, int yIndex,Tile::TileState newState) {
			TileBoard[xIndex][yIndex].SetState(newState);
		}

		MineModel::boardState MineModel::GetPlayState() {
			return playState;
		}

		void MineModel::ClearsAdjacents(int xIndex, int yIndex) {
			for (int x{ -1 }; x <= 1;x++) {
				for (int y{ -1 }; y <= 1;y++) {
					if ((xIndex + x < boardWidth && xIndex + x >= 0) &&
						(yIndex + y < boardHeight && yIndex + y >= 0) ){
						OpenTile(xIndex + x, yIndex + y);
					}
					
				}
			}
		}

		void MineModel::BombOpened(){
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

		void MineModel::SetDisallowedTiles(int xIndex, int yIndex) {
			for (int x{ -1 }; x <= 1;x++) {
				for (int y{ -1 }; y <= 1;y++) {
					if ((xIndex + x < boardWidth && xIndex + x >= 0) &&
						(yIndex + y < boardHeight && yIndex + y >= 0)) {
						TileBoard[xIndex + x][yIndex + y].SetDisallowed();
					}
				}
			}
		}

		void MineModel::OpenTile(int xIndex, int yIndex) {
			if (xIndex < 0 || xIndex > boardWidth - 1 || yIndex < 0 || yIndex > boardHeight - 1) {
				return;
			}

			if (bombsGenerated == false) {
				SetDisallowedTiles(xIndex,yIndex);
				PlaceBombs();
				bombsGenerated = true;
			}

			if (TileBoard[xIndex][yIndex].GetState() == Tile::Hidden || TileBoard[xIndex][yIndex].GetState() == Tile::Question) {
				TileBoard[xIndex][yIndex].SetState(Tile::Open);
				if (TileBoard[xIndex][yIndex].GetIsMine()) {
					TileBoard[xIndex][yIndex].SetHightlighted();
					BombOpened();
					return;
				}
				if (TileBoard[xIndex][yIndex].GetAdjacentMines() == 0 && TileBoard[xIndex][yIndex].GetIsMine() == false) {
					ClearsAdjacents(xIndex, yIndex);
				}
				CheckWin();
			}
		}

		void MineModel::TryChord(int xIndex,int yIndex) {
			if (TileBoard[xIndex][yIndex].GetState() != Tile::Open) {
				return;
			}

			int adjacentFlags{0};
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

			if (adjacentFlags == TileBoard[xIndex][yIndex].GetAdjacentMines()) {
				ClearsAdjacents(xIndex, yIndex);
			}
			totalChords++;
		}

		void MineModel::CheckWin() {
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

		

		std::vector<std::vector<Tile>>  MineModel::GenerateBoard() {
			//TileBoard.clear();
			std::vector<std::vector<Tile>> Tiles;
			TileBoard = Tiles;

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
			do {
				std::random_device rd;
				std::mt19937 gen(rd());
				std::uniform_int_distribution<int> distribX(0, boardWidth - 1);
				std::uniform_int_distribution<int> distribY(0, boardHeight - 1);

				int xIndex{ distribX(gen) };
				int yIndex{ distribY(gen) };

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
	



}