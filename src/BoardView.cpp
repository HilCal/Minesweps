#include "MineSweeperModel.hpp"
#include "BoardView.hpp"
#include "raylib.h"
#include "Window.hpp"
#include <string>
#include "Assets.hpp"
#include "GameContext.hpp"
namespace Mine {
	BoardView::BoardView(MineModel& gameModel)
		: model{ gameModel } {
	};

	//Draws The entire board overtop the main board with each tiles contents displayed
	void BoardView::DrawDebug() {
		if (IsKeyDown(KEY_Q)) {
			float tileSize = Window::GetCellSize(model.GetBoardHeight());
			float sideMargin = Window::GetSideMargin(model.GetBoardHeight(), model.GetBoardWidth());
			float offset = tileSize / 2;
			for (int i{ 0 }; i < model.GetBoardWidth();i++) {
				for (int j{ 0 }; j < model.GetBoardHeight();j++) {

					float xPos{ sideMargin + tileSize * i + offset };
					float yPos{ Window::TopMargin + tileSize * j + offset };

					//The index in the array of textures to determine the tile image
					int imageIndex{ 0 };

					Tile tile = model.GetTile(i, j);

					if (tile.GetIsMine()) {
						imageIndex = 9;
					}
					else {
						imageIndex = tile.GetAdjacentMines();
					}

					const auto& TileImage = BoardView::TileImages[imageIndex];

					// 300x300 px is the size of each of the tile textures.
					int frameWidth = 300;
					int frameHeight = 300;

					// Source rectangle: rectangle piece of the texture to use for drawing
					Rectangle sourceRec = { 0.0f, 0.0f, (float)frameWidth, (float)frameHeight };

					// Destination rectangle: screen-coordinates rectangle to draw the source part of texture
					Rectangle destRec = { xPos,yPos , tileSize, tileSize };
					{
						//Draw texture pro is used to allow for the tiles to scale to fit within the window
						DrawTexturePro(TileImage, sourceRec, destRec, { (float)destRec.width / 2, (float)destRec.height / 2 }, 0, Fade(LIGHTGRAY,0.75f)); 
					}

				}
			}
		}
		
	}

	void BoardView::DrawBoard() {
		float tileSize = Window::GetCellSize(model.GetBoardHeight());
		float sideMargin = Window::GetSideMargin(model.GetBoardHeight(), model.GetBoardWidth());
		
		DrawRectangle(sideMargin, Window::TopMargin,tileSize * model.GetBoardWidth(),tileSize * model.GetBoardWidth() , WHITE);
		float offset = tileSize / 2;
		for (int i{ 0 }; i < model.GetBoardWidth();i++) {
			for (int j{ 0 }; j < model.GetBoardHeight();j++) {

				float xPos{ sideMargin + tileSize * i + offset };
				float yPos{ Window::TopMargin + tileSize * j + offset };

				Color tileColour{ WHITE }; 
				// The coloured tint of the tile changes depending on certain conditions
				// White (No Tint) - Default
				// Gold - Selected/Hovered Over
				// Red - All incorrect flags and the selected mines when the player loses.
				// Green - When the player has won

				if ((int)model.GetSelected().x == i && (int)model.GetSelected().y == j) {
					tileColour = GOLD ;
				}
				
				//The index in the array of textures to determine the tile image
				int imageIndex{0};

				Tile tile = model.GetTile(i, j);

				switch (tile.GetState()) {
					case Tile::Hidden:
						imageIndex = 10;
						break;
					case Tile::Question:
						imageIndex = 11;
						break;
					case Tile::Flagged:
						imageIndex = 12;
						break;
					case Tile::Open:
						if (tile.GetIsMine()) {
							imageIndex = 9;
						}
						else {
							imageIndex = tile.GetAdjacentMines();
						}
						break;
				}

				if (model.GetTile(i, j).GetHighlighted()) {
					tileColour = RED;
				}
				
				if (model.GetPlayState() == MineModel::Won && model.GetTile(i,j).GetState() != Tile::Flagged) {
					tileColour = GREEN;
				}
				
				const auto& TileImage = BoardView::TileImages[imageIndex];

				// 300x300 px is the size of each of the tile textures.
				int frameWidth = 300;
				int frameHeight = 300;

				// Source rectangle: rectangle piece of the texture to use for drawing
				Rectangle sourceRec = { 0.0f, 0.0f, (float)frameWidth, (float)frameHeight };

				// Destination rectangle: screen-coordinates rectangle to draw the source part of texture

				Rectangle destRec = { xPos,yPos , tileSize, tileSize };

				//Draw texture pro is used to allow for the tiles to scale to fit within the window
				DrawTexturePro(TileImage, sourceRec, destRec, { (float)destRec.width / 2, (float)destRec.height / 2 }, 0, tileColour);
		
			}
		}
		DrawDebug();//Draws the debug board ontop of the game board
	}

}