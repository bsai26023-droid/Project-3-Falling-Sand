#include <iomanip>
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
const int rows = 20;
const int cols = 40;

struct Material {
    char grid[rows][cols];
    char empty = '.';
    char fire = 'f';
    char water = 'w';
    char stone = 'o';
    char sand = 's';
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
            cout << m.grid[row][col];
        } cout << endl;
    }
}
void PrintMenu() {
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
int main() {
    NewGrid();
    PrintMenu();
    char choice;
    cin >> choice;
    switch (choice) {
        case '1': {
            
        }
    }
}
