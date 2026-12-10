#pragma once
#include "MineSweeperModel.hpp"
namespace Mine {
	class Input {
		MineModel& model;
		bool mouseLeftDown{ false };

		bool wantKeyboardOverride;

		void KeyBoardInput();
	public:
		Input(MineModel&);
		void HandleInput();
		bool isButtonDown();
	};
}