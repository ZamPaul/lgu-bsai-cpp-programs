#include <iostream>
using namespace std;

struct Node {
    int val;
    Node* next;
    Node* prev;
    Node(int v) : val(v), next(nullptr), prev(nullptr) {}
};

class DoublyLinkedList {
    Node* head;
    Node* tail;
    int size;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), size(0) {}

    ~DoublyLinkedList() {
        while (head) {
            Node* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    void pushBack(int v) {
        Node* n = new Node(v);
        if (!tail) head = tail = n;
        else {
            n->prev = tail;
            tail->next = n;
            tail = n;
        }
        size++;
    }

    void pushFront(int v) {
        Node* n = new Node(v);
        if (!head) head = tail = n;
        else {
            n->next = head;
            head->prev = n;
            head = n;
        }
        size++;
    }

    bool insertAt(int pos, int v) {
        if (pos < 1 || pos > size + 1) return false;
        if (pos == 1) { pushFront(v); return true; }
        if (pos == size + 1) { pushBack(v); return true; }

        Node* cur = head;
        for (int i = 1; i < pos; i++) cur = cur->next;

        Node* n = new Node(v);
        n->prev = cur->prev;
        n->next = cur;
        cur->prev->next = n;
        cur->prev = n;
        size++;
        return true;
    }

    Node* find(int key) const {
        for (Node* cur = head; cur; cur = cur->next)
            if (cur->val == key) return cur;
        return nullptr;
    }

    void reverse() {
        Node* cur = head;
        while (cur) {
            swap(cur->next, cur->prev);
            cur = cur->prev;
        }
        swap(head, tail);
    }

    void print() const {
        for (Node* cur = head; cur; cur = cur->next)
            cout << cur->val << " <-> ";
        cout << "NULL\n";
    }
};

int main() {
    DoublyLinkedList list;

    list.pushBack(110);
    list.pushBack(120);
    list.pushBack(130);
    list.pushBack(140);
    list.print();

    list.insertAt(3, 125);
    list.print();

    list.pushFront(150);
    list.print();

    list.reverse();
    list.print();

    if (!list.find(999)) cout << "Key not found!\n";

    return 0;
}