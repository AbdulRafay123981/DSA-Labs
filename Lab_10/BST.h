#ifndef BST_H
#define BST_H

#include <iosfwd>
#include <string>
#include <vector>

class Node {
public:
    int data;
    Node* parent;
    Node* left;
    Node* right;

    explicit Node(int value, Node* parentNode = nullptr);
};

class BST {
public:
    BST();
    BST(int arr[], int size);
    ~BST();

    bool isEmpty() const;
    Node* getTree() const;

    Node* insertNode(int x);
    Node* findNode(int x) const;
    bool deleteNode(int x);

    void inOrderTraversal(Node* T) const;
    void preOrderTraversal(Node* T) const;
    void postOrderTraversal(Node* T) const;

    int NumberOfNodes(Node* T) const;
    int Height(Node* T) const;
    bool isBST(Node* T) const;
    void LeafNodes(Node* T) const;
    bool isSparseTree(Node* T) const;
    void visualizeTree(Node* T) const;

    // Save/load preserve the exact tree shape, not just its values.
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);

private:
    Node* root;

    void destroyTree(Node* T);
    void transplant(Node* oldNode, Node* newNode);
    Node* minimum(Node* T) const;

    Node* buildBalanced(const std::vector<int>& values,
                        int first, int last, Node* parent);

    void savePreOrder(Node* T, std::ostream& output) const;
    Node* loadPreOrder(std::istream& input, Node* parent, bool& valid);
    bool isBSTRange(Node* T, long long lower, long long upper) const;
    void visualizeTree(Node* T, int depth) const;
};

#endif
