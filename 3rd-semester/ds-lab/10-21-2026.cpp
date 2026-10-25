#include <iostream>
#include <string>
#include <cctype>
#include <algorithm>
#include <stack>
using namespace std;

struct Node
{
    int data;
    Node *link;
};

void display(Node*& head){
    Node* cur = head;
    while (cur != nullptr)
    {
        cout << cur->data << "->";
        cur = cur->link;
    }
    cout << "nullptr";
};

void insertion(Node*& head, int val){
    Node* n = new Node;
    n->data = val;
    n->link = nullptr;

    if(head == nullptr){
        head = n;
    }else{
        Node* curr = head;
        while(curr->link != nullptr){
            curr = curr->link;
        }

        curr->link = n;
    }
};

void insert_start(Node*& head, int val) {     
    Node* n = new Node;
    n->data = val;
    n->link = nullptr;

    if(head == nullptr){
        head = n;
    }else{
        n->link = head;
        head = n;
    }
}

void insert_at(Node*& head, int pos, int val) { 
    if (pos == 0) { 
        insert_start(head, val); 
        return; 
    }

    Node* cur = head;
    for (int i = 1; cur && i < pos; i++){
        cur = cur->link;
    } 

    Node* n = new Node;
    n->data = val;
    n->link = cur->link;                    
    cur->link = n;                        
}

Node* search(Node*& head, int key) {
    Node* curr = head;
    while (curr != nullptr && curr->data != key){
        curr = curr->link;
    }

    if(curr == nullptr){
        cout << "Not Found";
        return nullptr;
    }

    cout << "Found";
    return curr;   
}

int main(){
    Node* head = nullptr;

    insertion(head,4);
    insertion(head,5);
    insertion(head,6);
    insertion(head,7);
    insertion(head,8);

    insert_start(head,3);

    display(head);

    return 0;
}