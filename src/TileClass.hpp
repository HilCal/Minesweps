#pragma once

namespace Mine {
	class Tile {
		enum TileState
		{
			Hidden,
			Question,
			Flagged,
			Open,
			
		};
		TileState State;
		bool isMine;
		int adjacentMines;

	public:
		Tile() {
			State = Open;
			isMine = false;
			adjacentMines = 0;
		}

		void SetIsMine(bool mine) {
			isMine = mine;
		}

		void SetState(TileState newState){
			State = newState;
		}

		void SetAdjacentMines(int numOfAdjacent) {
			adjacentMines = numOfAdjacent;
		}

		void IncrementAdjacentMines() {
			adjacentMines++;
		}

		bool GetIsMine() {
			return isMine;
		}

		TileState GetState() {
			return State;
		}

		int GetAdjacentMines() {
			return adjacentMines;
		}

	};
}