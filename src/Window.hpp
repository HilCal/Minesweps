#pragma once
namespace Mine {
	struct Window {
		public:
		static constexpr float Height{ 1350 };
		static constexpr float Width{ 2400 };
		static constexpr float TopMargin{ 100 };

		static constexpr float buttonSize{ 80 };

		static float GetCellSize(int);
		static float GetSideMargin(int,int);
	};

}