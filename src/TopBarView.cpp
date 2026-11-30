#include "TopBarView.hpp"
#include <raylib.h>
#include "MineSweeperModel.hpp"
#include "Input.hpp"
#include <format>
#include <string>

namespace Mine {
	TopView::TopView(MineModel& model, Input& gameInput) : model{ model }, gameInput{gameInput}
	{
	};

	void TopView::DrawImage() {
		int imageIndex{ 0 };

		switch (model.GetPlayState()) {
		case MineModel::Playing:
			if (gameInput.isButtonDown() == true) {
				imageIndex = 1;
			}
			break;
		case MineModel::Won:
			imageIndex = 2;
			break;
		case MineModel::Lost:
			imageIndex = 3;
			break;
		}

		const auto& IconImage = TopView::IconImages[imageIndex];

		int frameWidth = 300;
		int frameHeight = 300;

		// Source rectangle: rectangle piece of the texture to use for drawing
		Rectangle sourceRec = { 0.0f, 0.0f, (float)frameWidth, (float)frameHeight };

		// Destination rectangle: screen-coordinates rectangle to draw the source part of texture
		// NOTE: Defines position on screen and scaling, set to center of screen with a scale x2
		Rectangle destRec = {
			Window::buttonXPos,
			Window::buttonYPos ,
			Window::buttonSize,
			Window::buttonSize };

		DrawTexturePro(IconImage, sourceRec, destRec, { (float)destRec.width / 2, (float)destRec.height / 2 }, 0, WHITE);
	}

	void TopView::DrawUIText() {
		int min = model.GetElapsedTime() / 60;
		int sec = (int)model.GetElapsedTime() % 60;

		DrawText(TextFormat("Timer: %02i:%02i ", min, sec), 23, 20, 30, WHITE);

		DrawText(TextFormat("Mines Left: %02i ", model.GetMinesLeft()), 25, 50, 30, WHITE);

		if (model.GetPlayState() != MineModel::Playing) {
			DrawText(TextFormat("# Of LeftClicks: %02i ", model.GetTotalLeftClicks()), 1000, 20, 30, WHITE);
			DrawText(TextFormat("# Of RightClicks: %02i ", model.GetTotalRightClicks()), 1000, 60, 30, WHITE);
			DrawText(TextFormat("# Of Chords: %02i ", model.GetTotalChords()), 1325, 20, 30, WHITE);
		}
	}

	void TopView::DrawUI() {
		
		DrawUIText();

		DrawImage();
		
	}
}