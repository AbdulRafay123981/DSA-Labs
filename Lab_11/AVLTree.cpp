#include "AVLTree.h"
#include <algorithm>
#include <iostream>
#include <limits>

AVLNode::AVLNode(int value, AVLNode* parentNode)
    : data(value), balanceFactor(0), parent(parentNode), left(nullptr), right(nullptr) {}
AVLTree::AVLTree() : root(nullptr) {}
AVLTree::~AVLTree() { destroyTree(root); }

void AVLTree::destroyTree(AVLNode* T) {
    if (!T) return;
    destroyTree(T->left); destroyTree(T->right); delete T;
}
int AVLTree::height(AVLNode* T) const {
    if (!T) return 0;
    return 1 + std::max(height(T->left), height(T->right));
}
int AVLTree::balanceFactor(AVLNode* T) const {
    return T ? height(T->left) - height(T->right) : 0;
}
void AVLTree::updateBalance(AVLNode* T) {
    if (T) T->balanceFactor = balanceFactor(T);
}
bool AVLTree::validateAVL(AVLNode* T, AVLNode* expectedParent,
                          long long low, long long high) const {
    if (!T) return true;
    const int actual = balanceFactor(T);
    if (T->parent != expectedParent || T->data <= low || T->data >= high ||
        actual != T->balanceFactor || actual < -1 || actual > 1) return false;
    return validateAVL(T->left, T, low, T->data) &&
           validateAVL(T->right, T, T->data, high);
}
AVLNode* AVLTree::findNode(int x) const {
    AVLNode* current = root;
    while (current) {
        if (x == current->data) return current;
        current = x < current->data ? current->left : current->right;
    }
    return nullptr;
}
AVLNode* AVLTree::leftRotate(AVLNode* T) {
    if (!T || !T->right) return T;
    AVLNode* pivot = T->right;
    AVLNode* oldParent = T->parent;
    T->right = pivot->left;
    if (pivot->left) pivot->left->parent = T;
    pivot->left = T; T->parent = pivot; pivot->parent = oldParent;
    if (!oldParent) root = pivot;
    else if (oldParent->left == T) oldParent->left = pivot;
    else oldParent->right = pivot;
    updateBalance(T); updateBalance(pivot);
    return pivot;
}
AVLNode* AVLTree::rightRotate(AVLNode* T) {
    if (!T || !T->left) return T;
    AVLNode* pivot = T->left;
    AVLNode* oldParent = T->parent;
    T->left = pivot->right;
    if (pivot->right) pivot->right->parent = T;
    pivot->right = T; T->parent = pivot; pivot->parent = oldParent;
    if (!oldParent) root = pivot;
    else if (oldParent->left == T) oldParent->left = pivot;
    else oldParent->right = pivot;
    updateBalance(T); updateBalance(pivot);
    return pivot;
}
void AVLTree::rebalanceFrom(AVLNode* T) {
    while (T) {
        updateBalance(T);
        AVLNode* subtreeRoot = T;
        if (T->balanceFactor > 1) {
            if (balanceFactor(T->left) < 0) leftRotate(T->left); // LR
            subtreeRoot = rightRotate(T);                       // LL / LR
        } else if (T->balanceFactor < -1) {
            if (balanceFactor(T->right) > 0) rightRotate(T->right); // RL
            subtreeRoot = leftRotate(T);                           // RR / RL
        }
        updateBalance(subtreeRoot);
        T = subtreeRoot->parent;
    }
}
AVLNode* AVLTree::insertNode(int x) {
    AVLNode* parentNode = nullptr;
    AVLNode* current = root;
    while (current) {
        if (x == current->data) return nullptr; // reject duplicates
        parentNode = current;
        current = x < current->data ? current->left : current->right;
    }
    AVLNode* inserted = new AVLNode(x, parentNode);
    if (!parentNode) root = inserted;
    else if (x < parentNode->data) parentNode->left = inserted;
    else parentNode->right = inserted;
    rebalanceFrom(parentNode);
    return inserted;
}
AVLNode* AVLTree::minimum(AVLNode* T) const {
    if (!T) return nullptr;
    while (T->left) T = T->left;
    return T;
}
void AVLTree::transplant(AVLNode* u, AVLNode* v) {
    if (!u->parent) root = v;
    else if (u == u->parent->left) u->parent->left = v;
    else u->parent->right = v;
    if (v) v->parent = u->parent;
}
bool AVLTree::deleteNode(int x) {
    AVLNode* z = findNode(x);
    if (!z) return false;
    // Copy successor key, then physically remove the successor node.
    if (z->left && z->right) {
        AVLNode* successor = minimum(z->right);
        z->data = successor->data;
        z = successor;
    }
    AVLNode* child = z->left ? z->left : z->right;
    AVLNode* start = z->parent;
    transplant(z, child);
    if (!start) start = child;
    delete z;
    if (start) rebalanceFrom(start);
    return true;
}
void AVLTree::inOrderTraversal(AVLNode* T) const {
    if (!T) return;
    inOrderTraversal(T->left); std::cout << T->data << ' '; inOrderTraversal(T->right);
}
void AVLTree::inOrderTraversal() const {
    if (!root) std::cout << "(empty)";
    else inOrderTraversal(root);
    std::cout << '\n';
}
void AVLTree::visualizeTree(AVLNode* T, int depth) const {
    if (!T) return;
    visualizeTree(T->right, depth + 1);
    for (int i = 0; i < depth; ++i) std::cout << "    ";
    std::cout << T->data << " [BF=" << T->balanceFactor << "]\n";
    visualizeTree(T->left, depth + 1);
}
void AVLTree::visualizeTree() const {
    if (!root) std::cout << "(empty tree)\n";
    else visualizeTree(root, 0);
}
int AVLTree::getRootValue() const { return root ? root->data : 0; }
int AVLTree::getHeight() const { return height(root); }
bool AVLTree::isBalanced() const {
    return validateAVL(root, nullptr,
        static_cast<long long>(std::numeric_limits<int>::min()) - 1,
        static_cast<long long>(std::numeric_limits<int>::max()) + 1);
}
