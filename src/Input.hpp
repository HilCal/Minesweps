#pragma once
#include "MineSweeperModel.hpp"
namespace Mine {
	class Input {
		MineModel& model;

	public:
		Input(MineModel&);
		void HandleInput();
	};
}