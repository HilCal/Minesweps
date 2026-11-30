#include "GameContext.hpp"
#include "MineSweeperModel.hpp"
#include "ScreenManager.hpp"
#include "Holder.hpp"

namespace Mine {

	hold::hold() : context{ MineModel::Medium }, screenManager{ context } {};

}