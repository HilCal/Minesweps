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


	void BoardView::DrawDebug() {
		if (IsKeyDown(KEY_Q)) {
			float tileSize = Window::GetCellSize(model.GetBoardHeight());
			float sideMargin = Window::GetSideMargin(model.GetBoardHeight(), model.GetBoardWidth());
			float offset = tileSize / 2;
			for (int i{ 0 }; i < model.GetBoardWidth();i++) {
				for (int j{ 0 }; j < model.GetBoardHeight();j++) {

					float xPos{ sideMargin + tileSize * i + offset };
					float yPos{ Window::TopMargin + tileSize * j + offset };

					int imageIndex{ 0 };

					Tile tile = model.GetTile(i, j);

					if (tile.GetIsMine()) {
						imageIndex = 9;
					}
					else {
						imageIndex = tile.GetAdjacentMines();
					}

					const auto& TileImage = BoardView::TileImages[imageIndex];

					int frameWidth = 300;
					int frameHeight = 300;

					// Source rectangle: rectangle piece of the texture to use for drawing
					Rectangle sourceRec = { 0.0f, 0.0f, (float)frameWidth, (float)frameHeight };

					// Destination rectangle: screen-coordinates rectangle to draw the source part of texture
					// NOTE: Defines position on screen and scaling, set to center of screen with a scale x2
					Rectangle destRec = { xPos,yPos , tileSize, tileSize };
					{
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

				if ((int)model.GetHovered().x == i && (int)model.GetHovered().y == j) {
					tileColour = YELLOW ;
				}
				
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
						tileColour = WHITE;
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

				int frameWidth = 300;
				int frameHeight = 300;

				// Source rectangle: rectangle piece of the texture to use for drawing
				Rectangle sourceRec = { 0.0f, 0.0f, (float)frameWidth, (float)frameHeight };

				// Destination rectangle: screen-coordinates rectangle to draw the source part of texture
				// NOTE: Defines position on screen and scaling, set to center of screen with a scale x2
				Rectangle destRec = { xPos,yPos , tileSize, tileSize }	;
				DrawTexturePro(TileImage, sourceRec, destRec, { (float)destRec.width / 2, (float)destRec.height / 2 }, 0, tileColour);
		
			}
		}
		DrawDebug();
	}
}