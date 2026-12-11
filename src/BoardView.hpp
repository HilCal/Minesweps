#pragma once
#include "MineSweeperModel.hpp"
#include "TextureAsset.hpp"
#include <array>
namespace Mine {
	class BoardView {
		MineModel& model;

        std::array<TextureAsset, 13> TileImages{
            TextureAsset{ "0.png" },
            TextureAsset{ "1.png" },
            TextureAsset{ "2.png" },
            TextureAsset{ "3.png" },
            TextureAsset{ "4.png" },
            TextureAsset{ "5.png" },
            TextureAsset{ "6.png" },
            TextureAsset{ "7.png" },
            TextureAsset{ "8.png" },
            TextureAsset{ "Bomb.png" },
            TextureAsset{ "HiddenTile.png" },
            TextureAsset{ "PartialFlaggedTile.png" },
            TextureAsset{ "FlaggedTile.png" },
        };
        
        bool wantDrawDebug{false};
        void DrawDebug(float,float );

	public:
		BoardView(MineModel&);

		void DrawBoard(float,float);

	};
}