//
// Created by Junio Moreira on 26/11/26.
//

#include <iostream>
#include <cmath>
#include <string>
#include "../include/RedBlackTree.h"

using namespace std;

void initialTests() {
    cout << "\n--- [RedBlackTree] Initial Tests (insert, size, isEmpty, height, and DRAW) ---\n";
    RedBlackTree<int> tree;

    cout << boolalpha;
    cout << "Is tree initially empty? (true): " << tree.isEmpty() << "\n";
    cout << "Expected initial size (0): " << tree.size() << "\n";
    cout << "Expected initial height (-1): " << tree.height() << "\n";

    // The fourth insertion (15) triggers a recoloring (RED uncle)
    int values[] = {10, 20, 30, 15};
    for (int item : values) {
        cout << "\nInserting " << item << ":\n";
        tree.insert(item);
        tree.print(PrintStrategy::DRAW);
    }

    cout << "Expected size (4): " << tree.size() << "\n";
    cout << "Expected height (2): " << tree.height() << "\n";
    cout << "Is tree empty now? (false): " << tree.isEmpty() << "\n";
    cout << "Is it a valid Red-Black tree? (true): " << tree.isValid() << "\n";
}

void testTraversalsAndSearch() {
    cout << "\n--- [RedBlackTree] Test Traversals and Search ---\n";
    RedBlackTree<int> tree;
    int values[] = {30, 20, 40, 10, 25, 35, 50};
    for (int item : values) {
        tree.insert(item);
    }

    cout << boolalpha;
    cout << "Search existing element 25 (expected true): " << tree.search(25) << "\n";
    cout << "Search non-existing element 99 (expected false): " << tree.search(99) << "\n";

    cout << "In-order traversal (expected 10(R) 20(B) 25(R) 30(B) 35(R) 40(B) 50(R)): ";
    tree.print(PrintStrategy::IN_ORDER);

    cout << "Pre-order traversal (expected 30(B) 20(B) 10(R) 25(R) 40(B) 35(R) 50(R)): ";
    tree.print(PrintStrategy::PRE_ORDER);

    cout << "Post-order traversal (expected 10(R) 25(R) 20(B) 35(R) 50(R) 40(B) 30(B)): ";
    tree.print(PrintStrategy::POST_ORDER);

    cout << "Level-order traversal (expected 30(B) / 20(B) 40(B) / 10(R) 25(R) 35(R) 50(R)):\n";
    tree.print(PrintStrategy::LEVEL_ORDER);
}

void testRootIsBlack() {
    cout << "\n--- [RedBlackTree] Test Root Is Always BLACK ---\n";
    RedBlackTree<int> tree;
    tree.insert(10);

    cout << "Single node (expected 10(B)): ";
    tree.print(PrintStrategy::PRE_ORDER);
}

void testInsertRecolor() {
    cout << "\n--- [RedBlackTree] Test Insert: Recoloring (RED uncle) ---\n";
    RedBlackTree<int> tree;
    for (int item : {20, 10, 30, 5}) {
        tree.insert(item);
    }

    // Parent (10) and uncle (30) are RED: both turn BLACK and the root stays BLACK
    cout << "Pre-order (expected 20(B) 10(B) 5(R) 30(B)): ";
    tree.print(PrintStrategy::PRE_ORDER);
}

void testInsertRotations() {
    cout << "\n--- [RedBlackTree] Test Insert: Each Rotation Separately (LL, RR, LR, RL) ---\n";
    // In all four cases (BLACK uncle), the final root must be 20(B) with 10(R) and 30(R)

    RedBlackTree<int> leftLeft;
    for (int item : {30, 20, 10}) leftLeft.insert(item);
    cout << "Left-Left   (expected 20(B) 10(R) 30(R)): ";
    leftLeft.print(PrintStrategy::PRE_ORDER);

    RedBlackTree<int> rightRight;
    for (int item : {10, 20, 30}) rightRight.insert(item);
    cout << "Right-Right (expected 20(B) 10(R) 30(R)): ";
    rightRight.print(PrintStrategy::PRE_ORDER);

    RedBlackTree<int> leftRight;
    for (int item : {30, 10, 20}) leftRight.insert(item);
    cout << "Left-Right  (expected 20(B) 10(R) 30(R)): ";
    leftRight.print(PrintStrategy::PRE_ORDER);

    RedBlackTree<int> rightLeft;
    for (int item : {10, 30, 20}) rightLeft.insert(item);
    cout << "Right-Left  (expected 20(B) 10(R) 30(R)): ";
    rightLeft.print(PrintStrategy::PRE_ORDER);
}

void testSequentialInsertions() {
    cout << "\n--- [RedBlackTree] Test Balancing (sequential insertions) ---\n";
    RedBlackTree<int> small;
    for (int item = 1; item <= 7; item++) {
        small.insert(item);
    }

    cout << "1 to 7, pre-order (expected 2(B) 1(B) 4(R) 3(B) 6(B) 5(R) 7(R)): ";
    small.print(PrintStrategy::PRE_ORDER);
    cout << "Expected height (3): " << small.height() << "\n";
    small.print(PrintStrategy::DRAW);

    // A plain BST would degenerate into a list of height 99
    RedBlackTree<int> large;
    for (int item = 1; item <= 100; item++) {
        large.insert(item);
    }

    // Red-Black height bound: height <= 2 * log2(size + 1)
    double maxHeight = 2 * log2(large.size() + 1);

    cout << boolalpha;
    cout << "1 to 100: expected size (100): " << large.size() << "\n";
    cout << "Height: " << large.height() << " (maximum allowed: " << maxHeight << ")\n";
    cout << "Height respects the Red-Black bound? (true): " << (large.height() <= maxHeight) << "\n";
    cout << "Is it a valid Red-Black tree? (true): " << large.isValid() << "\n";
}

void testRemoveRedLeaf() {
    cout << "\n--- [RedBlackTree] Test Remove: RED leaf ---\n";
    RedBlackTree<int> tree;
    for (int item : {20, 10, 30, 5}) {
        tree.insert(item);
    }

    cout << "Before (expected 20(B) 10(B) 5(R) 30(B)): ";
    tree.print(PrintStrategy::PRE_ORDER);

    // Removing a RED node never breaks any property
    tree.remove(5);
    cout << "After removing 5 (expected 20(B) 10(B) 30(B)): ";
    tree.print(PrintStrategy::PRE_ORDER);
}

void testRemoveRecolor() {
    cout << "\n--- [RedBlackTree] Test Remove: BLACK leaf with BLACK sibling and BLACK nephews ---\n";
    RedBlackTree<int> tree;
    for (int item : {20, 10, 30, 5}) {
        tree.insert(item);
    }
    tree.remove(5);

    // Only recoloring is needed: the sibling (30) turns RED
    tree.remove(10);
    cout << "After removing 5 and 10 (expected 20(B) 30(R)): ";
    tree.print(PrintStrategy::PRE_ORDER);
}

void testRemoveWithRotation() {
    cout << "\n--- [RedBlackTree] Test Remove: BLACK leaf with RED far nephew (rotation) ---\n";
    RedBlackTree<int> tree;
    for (int item : {20, 10, 30, 40}) {
        tree.insert(item);
    }

    cout << "Before (expected 20(B) 10(B) 30(B) 40(R)): ";
    tree.print(PrintStrategy::PRE_ORDER);

    tree.remove(10);
    cout << "After removing 10 (expected 30(B) 20(B) 40(B)): ";
    tree.print(PrintStrategy::PRE_ORDER);
}

void testRemoveRootWithTwoChildren() {
    cout << "\n--- [RedBlackTree] Test Remove: root with two children ---\n";
    RedBlackTree<int> tree;
    for (int item = 1; item <= 7; item++) {
        tree.insert(item);
    }

    cout << "Tree before removal:\n";
    tree.print(PrintStrategy::DRAW);

    tree.remove(2);
    cout << boolalpha;
    cout << "Search 2 after removal (expected false): " << tree.search(2) << "\n";
    cout << "Pre-order (expected 3(B) 1(B) 6(R) 4(B) 5(R) 7(B)): ";
    tree.print(PrintStrategy::PRE_ORDER);
    cout << "Expected size (6): " << tree.size() << "\n";
    cout << "Is it a valid Red-Black tree? (true): " << tree.isValid() << "\n";
}

void testRemoveNonExistentAndAll() {
    cout << "\n--- [RedBlackTree] Test Remove Non-Existent Item and Remove All ---\n";
    RedBlackTree<int> tree;
    for (int item : {2, 1, 3}) {
        tree.insert(item);
    }

    tree.remove(99);
    cout << "Expected size after removing a non-existent item (3): " << tree.size() << "\n";

    tree.remove(1);
    tree.remove(2);
    tree.remove(3);

    cout << boolalpha;
    cout << "Is tree empty after removing everything? (true): " << tree.isEmpty() << "\n";
    cout << "Expected size (0): " << tree.size() << "\n";
}

void testShowCases() {
    cout << "\n--- [RedBlackTree] Test Showing the Fix-up Cases (setShowCases) ---\n";

    cout << "Inserting 20, 10, 30, 5 (expected Insert Case 1):\n";
    RedBlackTree<int> recolor;
    recolor.setShowCases(true);
    for (int item : {20, 10, 30, 5}) recolor.insert(item);

    cout << "Inserting 30, 10, 20 (expected Insert Case 2, then Insert Case 3):\n";
    RedBlackTree<int> leftRight;
    leftRight.setShowCases(true);
    for (int item : {30, 10, 20}) leftRight.insert(item);

    cout << "Inserting 30, 20, 10 (expected Insert Case 3):\n";
    RedBlackTree<int> leftLeft;
    leftLeft.setShowCases(true);
    for (int item : {30, 20, 10}) leftLeft.insert(item);

    cout << "Removing 1 from the tree 1..7 (expected Remove Case 1, then Remove Case 2):\n";
    RedBlackTree<int> redSibling;
    for (int item = 1; item <= 7; item++) redSibling.insert(item);
    redSibling.setShowCases(true);
    redSibling.remove(1);

    cout << "Removing 5 and then 10 from the tree 20, 10, 30, 5 (expected Remove Case 2):\n";
    RedBlackTree<int> blackNephews;
    for (int item : {20, 10, 30, 5}) blackNephews.insert(item);
    blackNephews.remove(5);
    blackNephews.setShowCases(true);
    blackNephews.remove(10);

    cout << "Removing 10 from the tree 20, 10, 30, 25 (expected Remove Case 3, then Remove Case 4):\n";
    RedBlackTree<int> nearNephew;
    for (int item : {20, 10, 30, 25}) nearNephew.insert(item);
    nearNephew.setShowCases(true);
    nearNephew.remove(10);

    cout << "Removing 10 from the tree 20, 10, 30, 40 (expected Remove Case 4):\n";
    RedBlackTree<int> farNephew;
    for (int item : {20, 10, 30, 40}) farNephew.insert(item);
    farNephew.setShowCases(true);
    farNephew.remove(10);

    cout << boolalpha;
    cout << "Are all the resulting trees valid? (true): "
         << (recolor.isValid() && leftRight.isValid() && leftLeft.isValid() && redSibling.isValid()
             && blackNephews.isValid() && nearNephew.isValid() && farNephew.isValid()) << "\n";
}

void testStress() {
    cout << "\n--- [RedBlackTree] Stress Test (validity after every operation) ---\n";
    RedBlackTree<int> tree;
    bool alwaysValid = true;

    // 13 and 101 are coprime, so this visits every value from 1 to 100 exactly once
    for (int i = 1; i <= 100; i++) {
        tree.insert((i * 13) % 101);
        if (!tree.isValid()) alwaysValid = false;
    }

    cout << boolalpha;
    cout << "Expected size after 100 insertions (100): " << tree.size() << "\n";
    cout << "Valid after every insertion? (true): " << alwaysValid << "\n";

    // 7 and 101 are coprime: removes every value in a scattered order
    for (int i = 1; i <= 100; i++) {
        tree.remove((i * 7) % 101);
        if (!tree.isValid()) alwaysValid = false;
    }

    cout << "Valid after every removal? (true): " << alwaysValid << "\n";
    cout << "Is tree empty at the end? (true): " << tree.isEmpty() << "\n";
}

void testDuplicates() {
    cout << "\n--- [RedBlackTree] Test Duplicates ---\n";
    RedBlackTree<int> tree;
    tree.insert(10);
    tree.insert(10);
    tree.insert(10);

    cout << "Expected size after inserting 10 three times (1): " << tree.size() << "\n";
}

void testInsertRandom() {
    cout << "\n--- [RedBlackTree] Test Insert Random ---\n";
    RedBlackTree<int> tree;
    for (int i = 0; i < 200; i++) {
        tree.insertRandom(1, 1000);
    }

    double maxHeight = 2 * log2(tree.size() + 1);

    cout << boolalpha;
    cout << "Size (between 1 and 200): " << tree.size() << "\n";
    cout << "Height: " << tree.height() << "\n";
    cout << "Height respects the Red-Black bound? (true): " << (tree.height() <= maxHeight) << "\n";
    cout << "Is it a valid Red-Black tree? (true): " << tree.isValid() << "\n";
}

void testClear() {
    cout << "\n--- [RedBlackTree] Test Clear Operation (clear) ---\n";
    RedBlackTree<int> tree;
    tree.insert(100);
    tree.insert(200);
    tree.insert(300);

    cout << boolalpha;
    cout << "Size before clear (expected 3): " << tree.size() << "\n";
    tree.clear();
    cout << "Is tree empty after clear? (expected true): " << tree.isEmpty() << "\n";
    cout << "Expected size after clear (0): " << tree.size() << "\n";
    cout << "Printing an empty tree (expected 'Empty tree'):\n";
    tree.print(PrintStrategy::DRAW);
}

void testStringTree() {
    cout << "\n--- [RedBlackTree] Test with std::string ---\n";
    RedBlackTree<string> tree;
    for (const char* item : {"cherry", "apple", "banana"}) {
        tree.insert(item);
    }

    cout << "In-order (expected apple(R) banana(B) cherry(R)): ";
    tree.print(PrintStrategy::IN_ORDER);
    cout << "Pre-order (expected banana(B) apple(R) cherry(R)): ";
    tree.print(PrintStrategy::PRE_ORDER);

    try {
        tree.insertRandom(1, 10);
    } catch (const std::logic_error& e) {
        cout << "Caught expected exception on insertRandom(): " << e.what() << "\n";
    }
}

int main() {
    initialTests();
    testTraversalsAndSearch();
    testRootIsBlack();
    testInsertRecolor();
    testInsertRotations();
    testSequentialInsertions();
    testRemoveRedLeaf();
    testRemoveRecolor();
    testRemoveWithRotation();
    testRemoveRootWithTwoChildren();
    testShowCases();
    testRemoveNonExistentAndAll();
    testStress();
    testDuplicates();
    testInsertRandom();
    testClear();
    testStringTree();

    return 0;
}