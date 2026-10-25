#include <fstream>
#include <string>
#include <iostream>
using namespace std;

int main(){
    // firstly reading data from the file
    ofstream outFile("hamza.txt");

    outFile << "Student Name: Hamza Murid";
    outFile << "Some sample data: "; 

    outFile.close();

    return 0;
}