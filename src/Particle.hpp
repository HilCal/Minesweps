#pragma once
#include <raylib.h>
#include <raymath.h>

namespace Mine {
	class Particle {
	private:
		Vector2 position;
		Vector2 velocity;
		Vector2 acceleration;
		float size;
		float alpha;
		float decayrate;
		Color colour;
		bool isActive{ true };

		enum decayType{
			decaySize,
			decayAlpha,
		};

		decayType typeOfDecay;

		void decayParticle() {
			switch (typeOfDecay) {
				case decayType::decaySize:
					size *= decayrate;

					if (size <= 0.1f) {
						isActive = false;
					}
					break;
				case decayType::decayAlpha:
					alpha *= decayrate;

					colour.a = alpha;

					if (alpha <= 1) {
						isActive = false;
					}
					break;
			}
		}
		void updatePosition() {
			velocity = Vector2Add(velocity, acceleration);

			position = Vector2Add(position, velocity);
		}

	public:
		Particle(Vector2 pos, Vector2 vel, Vector2 acel,float initSize, float initAlpha, float decayrate, Color colour) :
			position{ pos },
			velocity{ vel },
			acceleration{ acel },
			size{ initSize },
			alpha{ initAlpha },
			decayrate{ decayrate },
			colour{ colour }
		{
			typeOfDecay = decayType::decaySize;
		};

		void DrawParticle() {
			DrawCircle(position.x, position.y, size, colour);
		}
		void UpdateParticle() {
			updatePosition();
			decayParticle();
		}

		bool GetParticleState() {
			return isActive;
		}

		void SetSizeDecay() {
			typeOfDecay = decayType::decaySize;
		}

		void SetAlphaDecay() {
			typeOfDecay = decayType::decayAlpha;
		}


	};
}