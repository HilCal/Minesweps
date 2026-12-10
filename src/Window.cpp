#include "Window.hpp"

namespace Mine {
	//Calculate the size of the cells to be drawn to fit within the height of the screen.
	float Window::GetCellSize(int boardHeight) {
		return (Window::Height -Window::TopMargin) / (float)boardHeight;
	}

	// Calculates the margins on the outside of the board.
	float Window::GetSideMargin(int BoardHieght,int BoardWidth) {
		return (Window::Width - Window::GetCellSize(BoardHieght) * BoardWidth) / 2;
	}

}