#include <fstream>
#include <string>
#include <iostream>
using namespace std;

int main(){
    // firstly reading data from the file
    ofstream outFile("D:/cpp-apps/lgu-cpp-programs/Oop-file-handling/hamza.txt");

    if(!outFile){
        cout << "Error opening file!\n";
        return 0;
    }

    outFile << "Student Name: Hamza Murid\n";
    outFile << "Some sample data\n"; 

    outFile.close();

    cout << "Student added successfully";

    return 0;
}