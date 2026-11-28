#include "Appeal.hpp"

class BST {
    struct Node {
        Appeal data;
        Node* left;
        Node* right;
        Node(const Appeal& a) : data(a), left(nullptr), right(nullptr) {}
    };
    Node* root = nullptr;

    Node* insert(Node* node, const Appeal& a, bool& inserted) {
        if (node == nullptr) {
            inserted = true;
            return new Node(a);
        }
        if (a.id < node->data.id) node->left = insert(node->left, a, inserted);
        else if (a.id > node->data.id) node->right = insert(node->right, a, inserted);
        return node;
    }
};
