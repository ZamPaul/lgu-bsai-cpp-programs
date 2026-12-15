#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
    Node(int v) : data(v), left(nullptr), right(nullptr) {}
};

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}
// time complexity:
// best case: O(n), avg case: O(n), worst case: O(n)

void preorder(Node* root) {
    if (!root) return;
    cout << root->data << " ";
    preorder(root->left);
    preorder(root->right);
}
// root -> left -> right
// time complexity:
// best case: O(n), avg case: O(n), worst case: O(n)

void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data << " ";
}
// left -> right -> root
// time complexity:
// best case: O(n), avg case: O(n), worst case: O(n)

void levelOrder(Node* root) {
    if (!root) return;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* cur = q.front();
        q.pop();
        cout << cur->data << " ";
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
}
// root -> left -> right
// time complexity:
// best case: O(n), avg case: O(n), worst case: O(n)

int main() {
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->left = new Node(6);
    root->right->right = new Node(7);

    cout << "Inorder:    "; inorder(root);    cout << endl;
    cout << "Preorder:   "; preorder(root);   cout << endl;
    cout << "Postorder:  "; postorder(root);  cout << endl;
    cout << "LevelOrder: "; levelOrder(root); cout << endl;

    return 0;
}