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
		TileState State; // The state that the tile is in
		bool isMine; 
		int adjacentMines; 
		bool highlighted; // Determines if the tile is to be highlighted red when drawn (used for incorrect flag placement)
		bool disallowed; // Determines if the tile is allowed to be set into a mine.
		bool openedBomb; // Tracks if its the tile that was clicked to be opened
	public:
		Tile() {
			State = Hidden;
			isMine = false;
			adjacentMines = 0;
			highlighted = false;
			disallowed = false;
			openedBomb = false;
		}

		void SetIsMine(bool mine) {
			isMine = mine;
		}

		void SetState(TileState newState){
			State = newState;
		}

		void SetHasOpenedBomb() {
			openedBomb = true;
		}

		void SetAdjacentMines(int numOfAdjacent) {
			adjacentMines = numOfAdjacent;
		}
		

		void SetHightlighted() {
			highlighted = true;
		}

		void SetDisallowed() {
			disallowed = true;
		}

		bool GetIsDisallowed() {
			return disallowed;
		}

		bool GetHighlighted() {
			return highlighted;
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

		bool GetHasOpenedBomb() {
			return openedBomb;
		}

	};
}