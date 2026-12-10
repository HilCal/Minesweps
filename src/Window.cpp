#include "Window.hpp"

namespace Mine {
	float Window::GetCellSize(int boardHeight) {
		return (Window::Height -Window::TopMargin) / (float)boardHeight;
	}

	float Window::GetSideMargin(int BoardHieght,int BoardWidth) {
		return (Window::Width - Window::GetCellSize(BoardHieght) * BoardWidth) / 2;
	}

	float Window::GetFontScale(bool wantLargeFont) {
		if (wantLargeFont == false) {
			return 1;
		}
		return largeFontScale;
	}
}