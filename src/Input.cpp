#include "MineSweeperModel.hpp"
#include "Input.hpp"
#include <raylib.h>
#include "Window.hpp"
#include <iostream>
namespace Mine {

	Input::Input(MineModel& model) : model{ model } {

	}

	void Input::HandleInput() {



		int mouseX{ GetMouseX() };
		int mouseY{ GetMouseY() };

		float sideMargin = Window::GetSideMargin(model.GetBoardHeight(), model.GetBoardWidth());
		float tileSize = Window::GetCellSize(model.GetBoardHeight());

		int mouseTileX{ (int)((mouseX - sideMargin) / tileSize) };
		int mouseTileY{ (int)((mouseY - Window::TopMargin) / tileSize) };



		if (model.GetPlayState() != MineModel::Playing) {
			return;
		}



		model.SetHovered(mouseTileX, mouseTileY);

		if ((mouseX > sideMargin) &&
			(mouseY > Window::TopMargin) &&
			(mouseX < Window::Width - sideMargin) &&
			(mouseY < Window::Height))
		{

	

			

			if (( (IsMouseButtonDown(0) && IsMouseButtonPressed(1)) || (IsMouseButtonDown(1) && IsMouseButtonPressed(0))) 
				&& model.GetTile(mouseTileX, mouseTileY).GetState() == Tile::Open){
				model.TryChord(mouseTileX, mouseTileY);
				return;
			}
			
			if (IsMouseButtonReleased(0)) {
				model.OpenTile(mouseTileX, mouseTileY);
			}

			if (IsMouseButtonReleased(1)) {
				if (model.GetTile(mouseTileX, mouseTileY).GetState() != Tile::Open) {
					if (model.GetTile(mouseTileX, mouseTileY).GetState() == Tile::Flagged) {
						model.SetTileFlag(mouseTileX, mouseTileY, false);
					}
					else {
						model.SetTileFlag(mouseTileX, mouseTileY, true);
					}
				}
			}

			

		}
		
	}
}