#include <iomanip>
#include <iostream>
#include <string>
#include <conio.h>
#include <windows.h>
#include<fstream>
using namespace std;

void PrintStatus();
const int rows = 20;
const int cols = 40;
int cursorRow = 10;
int cursorCol = 20;
struct Material {
    char grid[rows][cols];
    int fireloc[rows][cols];
    bool moved[rows][cols];
    char empty = '.';
    char fire = 'F';
    char water = 'W';
    char stone = 'O';
    char sand = 'S';
    char wood = '#';
    char selected = 'S';
    string status = "paused";
    int speed = 1;
    int step = 0;
    bool reversescan = false;
    bool reversedirection = false;
};

Material m;
void NewGrid() {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            m.grid[row][col] = '.';
            m.fireloc[row][col] = 0;
            m.moved[row][col] = false;

        }
    }
}
void ShowGrid() {
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            if ( row == cursorRow && col == cursorCol && m.grid[row][col] == '.' ) {
                cout << "X";
                continue;
            }
            cout << m.grid[row][col];
        } cout << endl;
    }
    PrintStatus();
}
void Clear_Grid()
{
    for (int i=0;i<rows;i++)
    {
        for (int j=0;j<cols;j++)
        {
            m.grid[i][j]='.';
            m.fireloc[i][j]=0;
        }
    }
}
void Reset_Grid()
{
    Clear_Grid();
    m.step=0;
    cursorRow=10;
    cursorCol=20;
    m.status="paused";
    m.speed=1;
    m.reversescan=false;
    m.reversedirection=false;
    system("cls");
    ShowGrid();
}
void Help_Section()
{
    system("cls");
    cout<<"Help / Show Controls"<<endl;
    cout << "CONTROLS:" << endl;
    cout<<"W/A/S/D ---------- Move Cursor"<<endl;
    cout << "1: SELECT SAND" << endl;
    cout << "2: SELECT WATER" << endl;
    cout << "3: SELECT STONE" << endl;
    cout << "4: SELECT FIRE" << endl;
    cout << "5: SELECT WOOD" << endl;
    cout << "SPACE: PLACE MATERIAL" << endl;
    cout << "E: ERASE MATERIAL" << endl;
    cout << "P: PAUSE/UNPAUSE" << endl;
    cout << "N: SINGLE STEP" << endl;
    cout << "+/-: ADJUST SPEED (RANGE 1X TO 5X)" << endl;
    cout << "Q: QUIT" << endl;
    cout<<  "L: LOAD"<<endl;
    cout<<  "C: CLEAR SCREEN"<<endl;
    cout<<  "R: RESET SCREEN"<<endl;
    cout<<  "H: HELP/SHOE CONTROLS"<<endl;
    cout<<  "PRESS ANY KEY TO RETURN"<<endl;
    _getch();
    system("cls");
    ShowGrid();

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
    cout << "5: SELECT WOOD" << endl;
    cout << "SPACE: PLACE MATERIAL" << endl;
    cout << "E: ERASE MATERIAL" << endl;
    cout << "P: PAUSE/UNPAUSE" << endl;
    cout << "N: SINGLE STEP" << endl;
    cout << "+/-: ADJUST SPEED (RANGE 1X TO 5X)" << endl;
    cout << "Q: QUIT" << endl;
    cout<<  "L: LOAD"<<endl;
    cout<<  "C: CLEAR SCREEN"<<endl;
    cout<<  "R: RESET SCREEN"<<endl;
    cout<<  "H: HELP/SHOE CONTROLS"<<endl;
    cout << "========================================" << endl;
    cout << "\t\tGRID" << endl;
    cout << "========================================" << endl;
    ShowGrid();
}
void PrintStatus()
{
    cout << "=======================================" << endl;
    if (m.selected=='S')
    {
        cout<<"SELECTED MATERIAL :"<<" "<<"SAND"<<endl;
    }
    else if (m.selected=='W')
    {
        cout<<"SELECTED MATERIAL :"<<" "<<"WATER"<<endl;
    }
    else if (m.selected=='F')
    {
        cout<<"SELECTED MATERIAL :"<<" "<<"FIRE"<<endl;
    }
    else if (m.selected=='O')
    {
        cout<<"SELECTED MATERIAL :"<<" "<<"FIRE"<<endl;
    }
    else if (m.selected=='#')
    {
        cout<<"SELECTED MATERIAL :"<<" "<<"WOOD";
    }
    cout<<"Cursor Position : ("<<cursorRow<<","<<cursorCol<<")"<<endl;
    if (m.status == "paused")
    {
        cout<<"SIMULATION :"<<" "<<"PAUSED"<<endl;
    }
    else if (m.status == "running")
    {
        cout<<"SIMULATION"<<" : "<<"RUNNING"<<endl;
    }
    cout<<"STEP : "<<m.step<<endl;
    if (m.speed=='1')
    {
        cout<<"Speed"<<" : "<<m.speed<<"x";
    }
    else if (m.speed=='2')
    {
        cout<<"Speed"<<" : "<<m.speed<<"x";
    }
    else if (m.speed=='3')
    {
        cout<<"Speed"<<" : "<<m.speed<<"x";
    }
    else if (m.speed=='4')
    {
        cout<<"Speed"<<" : "<<m.speed<<"x";
    }
    else if (m.speed=='5')
    {
        cout<<"Speed"<<" : "<<m.speed<<"x";
    }
    cout << endl;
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
    if (key == '-' && m.speed > 1) {
        m.speed--;
    } else if (key == '+' && m.speed < 5) {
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
    } else if (key == '5') {
        m.selected = m.wood;
    }
}
void Erase_Material(){

    m.grid[cursorRow][cursorCol] = m.empty;
}
void PlaceMaterial() {
    m.grid[cursorRow][cursorCol] = m.selected;
    if (m.selected == m.fire) {
        m.fireloc[cursorRow][cursorCol] = m.step;
    }
}
void changeStatus() {
    if (m.status == "paused") {
        m.status = "running";
    } else {
        m.status = "paused";
    }
}

void checkSand(int i, int j) {
    if (m.grid[i][j] != m.sand || m.moved[i][j]) {
        return;
    }
    if (i < rows - 1 &&
        (m.grid[i+1][j] == m.empty ||
        (m.grid[i+1][j] == m.water && !m.moved[i+1][j]))) {
        char temp = m.grid[i+1][j];
        m.grid[i+1][j] = m.sand;
        m.grid[i][j] = temp;
        m.moved[i+1][j] = true;
        if (temp == m.water) {
            m.moved[i][j] = true;
        }
    } else if (m.reversedirection == false) {
        if (i < rows - 1 && j < cols - 1 && m.grid[i+1][j+1] == m.empty) {
            m.grid[i+1][j+1] = m.sand;
            m.grid[i][j] = m.empty;
            m.moved[i+1][j+1] = true;
        }
        else if (i < rows - 1 && j > 0 && m.grid[i+1][j-1] == m.empty) {
            m.grid[i+1][j-1] = m.sand;
            m.grid[i][j] = m.empty;
            m.moved[i+1][j-1] = true;
        }
    } else {
        if (i < rows - 1 && j > 0 &&
            m.grid[i+1][j-1] == m.empty) {
            m.grid[i+1][j-1] = m.sand;
            m.grid[i][j] = m.empty;
            m.moved[i+1][j-1] = true;
        } else if (i < rows - 1 && j < cols - 1 &&
                 m.grid[i+1][j+1] == m.empty) {
            m.grid[i+1][j+1] = m.sand;
            m.grid[i][j] = m.empty;
            m.moved[i+1][j+1] = true;
        }
    }
}
void checkWater(int i, int j) {
    if (m.grid[i][j] != m.water || m.moved[i][j]) {
        return;
    }
    if (i < rows - 1 && m.grid[i+1][j] == m.empty) {
        m.grid[i+1][j] = m.water;
        m.grid[i][j] = m.empty;
        m.moved[i+1][j] = true;
    } else if (m.reversedirection == false) {
        if (i < rows - 1 && j < cols - 1 &&
            m.grid[i+1][j+1] == m.empty) {
            m.grid[i+1][j+1] = m.water;
            m.grid[i][j] = m.empty;
            m.moved[i+1][j+1] = true;
        } else if (i < rows - 1 && j > 0 &&
                 m.grid[i+1][j-1] == m.empty) {
            m.grid[i+1][j-1] = m.water;
            m.grid[i][j] = m.empty;
            m.moved[i+1][j-1] = true;
        } else if (j < cols - 1 && m.grid[i][j+1] == m.empty) {
            m.grid[i][j+1] = m.water;
            m.grid[i][j] = m.empty;
            m.moved[i][j+1] = true;
        } else if (j > 0 && m.grid[i][j-1] == m.empty) {
            m.grid[i][j-1] = m.water;
            m.grid[i][j] = m.empty;
            m.moved[i][j-1] = true;
        }
    } else {
        if (i < rows - 1 && j > 0 &&
            m.grid[i+1][j-1] == m.empty) {
            m.grid[i+1][j-1] = m.water;
            m.grid[i][j] = m.empty;
            m.moved[i+1][j-1] = true;
        } else if (i < rows - 1 && j < cols - 1 &&
                 m.grid[i+1][j+1] == m.empty) {
            m.grid[i+1][j+1] = m.water;
            m.grid[i][j] = m.empty;
            m.moved[i+1][j+1] = true;
        } else if (j > 0 && m.grid[i][j-1] == m.empty) {
            m.grid[i][j-1] = m.water;
            m.grid[i][j] = m.empty;
            m.moved[i][j-1] = true;
        } else if (j < cols - 1 && m.grid[i][j+1] == m.empty) {
            m.grid[i][j+1] = m.water;
            m.grid[i][j] = m.empty;
            m.moved[i][j+1] = true;
        }
    }
}
void checkFire(int i, int j) {
    if (m.step - m.fireloc[i][j] >= 2) {
        m.grid[i][j] = m.empty;
        return;
    }
    if (m.fireloc[i][j] == m.step) {
        return;
    }
    if ((j < cols - 1 && m.grid[i][j+1] == m.water) || (j > 0 && m.grid[i][j-1] == m.water) || (i < rows - 1 && m.grid[i+1][j] == m.water) ||
        (i > 0 && m.grid[i-1][j] == m.water) || (i < rows - 1 && j > 0 && m.grid[i+1][j-1] == m.water) || (i < rows - 1 && j < cols - 1 && m.grid[i+1][j+1] == m.water) ||
        (i > 0 && j < cols - 1 && m.grid[i-1][j+1] == m.water) || (i > 0 && j > 0 && m.grid[i-1][j-1] == m.water)) {
        m.grid[i][j] = m.empty;
        return;
        }
    if (j < cols - 1 && m.grid[i][j+1] == m.wood) {
        m.grid[i][j+1] = m.fire;
        m.fireloc[i][j+1] = m.step;
    }
    if (j > 0 && m.grid[i][j-1] == m.wood) {
        m.grid[i][j-1] = m.fire;
        m.fireloc[i][j-1] = m.step;
    }
    if (i < rows - 1 && m.grid[i+1][j] == m.wood) {
        m.grid[i+1][j] = m.fire;
        m.fireloc[i+1][j] = m.step;
    }
    if (i > 0 && m.grid[i-1][j] == m.wood) {
        m.grid[i-1][j] = m.fire;
        m.fireloc[i-1][j] = m.step;
    }
    if (i < rows - 1 && j > 0 && m.grid[i+1][j-1] == m.wood) {
        m.grid[i+1][j-1] = m.fire;
        m.fireloc[i+1][j-1] = m.step;
    }
    if (i < rows - 1 && j < cols - 1 && m.grid[i+1][j+1] == m.wood) {
        m.grid[i+1][j+1] = m.fire;
        m.fireloc[i+1][j+1] = m.step;
    }
    if (i > 0 && j < cols - 1 && m.grid[i-1][j+1] == m.wood) {
        m.grid[i-1][j+1] = m.fire;
        m.fireloc[i-1][j+1] = m.step;
    }
    if (i > 0 && j > 0 && m.grid[i-1][j-1] == m.wood) {
        m.grid[i-1][j-1] = m.fire;
        m.fireloc[i-1][j-1] = m.step;
    }
}
void UpdateGrid() {
    m.step++;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            m.moved[i][j] = false;
        }
    }
    for (int i = rows - 1; i >= 0; i--) {
        if (m.reversescan == false) {
            for (int j = 0; j < cols; j++) {
                if (m.grid[i][j] == m.sand && !m.moved[i][j]) {
                    checkSand(i, j);
                }
                if (m.grid[i][j] == m.water && !m.moved[i][j]) {
                    checkWater(i, j);
                }
                if (m.grid[i][j] == m.fire) {
                    checkFire(i, j);
                }
            }
        } else {
            for (int j = cols - 1; j >= 0; j--) {
                if (m.grid[i][j] == m.sand && !m.moved[i][j]) {
                    checkSand(i, j);
                }
                if (m.grid[i][j] == m.water && !m.moved[i][j]) {
                    checkWater(i, j);
                }
                if (m.grid[i][j] == m.fire) {
                    checkFire(i, j);
                }
            }
        }
    }
    m.reversescan = !m.reversescan;
    m.reversedirection = !m.reversedirection;
}
int saved_rows,saved_cols;
void Save_File()
{
    ofstream f("data.txt");
    if (!f)
    {
        cout<<"File Not Opened"<<endl;
        return;
    }
    else
    {
        cout<<"File Opened Successfully"<<endl;
        f<<rows<<" "<<cols<<endl;
        f<<m.step<<endl;

        for (int i=0; i<rows; i++)
        {
            for (int j=0; j<cols; j++)
            {
                f<<m.grid[i][j];
            }
            f<<endl;
        }
        for (int i=0;i<rows; i++)
        {
            for (int j=0; j<cols; j++)
            {
                f<<m.fireloc[i][j];
            }
            f<<endl;
        }
        for (int i=0; i<rows; i++) {
            for (int j=0; j<cols; j++) {
                f<<m.moved[i][j];
            }
        }
        f<<endl;
        if (!f)
        {
            cout<<"Error while saving File";
            return;
        }
        f.close();

    }
}
void Load_File() {
    ifstream fin("data.txt");
    if(!fin){
        cout<<"File Not Open";
        return;
    }
    char temp[20][40];
    int tempFire[20][40];
    bool tempmoved[20][40];
    fin>>saved_rows>>saved_cols>>m.step;
    if(!fin){
        cout<<"Data Cant Be Read";
        fin.close();
        return;
    }
    if(saved_rows<=0||saved_cols<=0||saved_rows>20||saved_cols>40){
        cout<<"Invalid Dimensions";
        fin.close();
        return;
    }
    for(int i=0;i<saved_rows;i++){
        for(int j=0;j<saved_cols;j++){
            fin>>temp[i][j];
            if(!fin){
                cout<<"Data Not Read";
                fin.close();
                return;
            }
            if(temp[i][j]!='.'&&temp[i][j]!='S'&&temp[i][j]!='W'&&temp[i][j]!='O'&&temp[i][j]!='F'&&temp[i][j]!='#'){
                cout<<"Invalid Symbol";
                fin.close();
                return;
            }
        }
    }
    for(int i=0;i<saved_rows;i++) {
        for(int j=0;j<saved_cols;j++){
            fin>>tempFire[i][j];
        }
        for (int i=0; i<rows; i++) {
            for (int j=0; j<cols; j++) {
                fin>>tempmoved[i][j];
            }
        }
        for(int i=0;i<saved_rows;i++){
            for(int j=0;j<saved_cols;j++){
                m.grid[i][j]=temp[i][j];
                m.fireloc[i][j]=tempFire[i][j];
                m.moved[i][j]=tempmoved[i][j];
            }
        }
    }

    m.status="paused";
    if(cursorRow>=saved_rows||cursorRow<0||cursorCol>=saved_cols||cursorCol<0){
        cursorRow=0;
        cursorCol=0;
    }
    fin.close();
    cout<<"Game Loaded Successfully";

}
int main() {
    NewGrid();
    PrintmainMenu();
    char key;
    while(true)
    {
        if (_kbhit()) {
            key = _getch();
            if (key == 'w' || key == 'a' || key == 'd' || key == 's') {
                MoveCursor(key);
                system("cls");
                ShowGrid();
            } else if (key == '-'|| key == '+') {
                UpdateSpeed(key);
            } else if (key == '1' || key == '2' || key == '3' || key == '4' || key == '5') {
                ChangeMaterial(key);
            } else if (key == ' ') {
                PlaceMaterial();
                system("cls");
                ShowGrid();
            } else if (key == 'e')
            {
                Erase_Material();
            }
            else if (key == 'p') {
                changeStatus();
            } else if (key == 'n' && m.status == "paused") {
                UpdateGrid();
                system("cls");
                ShowGrid();
            }
            if (key=='q')
            {
                Save_File();
                exit(0);
            }
            if (key=='l'||key=='L')
            {
                Load_File();
            }
            if (key=='c'||key=='C')
            {
                Clear_Grid();
                system("cls");
                ShowGrid();
            }
            if (key=='r'||key=='R')
            {
                Reset_Grid();
            }
            if (key=='h'||key=='H')
            {
                Help_Section();
            }
        }
        if (m.status == "running")
        {
            UpdateGrid();
            system("cls");
            ShowGrid();
            if (m.speed == 1) {
                Sleep(1000);
            } else if (m.speed == 2) {
                Sleep(500);
            } else if (m.speed == 3) {
                Sleep(333);
            } else if (m.speed == 4) {
                Sleep(250);
            } else if (m.speed == 5)
            {
                Sleep(200);
            }
        }

    }
}