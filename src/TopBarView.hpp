#pragma once
#include "Window.hpp"
#include "MineSweeperModel.hpp"
#include "Input.hpp"
#include "TextureAsset.hpp"
#include <array>
namespace Mine {
	class TopView {
		MineModel& model;
		Input& gameInput;

        std::array<TextureAsset, 4> IconImages{
            TextureAsset{ "NormalFace.png" },
            TextureAsset{ "Suspense.png" },
            TextureAsset{ "Win.png" },
            TextureAsset{ "Lose.png" },
        };

		void DrawImage();
		void DrawUIText();

		bool wantLargeText;

	public:
		TopView(MineModel&,Input&);

		void SetLargeText(bool);

		void DrawUI();
	};

	
}