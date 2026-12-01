#include <iomanip>
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
int main() {
    string status = "";
    for (int i = 1; i <= 60; i++) {
        cout << "_";
    }
    cout << endl;
    for (int i = 1; i <= 20; i++) {
        cout << "|" << setw(60) << right << "|\n";
    }
    for (int i = 1; i <= 60; i++) {
        cout << "_";
    }
}
