#pragma once

namespace Mine {
	class Tile {
	public:
		enum TileState
		{
			Hidden,
			Question,
			Flagged,
			Open,
			
		};
	private:
		TileState State;
		bool isMine;
		int adjacentMines;
		bool Highlighted;
	public:
		Tile() {
			State = Hidden;
			isMine = false;
			adjacentMines = 0;
			Highlighted = false;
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
		

		void SetHightlighted() {
			Highlighted = true;
		}

		bool GetHighlighted() {
			return Highlighted;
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