
#include "snek.h"

using namespace std;

bool GameOver;
const int width = 40;
const int height = 20;
int score;
string playerName = "Player";
const string leaderboardFile = "leaderboard.txt";
const size_t maxLeaderboardEntries = 10;
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

struct Point {
	int x;
	int y;
};

struct LeaderboardEntry {
	string name;
	int score;
};

Point food;
Point head;
std::vector<Point> snake;

static bool IsOnSnake(int x, int y)
{
	for (size_t i = 0; i < snake.size(); i++) {
		if (snake[i].x == x && snake[i].y == y) {
			return true;
		}
	}
	return false;
}

static void SpawnFood()
{
	do {
		food.x = 1 + (rand() % (width - 2)); // udrzuje jidlo v hracim poli a mimo hada
		food.y = 1 + (rand() % (height - 2));
	} while (IsOnSnake(food.x, food.y));
}

void AskPlayerName()
{
	system("cls");
	cout << "Zadej jmeno: ";
	getline(cin, playerName);

	size_t first = playerName.find_first_not_of(" \t\r\n");
	if (first == string::npos) {
		playerName = "Player";
	}
	else {
		size_t last = playerName.find_last_not_of(" \t\r\n");
		playerName = playerName.substr(first, last - first + 1);
	}
}

void ShowLeaderboard() {
	system("cls");
	cout << "=== TABULKA NEJLEPSICH SKORE ===" << endl;

	ifstream inFile("leaderboard.txt");
	if (inFile.is_open()) {
		string name;
		int score;
		int rank = 1;
		while (inFile >> score >> name) {
			cout << rank << ". " << name << " - " << score << endl;
			rank++;
		}
		inFile.close();
	}
	else {
		cout << "Zatim zadne ulozene skore." << endl;
	}

	cout << "\nStiskni libovolnou klavesu pro navrat do menu...";
	_getch();
}

void StartMenu()
{
	while (true) {
		system("cls");
		cout << "1. Nova hra" << endl;
		cout << "2. Tabulka nejlepsich skore" << endl;
		cout << "Vyber moznost (1 nebo 2): ";

		char choice = _getch();
		if (choice == '1') {
			return;
		}
		else if (choice == '2') {
			ShowLeaderboard();
		}
	}
}

void Setup()
{
	srand(static_cast<unsigned int>(time(nullptr))); // randomizace spawnu jidla
	snake.clear();
	GameOver = false;
	dir = STOP;
	head.x = width / 2;
	head.y = height / 2;
	snake.push_back(head);
	SpawnFood();
	dir = STOP;
	score = 0;
}


void Draw(){
	
	for (int r = 0; r < height; r++)
	{
		for (int k = 0; k < width; k++)
		{
			if (r == 0 || r == height - 1 || k == 0 || k == width - 1) {
				cout << "#";
			}
			else if (k == food.x && r == food.y) {
				cout << "@";
			}
			else if (k == snake[0].x && r == snake[0].y) {
				cout << "e";
			}
			else {
				bool printedBody = false;
				for (size_t i = 1; i < snake.size(); i++) {
					if (k == snake[i].x && r == snake[i].y) {
						cout << "o";
						printedBody = true;
						break;
					}
				}
				if (!printedBody) {
					cout << ' ';
				}
			}
		}
		cout << endl;
	}
	cout << "Hrac: " << playerName << " Score: " << score << endl;
}

void Input()
{
	if (_kbhit()) {
		int ch = _getch();

		if (ch == 224) {
			int arrow = _getch();

			switch (arrow) {
			case 72:
				if (dir != DOWN) dir = UP;
				break;
			case 80:
				if (dir != UP) dir = DOWN;
				break;
			case 75:
				if (dir != RIGHT) dir = LEFT;
				break;
			case 77:
				if (dir != LEFT) dir = RIGHT;
				break;
			}
		}
	}
}

void Logic() {

	if (dir == STOP) return;

	std::vector<Point> prevSnake = snake;

	switch (dir) {
	case UP:
		snake[0].x = snake[0].x;
		snake[0].y = snake[0].y - 1;
		break;
	case DOWN:
		snake[0].x = snake[0].x;
		snake[0].y = snake[0].y + 1;
		break;
	case LEFT:
		snake[0].x = snake[0].x - 1;
		snake[0].y = snake[0].y;
		break;
	case RIGHT:
		snake[0].x = snake[0].x + 1;
		snake[0].y = snake[0].y;
		break;
	}

	for (size_t i = 1; i < snake.size(); i++) { // nasledovani hlavy / predchoziho clanku
		snake[i] = prevSnake[i - 1];
	}

	if (snake[0].x <= 0 || snake[0].x >= width - 1 || // kolize se zdmi
		snake[0].y <= 0 || snake[0].y >= height - 1) {
		GameOver = true;
		return;
	}

	for (size_t i = 1; i < snake.size(); i++) { // kolize s telem
		if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
			GameOver = true;
			return;
		}
	}

	if (snake[0].x == food.x && snake[0].y == food.y) { // koilize s jidlem, jezeni, score a respawn jabka
		score += 1;
		snake.push_back(prevSnake.back());
		SpawnFood();
	}
}

void GameOverScreen()
{
	SaveLeaderboard();

	system("cls");
	cout << "          GAME OVER!           " << endl;
	cout << "Hrac: " << playerName << endl;
	cout << "Final Score: " << score << endl;
	_getch();
}

void SaveLeaderboard() {
	vector<LeaderboardEntry> entries;

	ifstream inFile("leaderboard.txt");
	if (inFile.is_open()) {
		string name;
		int score;
		while (inFile >> score >> name) {
			entries.push_back({ name, score });
		}
		inFile.close();
	}

	entries.push_back({ playerName, score });

	for (int i = 0; i < entries.size(); i++) {
		for (int j = i + 1; j < entries.size(); j++) {
			if (entries[j].score > entries[i].score) {
				LeaderboardEntry temp = entries[i];
				entries[i] = entries[j];
				entries[j] = temp;
			}
		}
	} 

	if (entries.size() > maxLeaderboardEntries) {
		entries.resize(maxLeaderboardEntries);
	}

	ofstream outFile("leaderboard.txt");
	if (outFile.is_open()) {
		for (int i = 0; i < entries.size(); i++) {
			outFile << entries[i].score << " " << entries[i].name << "\n";
		}
		outFile.close();
	}
}
	