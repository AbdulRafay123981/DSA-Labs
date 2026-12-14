#include "RBTree.h"
#include <iostream>
#include <limits>

RBNode::RBNode(int value, bool nodeColor)
    : data(value), color(nodeColor), parent(nullptr), left(nullptr), right(nullptr) {}
RBTree::RBTree() {
    NIL = new RBNode(0, false);
    NIL->left = NIL->right = NIL->parent = NIL;
    root = NIL;
}
RBTree::~RBTree() { destroyTree(root); delete NIL; }
void RBTree::destroyTree(RBNode* T) {
    if (T == NIL) return;
    destroyTree(T->left); destroyTree(T->right); delete T;
}
RBNode* RBTree::findNode(int x) const {
    RBNode* current = root;
    while (current != NIL) {
        if (x == current->data) return current;
        current = x < current->data ? current->left : current->right;
    }
    return nullptr;
}
void RBTree::leftRotate(RBNode* T) {
    RBNode* y = T->right;
    T->right = y->left;
    if (y->left != NIL) y->left->parent = T;
    y->parent = T->parent;
    if (T->parent == NIL) root = y;
    else if (T == T->parent->left) T->parent->left = y;
    else T->parent->right = y;
    y->left = T; T->parent = y;
}
void RBTree::rightRotate(RBNode* T) {
    RBNode* y = T->left;
    T->left = y->right;
    if (y->right != NIL) y->right->parent = T;
    y->parent = T->parent;
    if (T->parent == NIL) root = y;
    else if (T == T->parent->right) T->parent->right = y;
    else T->parent->left = y;
    y->right = T; T->parent = y;
}
RBNode* RBTree::insertNode(int x) {
    RBNode* parentNode = NIL;
    RBNode* current = root;
    while (current != NIL) {
        if (x == current->data) return nullptr;
        parentNode = current;
        current = x < current->data ? current->left : current->right;
    }
    RBNode* inserted = new RBNode(x, true);
    inserted->left = inserted->right = NIL;
    inserted->parent = parentNode;
    if (parentNode == NIL) root = inserted;
    else if (x < parentNode->data) parentNode->left = inserted;
    else parentNode->right = inserted;
    insertFixup(inserted);
    return inserted;
}
void RBTree::insertFixup(RBNode* T) {
    while (T->parent->color == true) {
        if (T->parent == T->parent->parent->left) {
            RBNode* uncle = T->parent->parent->right;
            if (uncle->color == true) {
                T->parent->color = false; uncle->color = false;
                T->parent->parent->color = true; T = T->parent->parent;
            } else {
                if (T == T->parent->right) { T = T->parent; leftRotate(T); }
                T->parent->color = false; T->parent->parent->color = true;
                rightRotate(T->parent->parent);
            }
        } else {
            RBNode* uncle = T->parent->parent->left; // mirror cases
            if (uncle->color == true) {
                T->parent->color = false; uncle->color = false;
                T->parent->parent->color = true; T = T->parent->parent;
            } else {
                if (T == T->parent->left) { T = T->parent; rightRotate(T); }
                T->parent->color = false; T->parent->parent->color = true;
                leftRotate(T->parent->parent);
            }
        }
    }
    root->color = false;
    root->parent = NIL;
}
void RBTree::transplant(RBNode* u, RBNode* v) {
    if (u->parent == NIL) root = v;
    else if (u == u->parent->left) u->parent->left = v;
    else u->parent->right = v;
    // NIL's parent is set too: deleteFixup needs the removed leaf's parent.
    v->parent = u->parent;
}
RBNode* RBTree::minimum(RBNode* T) const {
    while (T->left != NIL) T = T->left;
    return T;
}
bool RBTree::deleteNode(int x) {
    RBNode* z = findNode(x);
    if (!z) return false;
    RBNode* y = z;
    bool originalColor = y->color;
    RBNode* xNode;
    if (z->left == NIL) {
        xNode = z->right;
        transplant(z, z->right);
    } else if (z->right == NIL) {
        xNode = z->left;
        transplant(z, z->left);
    } else {
        y = minimum(z->right);
        originalColor = y->color;
        xNode = y->right;
        if (y->parent == z) xNode->parent = y;
        else {
            transplant(y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }
        transplant(z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }
    delete z;
    if (originalColor == false) deleteFixup(xNode);
    return true;
}
void RBTree::deleteFixup(RBNode* T) {
    while (T != root && T->color == false) {
        if (T == T->parent->left) {
            RBNode* sibling = T->parent->right;
            if (sibling->color == true) {
                sibling->color = false; T->parent->color = true;
                leftRotate(T->parent); sibling = T->parent->right;
            }
            if (sibling->left->color == false && sibling->right->color == false) {
                sibling->color = true; T = T->parent;
            } else {
                if (sibling->right->color == false) {
                    sibling->left->color = false; sibling->color = true;
                    rightRotate(sibling); sibling = T->parent->right;
                }
                sibling->color = T->parent->color;
                T->parent->color = false; sibling->right->color = false;
                leftRotate(T->parent); T = root;
            }
        } else {
            RBNode* sibling = T->parent->left; // mirror cases
            if (sibling->color == true) {
                sibling->color = false; T->parent->color = true;
                rightRotate(T->parent); sibling = T->parent->left;
            }
            if (sibling->right->color == false && sibling->left->color == false) {
                sibling->color = true; T = T->parent;
            } else {
                if (sibling->left->color == false) {
                    sibling->right->color = false; sibling->color = true;
                    leftRotate(sibling); sibling = T->parent->left;
                }
                sibling->color = T->parent->color;
                T->parent->color = false; sibling->left->color = false;
                rightRotate(T->parent); T = root;
            }
        }
    }
    T->color = false;
    NIL->color = false;
}
void RBTree::inOrderTraversal(RBNode* T) const {
    if (T == NIL) return;
    inOrderTraversal(T->left); std::cout << T->data << ' '; inOrderTraversal(T->right);
}
void RBTree::inOrderTraversal() const {
    if (root == NIL) std::cout << "(empty)";
    else inOrderTraversal(root);
    std::cout << '\n';
}
void RBTree::visualizeTree(RBNode* T, int depth) const {
    if (T == NIL) return;
    visualizeTree(T->right, depth + 1);
    for (int i = 0; i < depth; ++i) std::cout << "    ";
    std::cout << T->data << (T->color ? " [R]\n" : " [B]\n");
    visualizeTree(T->left, depth + 1);
}
void RBTree::visualizeTree() const {
    if (root == NIL) std::cout << "(empty tree)\n";
    else visualizeTree(root, 0);
}
int RBTree::blackHeight(RBNode* T, bool& valid) const {
    if (T == NIL) return 1; // the NIL leaf is black
    int leftHeight = blackHeight(T->left, valid);
    int rightHeight = blackHeight(T->right, valid);
    if (leftHeight != rightHeight) valid = false;
    if (T->color && (T->left->color || T->right->color)) valid = false;
    return leftHeight + (T->color ? 0 : 1);
}
bool RBTree::validateBST(RBNode* T, long long low, long long high,
                         RBNode* expectedParent) const {
    if (T == NIL) return true;
    if (T->parent != expectedParent || T->data <= low || T->data >= high)
        return false;
    return validateBST(T->left, low, T->data, T) &&
           validateBST(T->right, T->data, high, T);
}
bool RBTree::validateProperties() const {
    if (NIL->color != false || NIL->left != NIL || NIL->right != NIL) return false;
    if (root == NIL) return true;
    if (root->color != false || root->parent != NIL) return false;
    bool valid = true;
    blackHeight(root, valid);
    return valid && validateBST(root,
        static_cast<long long>(std::numeric_limits<int>::min()) - 1,
        static_cast<long long>(std::numeric_limits<int>::max()) + 1, NIL);
}
