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

}