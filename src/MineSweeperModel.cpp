
#include "MineSweeperModel.hpp"
#include <vector>
#include "TileClass.hpp"
#include <iostream>
#include <random>

namespace Mine {
	
		int boardSize{ 9 };

		int TotalMines{ 10 };
		int MinesLeft;
		int FlagsPlaced;

		
		
		std::vector<std::vector<Tile>>  MineModel::GenerateBoard() {
			//TileBoard.clear();
			std::vector<std::vector<Tile>> TileBoard;
			

			for (int i{ 0 }; i < boardSize;i++) {

				std::vector<Tile> row;

				for (int j{ 0 }; j < boardSize;j++) {
					row.push_back(Tile());
				}

				TileBoard.push_back(row);
			}

			for (int i{ 0 }; i < TotalMines;i++) {
				std::random_device rd;
				std::mt19937 gen(rd());
				std::uniform_int_distribution<int> distrib(0, boardSize-1);

				int xPos{ distrib(gen) };
				int yPos{ distrib(gen) };

				TileBoard[xPos][yPos].SetIsMine(true);

				//Increments the Mine Counts for the Adjacent cells
				for (int x{ -1 }; x <= 1;x++) {
					for (int y{ -1 }; y <= 1;y++) {
						if ((xPos + x < boardSize && xPos + x >= 0) &&
							(yPos + y < boardSize && yPos + y >= 0) &&
							(TileBoard[xPos + x][yPos + y].GetIsMine() == false))
						{
							TileBoard[xPos + x][yPos + y].IncrementAdjacentMines();
						}

					}
				}

			}

			for (int i{0}; i < boardSize;i++) {

				for (int j{ 0 }; j < boardSize;j++) {
					if (!TileBoard[i][j].GetIsMine()) {
						std::cout << "[" << TileBoard[i][j].GetAdjacentMines() <<"]";
					}
					else {
						std::cout << "[" << "\033[31mM\033[0m" << "]";
					}
				}
				std::cout << "\n";
			}

			return TileBoard;
		}
	



}