
#include "MineSweeperModel.hpp"
#include <vector>
#include "TileClass.hpp"
#include <iostream>
#include <random>

namespace Mine {
		
		void MineModel::SelectDifficulty(difficulty chosenDifficulty) {
			selectedDifficulty = chosenDifficulty;

			boardWidth = Difficulties.at(selectedDifficulty).width;
			boardHeight = Difficulties.at(selectedDifficulty).height;
			TotalMines = Difficulties.at(selectedDifficulty).numOfMines;
		}

		int MineModel::GetTotalMines() {
			return Difficulties.at(selectedDifficulty).numOfMines;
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

		void MineModel::SetTileFlag(int xIndex, int yIndex,bool isFlagged) {
			if (isFlagged) {
				TileBoard[xIndex][yIndex].SetState(Tile::Flagged);
			}
			else {
				TileBoard[xIndex][yIndex].SetState(Tile::Hidden);
			}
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
			hasLost = true;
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
					if ((xIndex + x < boardWidth && yIndex + x >= 0) &&
						(xIndex + y < boardHeight && yIndex + y >= 0)) {
						TileBoard[xIndex + x][yIndex + y].SetDisallowed();
					}
				}
			}
		}

		void MineModel::OpenTile(int xIndex, int yIndex) {
			if (bombsGenerated == false) {
				SetDisallowedTiles(xIndex,yIndex);
				PlaceBombs();
				bombsGenerated = true;
			}

			if (TileBoard[xIndex][yIndex].GetState() == Tile::Hidden) {
				TileBoard[xIndex][yIndex].SetState(Tile::Open);
				if (TileBoard[xIndex][yIndex].GetAdjacentMines() == 0 && TileBoard[xIndex][yIndex].GetIsMine() == false) {
					ClearsAdjacents(xIndex, yIndex);
				}
				if (TileBoard[xIndex][yIndex].GetIsMine()) {
					TileBoard[xIndex][yIndex].SetHightlighted();
					BombOpened();
				}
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

				int xPos{ distribX(gen) };
				int yPos{ distribY(gen) };

				if (TileBoard[xPos][yPos].GetIsMine() == false && TileBoard[xPos][yPos].GetIsDisallowed() == false) {
					TileBoard[xPos][yPos].SetIsMine(true);

					//Increments the Mine Counts for the Adjacent cells
					for (int x{ -1 }; x <= 1;x++) {
						for (int y{ -1 }; y <= 1;y++) {
							if ((xPos + x < boardWidth && xPos + x >= 0) &&
								(yPos + y < boardHeight && yPos + y >= 0) &&
								(TileBoard[xPos + x][yPos + y].GetIsMine() == false))
							{  
								TileBoard[xPos + x][yPos + y].IncrementAdjacentMines();
							}

						}
					}

					MinesMade++;
				}

			} while (MinesMade < TotalMines);
		}
	



}