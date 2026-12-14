#ifndef AVL_TREE_H
#define AVL_TREE_H
class AVLNode {
public:
    int data;
    int balanceFactor; // height(left) - height(right)
    AVLNode *parent, *left, *right;
    explicit AVLNode(int value, AVLNode* parentNode = nullptr);
};
class AVLTree {
public:
    AVLTree();
    ~AVLTree();
    AVLNode* insertNode(int x);
    AVLNode* findNode(int x) const;
    bool deleteNode(int x);
    void inOrderTraversal() const;
    void visualizeTree() const;
    int getRootValue() const; // returns 0 when empty
    int getHeight() const;
    bool isBalanced() const;
private:
    AVLNode* root;
    int height(AVLNode* T) const; // empty = 0, leaf = 1
    int balanceFactor(AVLNode* T) const;
    void updateBalance(AVLNode* T);
    bool validateAVL(AVLNode* T, AVLNode* expectedParent, long long low, long long high) const;
    AVLNode* leftRotate(AVLNode* T);
    AVLNode* rightRotate(AVLNode* T);
    void rebalanceFrom(AVLNode* T);
    void transplant(AVLNode* u, AVLNode* v);
    AVLNode* minimum(AVLNode* T) const;
    void destroyTree(AVLNode* T);
    void inOrderTraversal(AVLNode* T) const;
    void visualizeTree(AVLNode* T, int depth) const;
};
#endif
