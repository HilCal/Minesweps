#pragma once
#include "GameContext.hpp"
#include "MineSweeperModel.hpp"
#include "ScreenManager.hpp"
namespace Mine {
	class hold {
		

	public:
		GameContext context;
		ScreenManager screenManager;

		hold();
	};
}