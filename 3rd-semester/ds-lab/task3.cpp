#include <iostream>
#include <string>
#include <stack>
using namespace std;


int main(){
    stack<string> history;

    while(true){
        string choice;

        cout << "-- Select Menu --\n";
        cout << "1. Open a new website\n";
        cout << "2. Go back(enter: y)\n";
        cout << "3. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        if(choice == "1"){
            string website;
            cout << "Enter website: ";
            cin >> website;
            history.push(website);
            
            cout << "\n---------------------------------\n";
            cout << "|   Current website: " << history.top() << "      |";
            cout << "\n---------------------------------\n";
            cout << '\n';
        }else if(choice == "2" || choice == "y"){
            history.pop();

            if(history.empty()){
                cout << "Browser history is empty, no page to display\n";  
            }else{
                cout << "\n---------------------------------\n"; 
                cout << "|   Current website: " << history.top() << "      |";
                cout << "\n---------------------------------\n";
                cout << '\n';
            }

        }else if(choice == "3"){
            break;
        }else{
            cout << "Invalid input.\n";
        }
    }

    return 0;
}