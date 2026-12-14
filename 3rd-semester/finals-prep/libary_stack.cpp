#include<iostream>
#include<string>
#include<stack>

using namespace std;

void showHistory(stack<string> history){
    if(history.empty()){
        cout << "Stack is empty!\n";
        return;
    }

    cout << "-- Current Stack History --\n";
    while(!history.empty()){
        cout << "[ " << history.top() << " ]" << endl; 
        history.pop();
    }
    cout << "--------------------------\n";
}

void undoAction(stack<string>& history){
    cout << "Undo: [" << history.top() << " ]" << endl;
    history.pop();
}

int main(){
    stack<string> history;
    
    history.push("Type ('MF DOOM')");
    history.push("Delete ('MF DOOM')");
    history.push("Type ('i have a third leg')");

    cout << "Recent action: [ " << history.top() << " ]" << endl;

    for(int i=0; i<=1; i++){
        undoAction(history);
        showHistory(history);
    }

    return 0;
}