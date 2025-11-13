#include <iostream>
#include <string>

using namespace std;

int getPlayerInput(string playerName);
bool isLegalMove(char board[], int location);
void placeMarkOnBoard(char board[], char playerMark, int location);
void clearBoard(char board[]);
bool hasThreeInRow(char board[], char playerMark);
void displayBoard(char board[]);
void displayGameStats(int ties, int player1Score, int player2Score, string player1Name, string player2Name);

const char player1Mark = 'x';
const char player2Mark = 'o';

int main() {
	string player1Name, player2Name;
	int player1Score = 0, player2Score = 0, ties = 0;
	int playerInput;
	string nameOfPlaying;
	char markOfPlaying;
	char board[9];

	cout << "Start the Tic Tac Toe" << endl;
	cout << "Enter the Player 1 name: ";
	cin >> player1Name;
	cout << "Enter the Player 2 name: ";
	cin >> player2Name;
	
	cout << "\n" << player1Name << " is '" << player1Mark << "' and " << player2Name << " is '" << player2Mark << "'\n" << endl;
	clearBoard(board);
	displayBoard(board);

	// Game Start
	while (true) {
		int gameCount = player1Score + player2Score + ties + 1;
		cout << endl;
		cout << gameCount << " Match Start!" << endl;
		int turnCount = 1;

		//Every Turn
		while (true) {
			cout << endl;
			if ((turnCount + gameCount) % 2 == 0) {
				nameOfPlaying = player1Name;
				markOfPlaying = player1Mark;
			}
			else {
				nameOfPlaying = player2Name;
				markOfPlaying = player2Mark;
			}

			do {
				playerInput = getPlayerInput(nameOfPlaying);
			} while (!isLegalMove(board, playerInput));

			board[playerInput - 1] = markOfPlaying;
			displayBoard(board);

			turnCount++;

			// Game End
			if (hasThreeInRow(board, markOfPlaying)) {
				cout << endl;
				cout << nameOfPlaying << " Won!\n" << endl;
				if (markOfPlaying == player1Mark) {
					player1Score++;
				}
				else {
					player2Score++;
				}
				displayGameStats(ties, player1Score, player2Score, player1Name, player2Name);
				break;
			}
			else if (turnCount > 9) {
				cout << endl;
				cout << "It's a tie!\n" << endl;
				ties++;
				displayGameStats(ties, player1Score, player2Score, player1Name, player2Name);
				break;
			}

		}
		cout << "Do you want to play again? (y/n): ";
		char playAgain;
		cin >> playAgain;
		if (playAgain == 'n' || playAgain == 'N') {
			cout << "Thanks for playing!" << endl;
			break;
		}
		clearBoard(board);
	}
}

int getPlayerInput(string playerName) {
		int playerInput;
		do {
			cout << "Enter " << playerName << "'s move (1-9): ";
			cin >> playerInput;
		} while (playerInput > 9 || playerInput < 1);
		return playerInput;
}

bool isLegalMove(char board[], int location) {
	if (board[location-1] == '\O') {
		return true;
	}
	else {
		cout << "Mark is already in that place. Try other location." << endl;
		return false;
	}

}

void placeMarkOnBoard(char board[], char playerMark, int location) {
	char& boardIndex = board[location - 1];
	boardIndex = playerMark;
	return;
}

void clearBoard(char board[]) {
	char* ptr = board;
	for (int i = 0; i < 9; i++) {
		board[i] = '\O';
	}
	return;
}

bool hasThreeInRow(char board[], char playerMark) {
	for (int i = 0; i < 3; i++) {
		if (board[i * 3] == playerMark && board[i * 3 + 1] == playerMark && board[i * 3 + 2] == playerMark) {
			return true;
		}
		if (board[i] == playerMark && board[i + 3] == playerMark && board[i + 6] == playerMark) {
			return true;
		}
	}
	if (board[0] == playerMark && board[4] == playerMark && board[8] == playerMark) {
		return true;
	}
	if (board[2] == playerMark && board[4] == playerMark && board[6] == playerMark) {
		return true;
	}
	return false;
}

void displayBoard(char board[]) {

	cout << " " << (board[0] == '\O' ? '1' : board[0]) << " | " << (board[1] == '\O' ? '2' : board[1]) << " | " << (board[2] == '\O' ? '3' : board[2]) << endl;
	cout << "-----------" << endl;
	cout << " " << (board[3] == '\O' ? '4' : board[3]) << " | " << (board[4] == '\O' ? '5' : board[4]) << " | " << (board[5] == '\O' ? '6' : board[5]) << endl;
	cout << "-----------" << endl;
	cout << " " << (board[6] == '\O' ? '7' : board[6]) << " | " << (board[7] == '\O' ? '8' : board[7]) << " | " << (board[8] == '\O' ? '9' : board[8]) << endl;
	return;
}

void displayGameStats(int ties, int player1Score, int player2Score, string player1Name, string player2Name) {
	cout << "********************************" << endl;
	cout << "Game Stats:" << endl;
	cout << player1Name << "'s Score: " << player1Score << endl;
	cout << player2Name << "'s Score: " << player2Score << endl;
	cout << "Ties: " << ties << endl;
	cout << "********************************" << endl;
	cout << endl;
	return;
}