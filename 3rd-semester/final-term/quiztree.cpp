#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
    Node(int v) : data(v), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int v) {
    if (!root) return new Node(v);
    if (v < root->data) root->left = insert(root->left, v);
    else if (v > root->data) root->right = insert(root->right, v);
    return root;
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

bool search(Node* root, int v) {
    if (!root) return false;
    if (v == root->data) return true;
    return v < root->data ? search(root->left, v) : search(root->right, v);
}

int main() {
    Node* root = nullptr;
    int arr[7] = {50, 30, 70, 20, 40, 60, 80};
    for (int x = 0; x<=6; x++){
        root = insert(root, arr[x]);
    }

    cout << "Registration numbers (ascending): ";
    inorder(root);
    cout << endl;

    int key;
    cout << "Enter registration number to search: ";
    cin >> key;
    cout << key << (search(root, key) ? " exists." : " does not exist.") << endl;

    int n;
    cout << "Enter new registration number to insert: ";
    cin >> n;
    root = insert(root, n);

    cout << "Updated registration numbers (ascending): ";
    inorder(root);
    cout << endl;

    return 0;
}