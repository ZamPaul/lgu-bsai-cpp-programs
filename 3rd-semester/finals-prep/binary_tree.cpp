#include<iostream>
#include<string>
using namespace std;

struct Node{
    int data;
    Node* left;
    Node* right;

    Node(int d) : data(d), left(nullptr), right(nullptr){}
};

Node* minNode(Node* n){
    while(n->left){
        n = n->left;
    }

    return n;
}
// time complexity:
// best case: O(1), avg case: O(log n), worst case: O(n)

Node* maxNode(Node* n){
    while(n->right){
        n = n->right;
    }

    return n;
}
// time complexity:
// best case: O(1), avg case: O(log n), worst case: O(n)

void destroy(Node* n){
    if(!n) return;
    destroy(n->left);
    destroy(n->right);

    delete n;
}
// time complexity:
// best case: O(n), avg case: O(n), worst case: O(n)

Node* insert(Node* root, int data){
    // base case
    if(!root) return new Node(data);
    if(data < root->data) root->left = insert(root->left, data);
    else if(data > root->data) root->right = insert(root->right, data);
    return root;
}
// time complexity:
// best case: O(1), avg case: O(log n), worst case: O(n)

void inOrder(Node* root){
    if(!root) return;
    inOrder(root->left);
    cout << root->data << " ";
    inOrder(root->right);
}
// time complexity:
// best case: O(n), avg case: O(n), worst case: O(n)

bool search(Node* root, int key){
    if(!root) return false;
    if(root->data == key) return true;
    return root->data < key ? search(root->left, key) : search(root->right, key);
}
// time complexity:
// best case: O(1), avg case: O(log n), worst case: O(n)

void display(Node* root){
    cout << "Binary tree(ascending order): \n";
    inOrder(root);
}

int main(){    
    int arr[6] = {49, 45, 21, 2, 13, 45};

    Node* root = nullptr;
    for(int val : arr){
        root = insert(root, val);
    }

    cout << root->data;

    display(root);

    int key;
    cout << "\nEnter a value to search: ";
    cin >> key;

    cout << key << (search(root, key) ? " does exist " : " does not exist ") << "in the binary tree.\n";

    Node* min = minNode(root);
    cout << "Mininum Node: " << min->data << endl;
    
    Node* max = maxNode(root);
    cout << "Maximum Node: " << max->data << endl;

    return 0;
}