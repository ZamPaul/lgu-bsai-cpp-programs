#include<iostream>
using namespace std;


struct Node{
    int data;
    Node* next;

    Node(int d) : data(d), next(nullptr) {}
};

void printList(Node* head){
    Node* current = head;

    while(current != nullptr){
        cout << current->data << "->";
        current = current->next;
    }

    cout << "NULL\n";
}
// time complexity:
// best case: O(n), avg case: O(n), worst case: O(n)

Node* searchNode(Node* head, int target){
    if(head == nullptr){
        cout << "Linked list is empty\n";
        return nullptr;
    }

    // loop through the list using current
    Node* current = head;
    while(current != nullptr && current->data != target){
        current = current->next;
    }

     // if current is null, target is not found
    if(current == nullptr){
        cout << "Target not found in linked list\n";
        return nullptr;
    }

    // target found
    cout << "Target found\n";
    return current;
}
// time complexity:
// best case: O(1), avg case: O(n), worst case: O(n)

void insertAtHead(Node*& head, Node*& tail, int data){
    Node* newNode = new Node(data);

    if(head == nullptr){
        head = newNode;
        tail = newNode;
    }else{
        newNode->next = head;
        head = newNode;
    }
}
// time complexity:
// best case: O(1), avg case: O(1), worst case: O(1)

void insertAtTail(Node*& head, Node*& tail, int data){
    Node* newNode = new Node(data);

    if(head == nullptr){
        head = newNode;
        tail = newNode;
    }else{
        tail->next = newNode;
        tail = newNode;
    }
}
// time complexity:
// best case: O(1), avg case: O(1), worst case: O(1)

void insertAtPos(Node*& head, Node*& tail, int pos, int data){
    Node* newNode = new Node(data);

    if(head == nullptr || pos <= 1){
        insertAtHead(head, tail, data);
        return;
    }

    int i = 1;
    Node* current = head;
    while(current != nullptr && i<pos-1){
        current = current->next;
        i++;
    }

    if(current == nullptr){
        cout << "Position out of range\n";
        return;
    }

    newNode->next = current->next;
    current->next = newNode;
}
// time complexity:
// best case: O(1), avg case: O(n), worst case: O(n)

void deleteNode(Node*& head, int target){
    if(head == nullptr){
        cout << "Linked list is empty\n";
        return;
    }

    if(head->data == target){
        Node* temp = head;
        head = head->next;
        delete temp;
        return;
    }
    
    Node* current = head;
    while(current->next != nullptr && current->next->data != target){
        current = current->next;
    }

    if(current->next == nullptr){
        cout << target << "does not exist in the linked list\n";
        return;
    }

    Node* temp = current->next;
    current->next = temp->next;
    delete temp;
}
// time complexity:
// best case: O(1), avg case: O(n), worst case: O(n)

void reverseList(Node*& head) {
    Node* prev = nullptr;
    Node* curr = head;
    Node* next = nullptr;

    while (curr != nullptr) {
        next = curr->next;  // Save the next node
        curr->next = prev;  // Reverse the current node's pointer
        prev = curr;        // Move prev one step forward
        curr = next;        // Move curr one step forward
    }

    head = prev; // prev is the new head
}

int main(){
    Node* head = new Node(29);
    Node* tail = head;

    printList(head);
    insertAtHead(head, tail, 30);
    printList(head);

    insertAtHead(head, tail, 50);
    printList(head);

    insertAtTail(head, tail, 66);
    printList(head);

    insertAtPos(head, tail, 4, 55);
    printList(head);

    searchNode(head, 66);

    deleteNode(head, 55);
    printList(head);

    cout << "After reversing: \n";
    reverseList(head);
    printList(head);

    return 0;
}