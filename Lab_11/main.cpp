#include "AVLTree.h"
#include "RBTree.h"
#include <iostream>
#include <limits>
#include <string>

namespace {
int readInteger(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) return value;
        std::cout << "Enter a valid integer.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
void runAVLMenu() {
    AVLTree tree; bool running = true;
    while (running) {
        std::cout << "\n--- AVL TREE ---\n1. Insert\n2. Search\n3. Delete\n"
                  << "4. In-order traversal\n5. Visualize (key and BF)\n6. Check AVL balance\n0. Back\n";
        switch (readInteger("Choice: ")) {
        case 1: { int x=readInteger("Value: "); std::cout << (tree.insertNode(x)?"Inserted.\n":"Duplicate rejected.\n"); tree.visualizeTree(); break; }
        case 2: { int x=readInteger("Search value: "); std::cout << (tree.findNode(x)?"Found.\n":"Not found.\n"); break; }
        case 3: { int x=readInteger("Delete value: "); std::cout << (tree.deleteNode(x)?"Deleted.\n":"Not found; nothing deleted.\n"); tree.visualizeTree(); break; }
        case 4: tree.inOrderTraversal(); break;
        case 5: tree.visualizeTree(); break;
        case 6: std::cout << (tree.isBalanced()?"AVL balance factors are valid.\n":"AVL balance violation detected.\n"); break;
        case 0: running=false; break;
        default: std::cout << "Invalid choice.\n";
        }
    }
}
void runRBMenu() {
    RBTree tree; bool running = true;
    while (running) {
        std::cout << "\n--- RED-BLACK TREE ---\n1. Insert\n2. Search\n3. Delete\n"
                  << "4. In-order traversal\n5. Visualize (key and color)\n6. Validate Red-Black properties\n0. Back\n";
        switch (readInteger("Choice: ")) {
        case 1: { int x=readInteger("Value: "); std::cout << (tree.insertNode(x)?"Inserted.\n":"Duplicate rejected.\n"); tree.visualizeTree(); break; }
        case 2: { int x=readInteger("Search value: "); std::cout << (tree.findNode(x)?"Found.\n":"Not found.\n"); break; }
        case 3: { int x=readInteger("Delete value: "); std::cout << (tree.deleteNode(x)?"Deleted.\n":"Not found; nothing deleted.\n"); tree.visualizeTree(); break; }
        case 4: tree.inOrderTraversal(); break;
        case 5: tree.visualizeTree(); break;
        case 6: std::cout << (tree.validateProperties()?"All Red-Black properties hold.\n":"Red-Black property violation detected.\n"); break;
        case 0: running=false; break;
        default: std::cout << "Invalid choice.\n";
        }
    }
}
void testAVLInsertionCases() {
    const int cases[4][3]={{30,20,10},{10,20,30},{30,10,20},{10,30,20}};
    const char* names[4]={"LL","RR","LR","RL"};
    std::cout << "\n========== AVL ROTATION TESTS ==========\n";
    for(int i=0;i<4;++i) {
        AVLTree tree; std::cout << "\n" << names[i] << " insertion: ";
        for(int j=0;j<3;++j) { tree.insertNode(cases[i][j]); std::cout << cases[i][j] << (j==2?'\n':' '); }
        tree.visualizeTree(); std::cout << "In-order: "; tree.inOrderTraversal();
        std::cout << "Root = " << tree.getRootValue() << " (expected 20); AVL valid: "
                  << (tree.getRootValue()==20 && tree.isBalanced()?"PASS":"FAIL") << "\n";
    }
}
void runRequiredScenarioAVL() {
    AVLTree tree; const int values[]={40,20,60,10,30,50,70};
    std::cout << "\n========== REQUIRED AVL SCENARIO ==========\n";
    for(int i=0;i<7;++i) {
        std::cout << "\nInsert " << values[i] << "\n";
        tree.insertNode(values[i]); tree.visualizeTree();
        std::cout << "In-order: "; tree.inOrderTraversal();
        std::cout << "AVL valid: " << (tree.isBalanced()?"yes":"NO") << "\n";
    }
    std::cout << "\nSearch 30: " << (tree.findNode(30)?"found":"not found") << "\n";
    tree.visualizeTree(); std::cout << "In-order: "; tree.inOrderTraversal();
    std::cout << "AVL valid: " << (tree.isBalanced()?"yes":"NO") << "\n";
    std::cout << "Search 99: " << (tree.findNode(99)?"found":"not found") << "\n";
    tree.visualizeTree(); std::cout << "In-order: "; tree.inOrderTraversal();
    std::cout << "AVL valid: " << (tree.isBalanced()?"yes":"NO") << "\n";
    const int removals[]={10,20,40};
    for(int i=0;i<3;++i) {
        std::cout << "\nDelete " << removals[i] << ": " << (tree.deleteNode(removals[i])?"deleted\n":"not found\n");
        tree.visualizeTree(); std::cout << "In-order: "; tree.inOrderTraversal();
        std::cout << "AVL valid: " << (tree.isBalanced()?"yes":"NO") << "\n";
    }
}
void runRequiredScenarioRB() {
    RBTree tree; const int values[]={40,20,60,10,30,50,70};
    std::cout << "\n========== REQUIRED RED-BLACK SCENARIO ==========\n";
    for(int i=0;i<7;++i) {
        std::cout << "\nInsert " << values[i] << "\n";
        tree.insertNode(values[i]); tree.visualizeTree();
        std::cout << "In-order: "; tree.inOrderTraversal();
        std::cout << "Red-Black valid: " << (tree.validateProperties()?"yes":"NO") << "\n";
    }
    std::cout << "\nSearch 30: " << (tree.findNode(30)?"found":"not found") << "\n";
    tree.visualizeTree(); std::cout << "In-order: "; tree.inOrderTraversal();
    std::cout << "Red-Black valid: " << (tree.validateProperties()?"yes":"NO") << "\n";
    std::cout << "Search 99: " << (tree.findNode(99)?"found":"not found") << "\n";
    tree.visualizeTree(); std::cout << "In-order: "; tree.inOrderTraversal();
    std::cout << "Red-Black valid: " << (tree.validateProperties()?"yes":"NO") << "\n";
    const int removals[]={10,20,40};
    for(int i=0;i<3;++i) {
        std::cout << "\nDelete " << removals[i] << ": " << (tree.deleteNode(removals[i])?"deleted\n":"not found\n");
        tree.visualizeTree(); std::cout << "In-order: "; tree.inOrderTraversal();
        std::cout << "Red-Black valid: " << (tree.validateProperties()?"yes":"NO") << "\n";
    }
}
}
int main() {
    bool running=true;
    while(running) {
        std::cout << "\n========== LAB 11: BALANCED TREES ==========\n"
                  << "1. AVL Tree operations\n2. Red-Black Tree operations\n"
                  << "3. Run all required lab demonstrations\n0. Exit\n";
        switch(readInteger("Choose: ")) {
        case 1: runAVLMenu(); break;
        case 2: runRBMenu(); break;
        case 3: testAVLInsertionCases(); runRequiredScenarioAVL(); runRequiredScenarioRB(); break;
        case 0: running=false; break;
        default: std::cout << "Invalid choice.\n";
        }
    }
    return 0;
}
