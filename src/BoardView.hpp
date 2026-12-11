#pragma once
#include "MineSweeperModel.hpp"
#include "TextureAsset.hpp"
#include <array>
#include <vector>
#include "Particle.hpp"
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

        std::array<Color, 5> confettiColours{
            RED,
            BLUE,
            GREEN,
            YELLOW,
            ORANGE,
        };

        std::array<Color, 5> explosionColours{
            BLACK,
            ORANGE,
            RED,
            YELLOW,
            LIGHTGRAY,
        };
        
        bool wantDrawDebug{false};
        void DrawDebug(float,float);

        std::vector<Particle> particles;

        void UpdateParticles();
        void DrawParticles();

        void spawnExplosionParticles(Vector2);
        void spawnConfettiParticles(Vector2);

	public:
		BoardView(MineModel&);

        void DrawBoard(float, float, bool, bool);

	};
}