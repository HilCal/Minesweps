#include "MineSweeperModel.hpp"
#include "Input.hpp"
#include <raylib.h>
#include "Window.hpp"
#include <iostream>
namespace Mine {

	Input::Input(MineModel& model) : model{ model } {

	}

	bool Input::isButtonDown() {
		return mouseLeftDown;
	}

	

	void Input::HandleInput() {

		if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
			model.PauseGame();
		}

		//early return if the game is pasued.
		if (model.GetPlayState() == MineModel::Paused) {
			return;
		}
	
		int mouseX{ GetMouseX() };
		int mouseY{ GetMouseY() };

		//Only only check for the click inputs if the mouse is actually within the board
		if (
			(mouseX > Window::buttonXPos - Window::buttonSize / 2) &&
			(mouseX < Window::buttonXPos + Window::buttonSize / 2) &&
			(mouseY > Window::buttonYPos - Window::buttonSize / 2) &&
			(mouseY < Window::buttonYPos + Window::buttonSize /2) && 
			(IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) ||
			(IsKeyReleased(KEY_R)))
		{
			model.ResetGame();
		}




		if (IsKeyReleased(KEY_ONE)) {
			model.SelectDifficulty(MineModel::Easy);
			model.ResetGame();
		}
		else if (IsKeyReleased(KEY_TWO)) {
			model.SelectDifficulty(MineModel::Medium);
			model.ResetGame();
		}
		else if (IsKeyReleased(KEY_THREE)) {
			model.SelectDifficulty(MineModel::Hard);
			model.ResetGame();
		}
		else if (IsKeyReleased(KEY_FOUR)) {
			model.SelectDifficulty(MineModel::Extreme);
			model.ResetGame();
		}

		//early return if you aren't playing. 
		if (model.GetPlayState() != MineModel::Playing) {
			return;
		}

		float sideMargin = Window::GetSideMargin(model.GetBoardHeight(), model.GetBoardWidth());
		float tileSize = Window::GetCellSize(model.GetBoardHeight());

		int mouseTileX{ (int)((mouseX - sideMargin) / tileSize) };
		int mouseTileY{ (int)((mouseY - Window::TopMargin) / tileSize) };


		model.SetHovered(mouseTileX, mouseTileY);

		//Only only check for the click inputs if the mouse is actually within the board
		if ((mouseX > sideMargin) &&
			(mouseY > Window::TopMargin) &&
			(mouseX < Window::Width - sideMargin) &&
			(mouseY < Window::Height))
		{

			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
				mouseLeftDown = true;
			}
			else {
				mouseLeftDown = false;
			}

			
			// Attempt to chord where the mouse is
			// Only works if you press down both mouse buttons at the same time AND you are over an revealed tile
			if (( (IsMouseButtonDown(MOUSE_BUTTON_LEFT) && IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) || (IsMouseButtonDown(MOUSE_BUTTON_RIGHT) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
				&& model.GetTile(mouseTileX, mouseTileY).GetState() == Tile::Open){
				model.TryChord(mouseTileX, mouseTileY);
				return;
			}
			
			//Click and open Tile
			if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
				model.OpenTile(mouseTileX, mouseTileY);
				model.IncrementLeftClicks();
			}

			//Attempt to flag Tile
			if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
				switch (model.GetTile(mouseTileX, mouseTileY).GetState()) {
				case Tile::Hidden:
					model.SetTileState(mouseTileX, mouseTileY, Tile::Flagged);
					model.UpdateFlagsPlaced(1);
					break;
				case Tile::Question:
					model.SetTileState(mouseTileX, mouseTileY, Tile::Flagged);
					break;
				case Tile::Flagged:
					model.SetTileState(mouseTileX, mouseTileY, Tile::Hidden);
					model.UpdateFlagsPlaced(-1);
					break;
				}
				model.IncrementRightClicks();
			}

			//Attempt to Question Tile
			if (IsMouseButtonReleased(MOUSE_BUTTON_MIDDLE)) {
				switch (model.GetTile(mouseTileX, mouseTileY).GetState()) {
				case Tile::Hidden:
					model.SetTileState(mouseTileX, mouseTileY, Tile::Question);
					break;
				case Tile::Question:
					model.SetTileState(mouseTileX, mouseTileY, Tile::Hidden);
					break;
				}
			}

			

		}
		
	}
}