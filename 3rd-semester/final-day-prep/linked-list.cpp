#include<iostream>
#include<string>
using namespace std;

struct Node{
    int data;
    Node* next;
    Node* prev;

    Node(int d){
        data = d;
        next = nullptr;
        prev = nullptr;
    }
};

void printList(Node*& head){
    Node* current = head;
    while(current != nullptr){
        cout << current->data << "<->";
        current = current->next;
    }
    cout << "NULL\n";
}

void insert(Node*& head, Node*& tail, int value){
    Node* newNode = new Node(value);

    if(head == nullptr){
        head = newNode;
        tail = newNode;
        return;
    }else if(head == tail){
        tail = newNode;
        head->next = tail;
        tail->prev = head;
        tail->next = nullptr;
    }else{
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
}

void insertAtHead(Node*& head, int value){
    Node* newNode = new Node(value);

    newNode->next = head;
    newNode->prev = nullptr;
    head->prev = newNode;

    head = newNode;
}

void insertAtPos(Node*& head, int pos, int value){
    Node* newNode = new Node(value);

    Node* current = head;
    // 1 based 
    int i = 1;
    while(current != nullptr && i<pos){
        current = current->next;
        i++;
    }

    newNode->next = current;
    newNode->prev = current->prev;

    current->prev->next = newNode;
    current->prev = newNode;
}

void deleteNode(Node*& head, Node*& tail, int key){
    if(head == nullptr){
        cout << "Linked list is empty! Nothing to delete!";
        return;
    }

    Node* current = head;   
    // 1 based
    while(current != nullptr && current->data != key){
        current = current->next;
    };

    if(current == nullptr){
        cout << "This is no node in the list with value " << key << endl;
        return;
    }

    if(current == head && current == tail){
        head = nullptr;
        tail = nullptr;
    }else if(current == head){
        head = current->next;
        head->prev = nullptr;
    }else if(current == tail){
        tail = current->prev;
        tail->next = nullptr;
    }else{
        current->prev->next = current->next;
        current->next->prev = current->prev;
    }

    delete current;

}

Node* search(Node*& head, int key){
    Node* current = head;

    while(current != nullptr){
        if(current->data == key){
            return current;
        }

        current = current->next;
    }

    // key not found
    if(current == nullptr){
        cout << "Key not found!\n";
        return nullptr;
    }
};

void reverseList(Node*& head, Node*& tail){
    Node* current = head;
    while(current != nullptr){
        Node* temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }

    Node* temp = head;
    head = tail;
    tail = temp;
}

int main(){
    Node* head  = new Node(110);
    Node* tail = head;

    insert(head, tail, 120);
    insert(head, tail, 130);
    insert(head, tail, 140);
    // insertAtPos(head, tail, 120);
    
    printList(head);

    insertAtPos(head, 3, 125);

    printList(head);

    insertAtHead(head, 150);

    printList(head);

    reverseList(head, tail);

    printList(head);

    deleteNode(head, tail,111);

    printList(head);

    return 0;
}

