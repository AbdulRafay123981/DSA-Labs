#include "BST.h"

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>

Node::Node(int value, Node* parentNode)
    : data(value), parent(parentNode), left(nullptr), right(nullptr) {}

BST::BST() : root(nullptr) {}

BST::BST(int arr[], int size) : root(nullptr) {
    if (arr == nullptr || size <= 0) {
        return;
    }

    std::vector<int> values(arr, arr + size);
    std::sort(values.begin(), values.end());
    root = buildBalanced(values, 0, static_cast<int>(values.size()) - 1, nullptr);
}

BST::~BST() {
    destroyTree(root);
}

bool BST::isEmpty() const {
    return root == nullptr;
}

Node* BST::getTree() const {
    return root;
}

void BST::destroyTree(Node* T) {
    if (T == nullptr) {
        return;
    }

    destroyTree(T->left);
    destroyTree(T->right);
    delete T;
}

Node* BST::insertNode(int x) {
    Node* parentNode = nullptr;
    Node* current = root;

    while (current != nullptr) {
        parentNode = current;
        // Equal values are inserted on the right.
        current = (x < current->data) ? current->left : current->right;
    }

    Node* inserted = new Node(x, parentNode);

    if (parentNode == nullptr) {
        root = inserted;
    } else if (x < parentNode->data) {
        parentNode->left = inserted;
    } else {
        parentNode->right = inserted;
    }

    return inserted;
}

Node* BST::findNode(int x) const {
    Node* current = root;
    Node* last = nullptr;

    while (current != nullptr) {
        last = current;

        if (x == current->data) {
            return current;
        }

        current = (x < current->data) ? current->left : current->right;
    }

    // As requested, return the last node visited before reaching nullptr.
    return last;
}

Node* BST::minimum(Node* T) const {
    if (T == nullptr) {
        return nullptr;
    }

    while (T->left != nullptr) {
        T = T->left;
    }

    return T;
}

void BST::transplant(Node* oldNode, Node* newNode) {
    if (oldNode->parent == nullptr) {
        root = newNode;
    } else if (oldNode == oldNode->parent->left) {
        oldNode->parent->left = newNode;
    } else {
        oldNode->parent->right = newNode;
    }

    if (newNode != nullptr) {
        newNode->parent = oldNode->parent;
    }
}

bool BST::deleteNode(int x) {
    bool deleted = false;
    Node* current = root;

    // Search again after each deletion so every occurrence is removed.
    while (current != nullptr) {
        if (current->data == x) {
            Node* nodeToDelete = current;

            if (nodeToDelete->left == nullptr) {
                transplant(nodeToDelete, nodeToDelete->right);
            } else if (nodeToDelete->right == nullptr) {
                transplant(nodeToDelete, nodeToDelete->left);
            } else {
                Node* successor = minimum(nodeToDelete->right);

                if (successor->parent != nodeToDelete) {
                    transplant(successor, successor->right);
                    successor->right = nodeToDelete->right;
                    successor->right->parent = successor;
                }

                transplant(nodeToDelete, successor);
                successor->left = nodeToDelete->left;
                successor->left->parent = successor;
            }

            delete nodeToDelete;
            deleted = true;
            current = root;
        } else {
            current = (x < current->data) ? current->left : current->right;
        }
    }

    return deleted;
}

void BST::inOrderTraversal(Node* T) const {
    if (T == nullptr) return;

    inOrderTraversal(T->left);
    std::cout << T->data << ' ';
    inOrderTraversal(T->right);
}

void BST::preOrderTraversal(Node* T) const {
    if (T == nullptr) return;

    std::cout << T->data << ' ';
    preOrderTraversal(T->left);
    preOrderTraversal(T->right);
}

void BST::postOrderTraversal(Node* T) const {
    if (T == nullptr) return;

    postOrderTraversal(T->left);
    postOrderTraversal(T->right);
    std::cout << T->data << ' ';
}

int BST::NumberOfNodes(Node* T) const {
    if (T == nullptr) return 0;

    return 1 + NumberOfNodes(T->left) + NumberOfNodes(T->right);
}

// Height is measured in edges: an empty tree is -1 and a leaf is 0.
int BST::Height(Node* T) const {
    if (T == nullptr) return -1;

    return 1 + std::max(Height(T->left), Height(T->right));
}

bool BST::isBSTRange(Node* T, long long lower, long long upper) const {
    if (T == nullptr) return true;

    // Duplicates are allowed on the right, never in a left subtree.
    if (T->data < lower || T->data >= upper) return false;

    return isBSTRange(T->left, lower, T->data) &&
           isBSTRange(T->right, T->data, upper);
}

bool BST::isBST(Node* T) const {
    return isBSTRange(T, std::numeric_limits<long long>::lowest(),
                      std::numeric_limits<long long>::max());
}

void BST::LeafNodes(Node* T) const {
    if (T == nullptr) return;

    if (T->left == nullptr && T->right == nullptr) {
        std::cout << T->data << ' ';
        return;
    }

    LeafNodes(T->left);
    LeafNodes(T->right);
}

bool BST::isSparseTree(Node* T) const {
    if (T == nullptr) return false;

    const int height = Height(T);
    const int nodes = NumberOfNodes(T);

    // A tree of height h can contain (2^(h+1))-1 nodes.
    // Use long double to avoid integer overflow for unusually tall trees.
    const long double maximumNodes =
        std::pow(2.0L, static_cast<long double>(height + 1)) - 1.0L;

    return static_cast<long double>(nodes) < maximumNodes / 2.0L;
}

void BST::visualizeTree(Node* T) const {
    if (T == nullptr) {
        std::cout << "(empty tree)\n";
        return;
    }

    visualizeTree(T, 0);
}

void BST::visualizeTree(Node* T, int depth) const {
    if (T == nullptr) return;

    visualizeTree(T->right, depth + 1);

    for (int i = 0; i < depth; ++i) {
        std::cout << "    ";
    }
    std::cout << T->data << '\n';

    visualizeTree(T->left, depth + 1);
}

Node* BST::buildBalanced(const std::vector<int>& values,
                         int first, int last, Node* parent) {
    if (first > last) return nullptr;

    // Pick near the middle, then move left over equal values so duplicates
    // remain in the right subtree and the BST ordering rule stays valid.
    int middle = first + (last - first) / 2;
    while (middle > first && values[middle - 1] == values[middle]) {
        --middle;
    }

    // Pick randomly from the central portion of the available range.
    // Moving to the first equal value preserves the duplicate-on-right rule.
    const int centralFirst = first + (last - first) / 4;
    const int centralLast = first + (3 * (last - first)) / 4;
    if (centralFirst <= centralLast) {
        static std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> distribution(centralFirst, centralLast);
        middle = distribution(generator);
        while (middle > first && values[middle - 1] == values[middle]) {
            --middle;
        }
    }

    Node* node = new Node(values[middle], parent);
    node->left = buildBalanced(values, first, middle - 1, node);
    node->right = buildBalanced(values, middle + 1, last, node);
    return node;
}

void BST::savePreOrder(Node* T, std::ostream& output) const {
    if (T == nullptr) {
        output << "# ";
        return;
    }

    output << T->data << ' ';
    savePreOrder(T->left, output);
    savePreOrder(T->right, output);
}

bool BST::saveToFile(const std::string& filename) const {
    std::ofstream output(filename);
    if (!output) return false;

    output << "BST1\n";
    savePreOrder(root, output);
    output << '\n';

    return static_cast<bool>(output);
}

Node* BST::loadPreOrder(std::istream& input, Node* parent, bool& valid) {
    std::string token;
    if (!(input >> token)) {
        valid = false;
        return nullptr;
    }

    if (token == "#") return nullptr;

    try {
        std::size_t used = 0;
        const int value = std::stoi(token, &used);
        if (used != token.size()) {
            valid = false;
            return nullptr;
        }

        Node* node = new Node(value, parent);
        node->left = loadPreOrder(input, node, valid);
        node->right = loadPreOrder(input, node, valid);

        if (!valid) {
            destroyTree(node);
            return nullptr;
        }

        return node;
    } catch (...) {
        valid = false;
        return nullptr;
    }
}

bool BST::loadFromFile(const std::string& filename) {
    std::ifstream input(filename);
    if (!input) return false;

    std::string version;
    if (!(input >> version) || version != "BST1") return false;

    bool valid = true;
    Node* loadedRoot = loadPreOrder(input, nullptr, valid);

    if (!valid) {
        destroyTree(loadedRoot);
        return false;
    }

    std::string extra;
    if (input >> extra) {
        destroyTree(loadedRoot);
        return false;
    }

    destroyTree(root);
    root = loadedRoot;
    return true;
}
