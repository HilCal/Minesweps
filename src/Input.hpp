#pragma once
#include "MineSweeperModel.hpp"
namespace Mine {
	class Input {
		MineModel& model;
		bool mouseLeftDown{ false };
		bool mouseRightDown{ false };
	public:
		Input(MineModel&);
		void HandleInput();
	};
}