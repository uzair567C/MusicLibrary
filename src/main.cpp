#include <string>
#include <fstream>
#include <iostream>
#include "playlist.h"
#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
using namespace std;


 
int main()
{
    fstream file;
    file.open("data/AudioList.csv", ios::app | ios::out | ios::in);
    
    if (!file.is_open()) {
        cerr << "Error: Could not open file. Make sure the 'data' folder exists.\n";
        return 1;
    }

    // Check if the file is brand new (0 bytes) and write the header
    if (file.peek() == ifstream::traits_type::eof()) {
        file << "Title,Artist,Duration,FilePath\n";
    }
 
    file.close();
    return 0;
}