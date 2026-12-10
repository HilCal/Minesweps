#pragma once
#include "MineSweeperModel.hpp"
#include "SoundAsset.hpp"
#include <array>
namespace Mine {
	class Input {
		MineModel& model;
		bool mouseLeftDown{ false };

		bool wantKeyboardOverride;

		void KeyBoardInput();

		SoundAsset ClickSound{ "ClickTile.mp3" };

		std::array<SoundAsset, 2> FlagSounds{
			SoundAsset{ "PlantFlag.mp3" },
			SoundAsset{ "RemoveFlag.mp3" },
		};
	public:
		Input(MineModel&);
		void HandleInput();
		bool isButtonDown();
	};
}