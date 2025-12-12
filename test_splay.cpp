#include "splay-tree.h"
#include <iostream>

int main() {
    SplayTree tree;
    
    // Test insert
    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(3);
    tree.insert(7);
    
    // Test find
    Node* found = tree.find(7);
    if (found) {
        std::cout << "Found: " << found->key << std::endl;
    } else {
        std::cout << "Not found" << std::endl;
    }
    
    // Test getHeight
    std::cout << "Height: " << tree.getHeight() << std::endl;
    
    // Test splay
    if (found) {
        int rotations = tree.splay(found);
        std::cout << "Rotations for splaying node 7: " << rotations << std::endl;
        std::cout << "New height: " << tree.getHeight() << std::endl;
    }
    
    return 0;
}