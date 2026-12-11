#include "MineSweeperModel.hpp"
#include "BoardView.hpp"
#include "raylib.h"
#include "Window.hpp"
#include <string>
#include "Assets.hpp"
#include "GameContext.hpp"
#include <vector>
#include "Particle.hpp"
#include <random>

namespace Mine {
	BoardView::BoardView(MineModel& gameModel)
		: model{ gameModel } {
	};

	void BoardView::spawnExplosionParticles(Vector2 spawnPoint) {
		// Creates multiple layers of particles of different colours to imitate an explosion
		for (int i{ 0 };i <= 4;i++) {
			std::random_device rd;
			std::mt19937 gen(rd());

			for (int j{ 0 };j < 20;j++) {
				std::uniform_real_distribution<float> distribSpeedY(-5.0f + i/2, 5.0f - i/2);
				std::uniform_real_distribution<float> distribSpeedX(-5.0f + i/2, 5.0f - i/2);

				float randomX = distribSpeedY(gen);
				float randomY = distribSpeedY(gen);
				Vector2 startVelocity(randomX, randomY);

				Color setColour = explosionColours[i];
				Particle newParticle(spawnPoint, startVelocity, Vector2((randomX/100.0f) * -1.0f, (randomY / 100.0f) * -1.0f), 30 - (5 * i), 255, 0.9f, setColour);
				newParticle.SetAlphaDecay();
				particles.push_back(newParticle);
			}
		}

		

	}
	void BoardView::spawnConfettiParticles(Vector2 spawnPoint) {
		// Creates a particles of random colours and random velocities to imitate faliing confetti
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<int> distrib(25,50);

		int spawnAmount{ distrib(gen)};
		
		
		for (int i{ 0 };i < spawnAmount;i++) {
			std::uniform_real_distribution<float> distribSpeedY(-20.0f,-10.0f);
			std::uniform_real_distribution<float> distribSpeedX(-3.0f, 3.0f);

			Vector2 startVelocity(distribSpeedX(gen), distribSpeedY(gen));

			Color randColour = confettiColours[GetRandomValue(0,4)];
			Particle newParticle(spawnPoint, startVelocity, Vector2(0, 0.25f), (float)GetRandomValue(10, 20),255, 0.99f, randColour);
			newParticle.SetSizeDecay();
			particles.push_back(newParticle);
		}

	}

		void BoardView::UpdateParticles() {
		if (particles.size() == 0) {
			return;
		}

		for (int i{ 0 };i < particles.size();i++) {
			particles[i].UpdateParticle();
			if (particles[i].GetParticleState() == false) {
				particles.erase(particles.begin() + i);
			}
		}

	}

	void BoardView::DrawParticles() {
		if (particles.size() == 0) {
			return;
		}

		for (int i{ 0 };i < particles.size();i++) {
			particles[i].DrawParticle();
		}
	}

	//Draws The entire board overtop the main board with each tiles contents displayed
	void BoardView::DrawDebug(float xOffset, float yOffset) {
		if (IsKeyDown(KEY_Q)) {
			float tileSize = Window::GetCellSize(model.GetBoardHeight());
			float sideMargin = Window::GetSideMargin(model.GetBoardHeight(), model.GetBoardWidth());
			float offset = tileSize / 2;
			for (int i{ 0 }; i < model.GetBoardWidth();i++) {
				for (int j{ 0 }; j < model.GetBoardHeight();j++) {

					float xPos{ sideMargin + tileSize * i + offset + xOffset };
					float yPos{ Window::TopMargin + tileSize * j + offset + yOffset };

					//The index in the array of textures to determine the tile image
					int imageIndex{ 0 };

					Tile tile = model.GetTile(i, j);

					if (tile.GetIsMine()) {
						imageIndex = 9;
					}
					else {
						imageIndex = tile.GetAdjacentMines();
					}

					const auto& TileImage = BoardView::TileImages[imageIndex];

					// 300x300 px is the size of each of the tile textures.
					int frameWidth = 300;
					int frameHeight = 300;

					// Source rectangle: rectangle piece of the texture to use for drawing
					Rectangle sourceRec = { 0.0f, 0.0f, (float)frameWidth, (float)frameHeight };

					// Destination rectangle: screen-coordinates rectangle to draw the source part of texture
					Rectangle destRec = { xPos,yPos , tileSize, tileSize };
					{
						//Draw texture pro is used to allow for the tiles to scale to fit within the window
						DrawTexturePro(TileImage, sourceRec, destRec, { (float)destRec.width / 2, (float)destRec.height / 2 }, 0, Fade(LIGHTGRAY,0.75f)); 
					}

				}
			}
		}
		
	}

	void BoardView::DrawBoard(float xOffset, float yOffset, bool wonThisFrame, bool lostThisFrame) {

		float tileSize = Window::GetCellSize(model.GetBoardHeight());
		float sideMargin = Window::GetSideMargin(model.GetBoardHeight(), model.GetBoardWidth());
		
		float offset = tileSize / 2;

		// if the player has won this frame then create the confetti particles randomly across the bottom of the screen
		if (wonThisFrame == true) {
			for (int i{ 0 };i < 4;i++) {
				spawnConfettiParticles(Vector2(GetRandomValue(0,Window::Width), Window::Height));
			}
		}

		for (int i{ 0 }; i < model.GetBoardWidth();i++) {
			for (int j{ 0 }; j < model.GetBoardHeight();j++) {

				float xPos{ sideMargin + tileSize * i + offset + xOffset};
				float yPos{ Window::TopMargin + tileSize * j + offset + yOffset};

				// if the player has lost this frame then create an explosion on the bomb they clicked
				if (model.GetTile(i, j).GetHasOpenedBomb() && lostThisFrame) {
					spawnExplosionParticles(Vector2(xPos, yPos));
				}

				Color tileColour{ WHITE }; 
				// The coloured tint of the tile changes depending on certain conditions
				// White (No Tint) - Default
				// Gold - Selected/Hovered Over
				// Red - All incorrect flags and the selected mines when the player loses.
				// Green - When the player has won

				if ((int)model.GetSelected().x == i && (int)model.GetSelected().y == j) {
					tileColour = GOLD ;
				}
				
				//The index in the array of textures to determine the tile image
				int imageIndex{0};

				Tile tile = model.GetTile(i, j);

				switch (tile.GetState()) {
					case Tile::Hidden:
						imageIndex = 10;
						break;
					case Tile::Question:
						imageIndex = 11;
						break;
					case Tile::Flagged:
						imageIndex = 12;
						break;
					case Tile::Open:
						if (tile.GetIsMine()) {
							imageIndex = 9;
						}
						else {
							imageIndex = tile.GetAdjacentMines();
						}
						break;
				}

				if (model.GetTile(i, j).GetHighlighted()) {
					tileColour = RED;
				}
				
				if (model.GetPlayState() == MineModel::Won && model.GetTile(i,j).GetState() != Tile::Flagged) {
					tileColour = GREEN;
				}
				
				const auto& TileImage = BoardView::TileImages[imageIndex];

				// 300x300 px is the size of each of the tile textures.
				int frameWidth = 300;
				int frameHeight = 300;

				// Source rectangle: rectangle piece of the texture to use for drawing
				Rectangle sourceRec = { 0.0f, 0.0f, (float)frameWidth, (float)frameHeight };

				// Destination rectangle: screen-coordinates rectangle to draw the source part of texture

				Rectangle destRec = { xPos,yPos , tileSize, tileSize };

				//Draw texture pro is used to allow for the tiles to scale to fit within the window
				DrawTexturePro(TileImage, sourceRec, destRec, { (float)destRec.width / 2, (float)destRec.height / 2 }, 0, tileColour);
		
			}
		}
		DrawDebug(xOffset, yOffset);//Draws the debug board ontop of the game board

		UpdateParticles();
		DrawParticles();
	}

}