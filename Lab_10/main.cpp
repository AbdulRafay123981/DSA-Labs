#include "BST.h"

#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {
    int readInteger(const std::string& prompt) {
        int value;

        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                return value;
            }

            std::cout << "Please enter a valid integer.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    void printMenu() {
        std::cout << "\n========== BINARY SEARCH TREE =========="
                  << "\n1. Insert a value"
                  << "\n2. Search for a value"
                  << "\n3. Delete all occurrences of a value"
                  << "\n4. In-order traversal"
                  << "\n5. Pre-order traversal"
                  << "\n6. Post-order traversal"
                  << "\n7. Number of nodes"
                  << "\n8. Height of tree"
                  << "\n9. Check whether tree is a BST"
                  << "\n10. Print leaf nodes"
                  << "\n11. Check whether tree is sparse"
                  << "\n12. Visualize tree"
                  << "\n13. Save tree"
                  << "\n14. Load tree"
                  << "\n0. Exit"
                  << "\n========================================\n";
    }

    void printValues(const std::string& label, const BST& tree,
                     void (BST::*traversal)(Node*) const) {
        std::cout << label;
        if (tree.isEmpty()) {
            std::cout << "(empty)";
        } else {
            (tree.*traversal)(tree.getTree());
        }
        std::cout << '\n';
    }
}

int main() {
    BST tree;
    bool running = true;

    while (running) {
        printMenu();
        const int choice = readInteger("Choose an option: ");

        switch (choice) {
        case 1: {
            const int value = readInteger("Value to insert: ");
            Node* inserted = tree.insertNode(value);
            std::cout << "Inserted " << inserted->data << ".\n";
            break;
        }
        case 2: {
            const int value = readInteger("Value to search: ");
            if (tree.isEmpty()) {
                std::cout << "The tree is empty.\n";
                break;
            }

            Node* result = tree.findNode(value);
            if (result->data == value) {
                std::cout << "Found " << value << ".\n";
            } else {
                std::cout << value << " was not found. Last visited node: "
                          << result->data << ".\n";
            }
            break;
        }
        case 3: {
            const int value = readInteger("Value to delete: ");
            if (tree.deleteNode(value)) {
                std::cout << "All occurrences of " << value << " were deleted.\n";
            } else {
                std::cout << value << " was not found.\n";
            }
            break;
        }
        case 4:
            printValues("In-order: ", tree, &BST::inOrderTraversal);
            break;
        case 5:
            printValues("Pre-order: ", tree, &BST::preOrderTraversal);
            break;
        case 6:
            printValues("Post-order: ", tree, &BST::postOrderTraversal);
            break;
        case 7:
            std::cout << "Number of nodes: "
                      << tree.NumberOfNodes(tree.getTree()) << '\n';
            break;
        case 8:
            std::cout << "Height (in edges): "
                      << tree.Height(tree.getTree()) << '\n';
            break;
        case 9:
            std::cout << (tree.isBST(tree.getTree())
                              ? "The tree satisfies BST ordering.\n"
                              : "The tree does NOT satisfy BST ordering.\n");
            break;
        case 10:
            std::cout << "Leaf nodes: ";
            tree.LeafNodes(tree.getTree());
            std::cout << '\n';
            break;
        case 11:
            std::cout << (tree.isSparseTree(tree.getTree())
                              ? "The tree is less than 50% full.\n"
                              : "The tree is not less than 50% full.\n");
            break;
        case 12:
            std::cout << "Tree (right side appears at the top):\n";
            tree.visualizeTree(tree.getTree());
            break;
        case 13: {
            std::string filename;
            std::cout << "File name (for example tree.txt): ";
            std::cin >> filename;
            std::cout << (tree.saveToFile(filename)
                              ? "Tree saved successfully.\n"
                              : "Could not save the tree.\n");
            break;
        }
        case 14: {
            std::string filename;
            std::cout << "File name to load: ";
            std::cin >> filename;
            std::cout << (tree.loadFromFile(filename)
                              ? "Tree loaded successfully.\n"
                              : "Could not load the tree. The current tree was kept.\n");
            break;
        }
        case 0:
            running = false;
            std::cout << "Goodbye!\n";
            break;
        default:
            std::cout << "Invalid option. Choose a number from 0 to 14.\n";
        }
    }

    return 0;
}
