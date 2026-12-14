#ifndef RB_TREE_H
#define RB_TREE_H
class RBNode {
public:
    int data;
    bool color; // true = RED, false = BLACK
    RBNode *parent, *left, *right;
    explicit RBNode(int value = 0, bool nodeColor = true);
};
class RBTree {
public:
    RBTree();
    ~RBTree();
    RBNode* insertNode(int x);
    RBNode* findNode(int x) const;
    bool deleteNode(int x);
    void inOrderTraversal() const;
    void visualizeTree() const;
    bool validateProperties() const;
private:
    RBNode *root, *NIL;
    void leftRotate(RBNode* T);
    void rightRotate(RBNode* T);
    void insertFixup(RBNode* T);
    void deleteFixup(RBNode* T);
    void transplant(RBNode* u, RBNode* v);
    RBNode* minimum(RBNode* T) const;
    void destroyTree(RBNode* T);
    void inOrderTraversal(RBNode* T) const;
    void visualizeTree(RBNode* T, int depth) const;
    int blackHeight(RBNode* T, bool& valid) const;
    bool validateBST(RBNode* T, long long low, long long high, RBNode* expectedParent) const;
};
#endif
