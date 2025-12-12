#include "splay-tree.h"
#include <algorithm>

// Node constructor implementation
Node::Node(int key, Node *parent) : key(key), left(nullptr), right(nullptr), parent(parent) {}

// SplayTree constructor
SplayTree::SplayTree() : root(nullptr) {}

// SplayTree destructor
SplayTree::~SplayTree() {
    clear(root);
}

void SplayTree::clear(Node *node) {
    if (node == nullptr) return;
    
    clear(node->left);
    clear(node->right);
    delete node;
}

void SplayTree::rotateLeft(Node *x) {
    Node *y = x->right;
    if (!y) return;
    
    // Perform rotation
    x->right = y->left;
    if (y->left != nullptr) {
        y->left->parent = x;
    }
    
    y->parent = x->parent;
    
    if (x->parent == nullptr) {
        root = y;
    } else if (x == x->parent->left) {
        x->parent->left = y;
    } else {
        x->parent->right = y;
    }
    
    y->left = x;
    x->parent = y;
}

void SplayTree::rotateRight(Node *x) {
    Node *y = x->left;
    if (!y) return;
    
    // Perform rotation
    x->left = y->right;
    if (y->right != nullptr) {
        y->right->parent = x;
    }
    
    y->parent = x->parent;
    
    if (x->parent == nullptr) {
        root = y;
    } else if (x == x->parent->right) {
        x->parent->right = y;
    } else {
        x->parent->left = y;
    }
    
    y->right = x;
    x->parent = y;
}

void SplayTree::rotate_left(Node *x) {  // Public version
    rotateLeft(x);
}

void SplayTree::rotate_right(Node *x) {  // Public version
    rotateRight(x);
}

int SplayTree::splay(Node *node) {
    if (node == nullptr) return 0;
    
    int rotations = 0;
    
    while (node->parent != nullptr) {
        Node *parent = node->parent;
        Node *grandparent = parent->parent;
        
        if (grandparent == nullptr) {
            // Zig step
            if (node == parent->left) {
                rotateRight(parent);
            } else {
                rotateLeft(parent);
            }
            rotations++;
        } else {
            // Zig-zag or zig-zig step
            bool nodeIsLeftChild = (node == parent->left);
            bool parentIsLeftChild = (parent == grandparent->left);
            
            if (nodeIsLeftChild == parentIsLeftChild) {
                // Zig-zig case
                if (nodeIsLeftChild) {
                    rotateRight(grandparent);
                    rotateRight(parent);
                } else {
                    rotateLeft(grandparent);
                    rotateLeft(parent);
                }
                rotations += 2;
            } else {
                // Zig-zag case (counts as 1 rotation according to problem statement)
                if (nodeIsLeftChild) {
                    rotateRight(parent);
                    rotateLeft(grandparent);
                } else {
                    rotateLeft(parent);
                    rotateRight(grandparent);
                }
                rotations += 1;  // According to the problem description, zig-zag counts as 1 rotation
            }
        }
    }
    
    return rotations;
}

void SplayTree::insert(int key) {
    if (root == nullptr) {
        root = new Node(key, nullptr);
        return;
    }
    
    Node *current = root;
    Node *parent = nullptr;
    
    // Find the position to insert
    while (current != nullptr) {
        if (key == current->key) {
            // Key already exists, don't insert anything
            return;
        }
        parent = current;
        if (key < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    
    // Create new node
    Node *new_node = new Node(key, parent);
    
    if (key < parent->key) {
        parent->left = new_node;
    } else {
        parent->right = new_node;
    }
}

Node *SplayTree::find(int key) const {
    Node *current = root;
    
    while (current != nullptr) {
        if (key == current->key) {
            return current;
        } else if (key < current->key) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    
    return nullptr;
}

int SplayTree::getHeight() const {
    return getHeight(root);
}

int SplayTree::getHeight(Node *node) const {
    if (node == nullptr) return -1;  // Height of empty subtree is -1
    
    int leftHeight = getHeight(node->left);
    int rightHeight = getHeight(node->right);
    
    return std::max(leftHeight, rightHeight) + 1;
}

int SplayTree::height(const Node *node) const {
    if (node == nullptr) return -1;  // Height of empty subtree is -1
    
    int leftHeight = height(node->left);
    int rightHeight = height(node->right);
    
    return std::max(leftHeight, rightHeight) + 1;
}