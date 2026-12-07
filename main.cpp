#include <iomanip>
#include <iostream>
#include <iomanip>
#include <string>
#include <conio.h>
using namespace std;
const int rows = 20;
const int cols = 40;
int cursorRow = 10;
int cursorCol = 20;
struct Material {
    char grid[rows][cols];
    char empty = '.';
    char fire = 'F';
    char water = 'W';
    char stone = 'O';
    char sand = 'S';
    char selected = '.';
    string status = "paused";
    int speed = 1;
};
Material m;
void NewGrid() {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            m.grid[row][col] = '.';
        }
    }
}
void ShowGrid() {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if ( row == cursorRow && col == cursorCol ) {
                cout << "X";
                continue;
            }
            cout << m.grid[row][col];
        } cout << endl;
    }
}
void PrintmainMenu() {
    cout << "=======================================" << endl;
    cout << "\tFALLING SAND SIMULATION" << endl;
    cout << "=======================================" << endl;
    cout << "CONTROLS:" << endl;
    cout << "W/A/S/D: MOVE CURSOR." << endl;
    cout << "1: SELECT SAND" << endl;
    cout << "2: SELECT WATER" << endl;
    cout << "3: SELECT STONE" << endl;
    cout << "4: SELECT FIRE" << endl;
    cout << "SPACE: PLACE MATERIAL" << endl;
    cout << "P: PAUSE/UNPAUSE" << endl;
    cout << "N: SINGLE STEP" << endl;
    cout << "+/-: ADJUST SPEED" << endl;
    cout << "Q: QUIT" << endl;
    cout << "========================================" << endl;
    cout << "\t\tGRID" << endl;
    cout << "========================================" << endl;
    ShowGrid();
}
void MoveCursor(char key) {
    if (key == 'w' && cursorRow > 0) {
        cursorRow--;
    } else if (key == 's' && cursorRow < rows - 1) {
        cursorRow++;
    }
    else if (key == 'd' && cursorCol < cols - 1) {
        cursorCol++;
    } else if (key == 'a' && cursorCol > 0) {
        cursorCol--;
    }
}
void UpdateSpeed(char key) {
    if (key == '-') {
        m.speed--;
    } else if (key == '+') {
        m.speed++;
    }
}
void ChangeMaterial(char key) {
    if (key == '1'){
        m.selected = m.sand;
    } else if (key == '2') {
        m.selected = m.water;
    } else if (key == '3') {
        m.selected = m.stone;
    } else if (key == '4') {
        m.selected = m.fire;
    }
}
voidd
void PlaceMaterial() {
    m.grid[cursorRow][cursorCol] = m.selected;
    cursorCol++;
}
int main() {
    NewGrid();
    PrintmainMenu();
    char key;
    while(true) {
        if (_kbhit()) {
            key = _getch();
            if (key == 'w' || key == 'a' || key == 'd' || key == 's') {
                MoveCursor(key);
                ShowGrid();
            } else if (key == '-'|| key == '+') {
                UpdateSpeed(key);
            } else if (key == '1' || key == '2' || key == '3' || key == '4') {
                ChangeMaterial(key);
            } else if (key == ' ') {
                PlaceMaterial();
                ShowGrid();
            }

        }
    }
}
