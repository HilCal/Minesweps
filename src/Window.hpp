#pragma once
namespace Mine {
	struct Window {
		public:
		static constexpr float Height{ 900 };
		static constexpr float Width{ 1600 };
		static constexpr float TopMargin{ 100 };

		static constexpr float buttonSize{ 80 };
		static constexpr float buttonXPos{ 800 };
		static constexpr float buttonYPos{ 50 };

		static constexpr float largeFontScale{ 1.5f };

		static float GetCellSize(int);
		static float GetSideMargin(int,int);
		static float GetFontScale(bool);
	};

}