# Lab 11 – AVL Tree and Red-Black Tree

C++11 console application implementing two self-balancing binary search trees.

## Files
- `AVLTree.h/.cpp`: AVL nodes, stored balance factors, rotations, insertion and deletion rebalancing.
- `RBTree.h/.cpp`: Red-Black nodes, shared black NIL sentinel, insertion/deletion fix-up, rotations and validation.
- `main.cpp`: interactive menus and the required lab demonstrations.

## Compile
From this directory:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp AVLTree.cpp RBTree.cpp -o lab11
```

Windows PowerShell (MinGW):

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp AVLTree.cpp RBTree.cpp -o lab11.exe
.\lab11.exe
```

## Behaviour
- Both trees reject duplicate keys.
- `findNode(x)` returns the matching node or `nullptr`.
- `deleteNode(x)` removes one matching key and returns false if absent.
- AVL balance factor = height(left) - height(right); empty height = 0 and leaf height = 1.
- AVL visualization displays each key with its stored balance factor.
- Red-Black colors: true = RED, false = BLACK. A shared black NIL sentinel represents every missing child.
- Red-Black visualization displays each key and its color.

## Required demonstrations
Menu option 3 runs:
1. AVL LL, RR, LR and RL insertion cases in separate trees (each should finish with root 20).
2. The sequence 40, 20, 60, 10, 30, 50, 70 for both trees.
3. Searches for 30 and 99.
4. Deletions of 10, 20 and 40, showing the tree, inorder traversal and invariant checks after each deletion.

Manual menus are also provided for insertion, search, deletion, inorder traversal, visualization and invariant validation.
