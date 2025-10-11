# AVL Tree Project

## Description
This C++ project implements a self-balancing AVL Tree data structure. It supports insertion, deletion, searching by both name and ID, and several traversal operations. The program processes user commands from standard input, dynamically updates the tree, and maintains balance through automatic rotations to ensure efficient performance.

## Features
- Balanced binary search tree using AVL rotations
- Insert and remove nodes by unique 8-digit ID
- Search by either name or ID
- Traversal outputs: inorder, preorder, postorder
- Level count (tree height) display
- Remove node by inorder index position
- Input validation for names and IDs

## Usage
1. Compile the program:
   ```bash
   g++ -std=c++17 main.cpp -o avltree
   ```
2. Run the executable:
   ```bash
   ./avltree
   ```
3. Enter the number of commands, followed by each command line by line.  
   Supported commands include:
   - `insert "Name" ID`
   - `remove ID`
   - `search "Name"`
   - `search ID`
   - `printInorder`
   - `printPreorder`
   - `printPostorder`
   - `printLevelCount`
   - `removeInorder N`

## Example Input
```
9
insert "John Doe" 12345678
insert "Alice Smith" 23456789
insert "Bob Brown" 34567890
printInorder
search "Alice Smith"
remove 12345678
printPreorder
printLevelCount
removeInorder 1
```

## Example Output
```
John Doe, Alice Smith, Bob Brown
23456789
successful
Alice Smith, Bob Brown
2
successful
```

## Core Files
- **avlt.h**: Defines the AVL Tree class, node structure, and all helper functions for balancing and traversals.
- **main.cpp**: Handles command parsing and user interaction with the tree.

## Concepts Illustrated
- AVL Tree balancing logic and height updates
- Recursive insertion and deletion
- Inorder, preorder, and postorder traversal techniques
- Input parsing using string streams
- Validation of numeric and alphabetic data
