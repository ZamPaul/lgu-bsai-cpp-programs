#include<iostream>
#include<string>
using namespace std;

class Node{
    private:
        int data;
        Node* next;
        Node* prev;

    public:
        Node(){
            this->next = nullptr;
            this->prev = nullptr;
        }

        Node(int d){
            this->data = d;
            this->next = nullptr;
            this->prev = nullptr;
        }

        int getData(){
            return data;
        }

        void setData(int d){
            this->data = d;
        }

        void setNext(Node*& ptr){
            this->next = ptr;
        }
        
        Node* nextPtr(){
            return this->next;
        }

        void setPrev(Node*& ptr){
            this->prev = ptr;
        }

        Node* prevPtr(){
            return this->prev;
        }
};

class LinkedList{
    private:
        Node* head;
        Node* tail;

    public:
        LinkedList(){
            cout << "No Head and tail initialised." << endl;
            head = nullptr;
            tail = nullptr;
        }

        LinkedList(int data){
            head = new Node(data);
            tail = head;
            cout << "Head and Tail initialised with value " << data << endl;
        }

        LinkedList(int hdata, int tdata){
            head = new Node(hdata);
            tail = new Node(tdata);
            head->setNext(tail);
            tail->setPrev(head);
            cout << "Head initialised with value " << hdata << endl;
            cout << "Tail initialised with value " << tdata << endl;
        }

        void displayList(){
            Node* current = head;
            while(current != nullptr){
                cout << "[ " << current->getData() << " ]" << "<->";
                current = current->nextPtr();
            }
            cout << "[ NULL ]\n";
        }

        void insertAtHead(int value){
            Node* newNode = new Node(value);

            if(head == nullptr){
                head = newNode;
                tail = newNode;
            }

            newNode->setNext(head);
            head->setPrev(newNode);

            head = newNode;
        }

        void insert(int value){
            Node* newNode = new Node(value);

            if(head == nullptr){
                head = newNode;
                tail = newNode;
            }

            tail->setNext(newNode);
            newNode->setPrev(tail);
            tail = newNode;
        }

        void insertAtPos(int value, int pos){
            Node* newNode = new Node(value);

            int i = 1;
            Node* current = head;
            while(i < pos){
                current = current->nextPtr();
                i++;
            }

            Node* temp = current->prevPtr();
            temp->setNext(newNode);
            current->setPrev(newNode);
            newNode->setPrev(temp);
            newNode->setNext(current);
        }
};

int main(){
    LinkedList list(20);
    list.insert(59);
    list.insert(55);
    list.displayList();
    list.insertAtPos(51, 2);
    list.displayList();
    // list.insertAtPos({val})
    // list.insertHead(27);
    // list.displayList();
    

    return 0;
}


