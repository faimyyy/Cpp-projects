#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <ctime>

using namespace std;

string GREEN = "\033[32m";
string RED = "\033[31m";
string YELLOW = "\033[33m";
string BLUE = "\033[34m";
string MAGENTA = "\033[35m";
string WHITE = "\033[37m";
string RESET = "\033[0m";


struct Snowflake {
	int x;
	int y;
	int speed;
};

string garlandColor(int frame) {
	string colors[] = { RED, YELLOW, BLUE, MAGENTA };
	return colors[frame % 4];
}

void printSpaces(int n) {
	for (int i = 0; i < n; i++) {
		cout << " ";
	}
}

void drawTree(vector<string>& buffer, int layerHeight, int layers, int maxWidth) {
	int rowOffset = 1;
	int bufferHeight = buffer.size();
	int bufferWidth = buffer[0].size();

	for (int l = 0; l < layers; l++) {
		int h = layerHeight + l;
		for (int i = 1; i < +h; i++) {
			int w = 2 * i - 1;
			int left = (maxWidth - w) / 2;
			int row = rowOffset + i - 1;
			if (row < 0 || row >= bufferHeight) {
				continue;
			}
			for (int j = 0; j < w; j++) {
				int col = left + j;
				if (col < 0 || col >= bufferWidth) {
					continue;
				}
				if (i == h) buffer[row][col] = '=';
				else buffer[row][col] = '*';
			}
		}
		rowOffset += h;
	}

	int left = (maxWidth - 3) / 2;
	for (int i = 0; i < 3; i++) {
		int row = rowOffset + i;
		if (row >= 0 && row < bufferHeight) {
			if (left >= 0 && left + 2 < bufferWidth) {
				buffer[row][left] = '#';
				buffer[row][left + 1] = '#';
				buffer[row][left + 2] = '#';
			}
		}
	}
	for (int i = 0; i < bufferWidth; i++) buffer[bufferHeight - 1][i] = '_';
}

void printBuffer(const vector<string>& buffer, int frame) {
	for (const string& line : buffer) {
		for (char c : line) {
			if (c == '*') cout << GREEN << '*' << RESET;
			else if (c == 'o') cout << garlandColor(frame) << 'o' << RESET;
			else if (c == '=') cout << YELLOW << '=' << RESET;
			else if (c == '#') cout << "\033[38;5;94m#" << RESET;
			else if (c == '_') cout << WHITE << '_' << RESET;
			else cout << ' ';
		}
		cout << endl;
	}
}

int main() {
	setlocale(LC_ALL, "ru");
	srand(time(0));

	int layerHeight, layers;
	cout << "Высота яруса: ";
	cin >> layerHeight;
	cout << "Количество ярусов: ";
	cin >> layers;

	int maxWidth = 2 * (layerHeight + layers - 1) - 1;
	int treeHeight = 0;
	for (int i = 0; i < layers; i++) treeHeight += layerHeight + i;
	int screenHeight = treeHeight + 10;

	int bufferWidth = maxWidth + 20;
	int bufferHeight = screenHeight;

	vector<string> treeBuffer(bufferHeight, string(bufferWidth, ' '));
	drawTree(treeBuffer, layerHeight, layers, maxWidth);

	vector<Snowflake> snow;
	for (int i = 0; i < 120; i++)
		snow.push_back({ rand() % bufferWidth, rand() % bufferHeight, 1 + rand() % 2 });

	int frame = 0;
	while (true) {
		vector<string> frameBuffer = treeBuffer;
		for (auto& s : snow) {
			s.y += s.speed;
			s.x += (frame % 2 == 0 ? 1 : -1);

			if (s.x < 0) s.x = bufferWidth - 1;
			if (s.x >= bufferWidth) s.x = 0;
			if (s.y >= bufferHeight) s.y = 0;

			if (s.y >= 0 && s.y < bufferHeight && s.x >= 0 && s.x < bufferWidth)
				frameBuffer[s.y][s.x] = '*';
		}

		for (int row = 0; row < bufferHeight; row++) {
			for (int col = 0; col < bufferWidth; col++) {
				if (frameBuffer[row][col] == '*' && (row + col + frame) % 10 == 0)
					frameBuffer[row][col] = 'o';
			}
		}

		printBuffer(frameBuffer, frame);

		this_thread::sleep_for(chrono::milliseconds(150));
		frame++;

		
		cout << "\033[" << bufferHeight + 1 << "A"; 
	}


	
	cout << "Happy new year and christmas!" << endl;
	return 0;
}

//I have some bags with snow... it isnt working correctly (
//Why I cant save thisssssss....



//i m trying to save this