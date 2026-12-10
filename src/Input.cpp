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

	void Input::KeyBoardInput() {
		int keyboardDeltaX{ 0 };
		int keyboardDeltaY{ 0 };

		if (IsKeyReleased(KEY_UP)|| IsKeyReleased(KEY_W)) {
			wantKeyboardOverride = true;
			if ((model.GetHovered().y - 1 < 0) == false) {
				keyboardDeltaY--;
			}
		}
		if (IsKeyReleased(KEY_LEFT) || IsKeyReleased(KEY_A)) {
			wantKeyboardOverride = true;
			if ((model.GetHovered().x - 1 < 0) == false) {
				keyboardDeltaX--;
			}
		}
		if (IsKeyReleased(KEY_DOWN) || IsKeyReleased(KEY_S)) {
			wantKeyboardOverride = true;
			if ((model.GetHovered().y + 1 > model.GetBoardHeight()-1) == false) {
				keyboardDeltaY++;
			}
		}
		if (IsKeyReleased(KEY_RIGHT) || IsKeyReleased(KEY_D)) {
			wantKeyboardOverride = true;
			if ((model.GetHovered().x + 1 > model.GetBoardWidth()-1) == false) {
				keyboardDeltaX++;
			}
		}

		int keyBoardTileX{ (int)model.GetHovered().x + keyboardDeltaX };
		int keyBoardTileY{ (int)model.GetHovered().y + keyboardDeltaY };

		if (wantKeyboardOverride == true) {
			model.SetHovered(keyBoardTileX,keyBoardTileY);
		}
		else {
			return;
		}

		if (IsKeyReleased(KEY_SPACE)) {
			PlaySound(ClickSound);
			if (model.GetTile(keyBoardTileX, keyBoardTileY).GetState() == Tile::Open) {
				model.TryChord(keyBoardTileX, keyBoardTileY);
			}
			else {
				model.OpenTile(keyBoardTileX, keyBoardTileY);
				model.IncrementLeftClicks();
			}
		}else if (IsKeyReleased(KEY_ENTER)) {
			model.TryChord(keyBoardTileX, keyBoardTileY);
		}else if (IsKeyReleased(KEY_F)) {
			switch (model.GetTile(keyBoardTileX, keyBoardTileY).GetState()) {
			case Tile::Hidden:
				model.SetTileState(keyBoardTileX, keyBoardTileY, Tile::Flagged);
				PlaySound(FlagSounds[0]);
				model.UpdateFlagsPlaced(1);
				break;
			case Tile::Question:
				model.SetTileState(keyBoardTileX, keyBoardTileY, Tile::Flagged);
				break;
			case Tile::Flagged:
				model.SetTileState(keyBoardTileX, keyBoardTileY, Tile::Hidden);
				PlaySound(FlagSounds[1]);
				model.UpdateFlagsPlaced(-1);
				break;
			}
			model.IncrementRightClicks();
			
		}else if (IsKeyReleased(KEY_Q)) {
			switch (model.GetTile(keyBoardTileX, keyBoardTileY).GetState()) {
			case Tile::Hidden:
				model.SetTileState(keyBoardTileX, keyBoardTileY, Tile::Question);
				break;
			case Tile::Question:
				model.SetTileState(keyBoardTileX, keyBoardTileY, Tile::Hidden);
				break;
			}
			
		}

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

		if ((GetMouseDelta().x == 0 && GetMouseDelta().y == 0) == false) {
			wantKeyboardOverride = false;
		}
		else {
			if (model.GetHovered().x < 0 ||
				model.GetHovered().x > model.GetBoardWidth() - 1 ||
				model.GetHovered().y < 0 ||
				model.GetHovered().y > model.GetBoardHeight() - 1) {
				model.SetHovered(0, 0);
			}
		}

		KeyBoardInput();



		if (wantKeyboardOverride == true) {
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
				PlaySound(ClickSound);
				model.TryChord(mouseTileX, mouseTileY);
				return;
			}
			
			//Click and open Tile
			if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
				PlaySound(ClickSound);
				model.OpenTile(mouseTileX, mouseTileY);
				model.IncrementLeftClicks();
			}

			//Attempt to flag Tile
			if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT)) {
				switch (model.GetTile(mouseTileX, mouseTileY).GetState()) {
				case Tile::Hidden:
					model.SetTileState(mouseTileX, mouseTileY, Tile::Flagged);
					PlaySound(FlagSounds[0]);
					model.UpdateFlagsPlaced(1);
					break;
				case Tile::Question:
					model.SetTileState(mouseTileX, mouseTileY, Tile::Flagged);
					break;
				case Tile::Flagged:
					model.SetTileState(mouseTileX, mouseTileY, Tile::Hidden);
					PlaySound(FlagSounds[1]);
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