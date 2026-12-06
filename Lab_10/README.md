# Lab 10 – Binary Search Tree

A console-based C++ application implementing a Binary Search Tree (BST), its common operations, and save/load support.

## Files

- `BST.h` – Node and BST class declarations.
- `BST.cpp` – BST operation implementations.
- `main.cpp` – Interactive console menu.

## Requirements

- C++11 or later
- A C++ compiler such as g++, Clang, or MSVC

## Compile

From inside the `Lab_10` directory:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp BST.cpp -o bst
```

On Windows with MinGW:

```powershell
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp BST.cpp -o bst.exe
.\bst.exe
```

On Linux/macOS:

```bash
./bst
```

## Implemented operations

- Insert and search
- Delete every occurrence of a value (using a transplant helper)
- In-order, pre-order, and post-order traversals
- Count nodes and calculate height
- Validate BST ordering
- Print leaf nodes
- Check whether fewer than half of the possible positions are occupied
- Sideways console visualization
- Save and load the exact tree structure

## Behaviour and conventions

- Duplicate values are allowed; insertion places equal values in the right subtree.
- `findNode(x)` returns the matching node when found. If not found, it returns the last node visited before reaching a null child (or `nullptr` when the tree is empty).
- Height is measured in edges: an empty tree has height -1 and a leaf has height 0.
- The array constructor sorts the values and builds a near-balanced tree. It chooses a pivot from the central portion of each sorted range; duplicate values are kept on the right to preserve the BST rule.
- Save files use a preorder representation with null markers, so loading restores the same shape rather than rebuilding a different tree.

## Save file

The menu's save/load options use a text file such as `tree.txt`. Keep that file in the working directory when you want to load it again.
