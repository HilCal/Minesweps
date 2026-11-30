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

	void TopView::DrawUI() {
		int min = model.GetElapsedTime() / 60;
		int sec = (int)model.GetElapsedTime() % 60;
		
		DrawText(TextFormat("Timer: %02i:%02i ", min,sec),25,50,50,BLACK);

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
	}
}