//
// Created by Junio Moreira on 26/11/26.
//
#ifndef ED2_RED_BLACK_TREE_CPP_REDBLACKTREE_H
#define ED2_RED_BLACK_TREE_CPP_REDBLACKTREE_H

#include "Tree.h"
#include "LinkedQueue.h"
#include <iostream>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <algorithm>

/*
 * Red-Black tree properties:
 *   1. Every node is either RED or BLACK.
 *   2. The root is BLACK.
 *   3. A RED node never has a RED child (no two reds in a row).
 *   4. Every path from a node down to its null leaves has the same number of BLACK nodes.
 *   (Null leaves are considered BLACK.)
 * Together they guarantee: height <= 2 * log2(n + 1).
 */
template <typename T>
class RedBlackTree : public Tree<T> {
private:
    enum class Color { RED, BLACK };

    // Internal node. Unlike the AVL node, it stores a color and a parent pointer
    struct Node {
        T item;
        Node* left;
        Node* right;
        Node* parent;
        Color color;

        // A new node always starts RED (this never breaks property 4)
        explicit Node(const T& item)
            : item(item), left(nullptr), right(nullptr), parent(nullptr), color(Color::RED) {}
    };

    Node* root;
    int count;
    bool showCases;  // when true, every fix-up case is printed (didactic purposes)

    // Naming convention used in the rotations (same as the AVL tree):
    //   x = the parent node (the one that is rotated)
    //   y = the left child of x
    //   z = the right child of x
    //   A, B, C = the subtrees, in left-to-right (in-order) order
    //
    // Naming convention used in the fix-up routines:
    //   node, parent, grandparent, uncle    (insertion)
    //   x, parent, sibling, near/far nephew (removal)

    // ---------- Color helpers ----------

    // Null leaves are BLACK by definition
    bool isRed(Node* node) const {
        return node != nullptr && node->color == Color::RED;
    }

    bool isBlack(Node* node) const {
        return !isRed(node);
    }

    // ---------- Rotations ----------

    // Puts newNode in the place of oldNode under oldNode's parent (updates root if needed)
    void transplant(Node* oldNode, Node* newNode) {
        if (oldNode->parent == nullptr) {
            root = newNode;
        } else if (oldNode == oldNode->parent->left) {
            oldNode->parent->left = newNode;
        } else {
            oldNode->parent->right = newNode;
        }

        if (newNode != nullptr) {
            newNode->parent = oldNode->parent;
        }
    }

    /*
     * Right rotation on x
     *
     *         x                y
     *        / \              / \
     *       y   C    --->    A   x
     *      / \                  / \
     *     A   B                B   C
     */
    void rotateRight(Node* x) {
        Node* y = x->left;
        Node* subtreeB = y->right;  // B changes parent from y to x

        x->left = subtreeB;
        if (subtreeB != nullptr) {
            subtreeB->parent = x;
        }

        transplant(x, y);  // y takes the place of x
        y->right = x;
        x->parent = y;
    }

    /*
     * Left rotation on x
     *
     *       x                    z
     *      / \                  / \
     *     A   z      --->      x   C
     *        / \              / \
     *       B   C            A   B
     */
    void rotateLeft(Node* x) {
        Node* z = x->right;
        Node* subtreeB = z->left;  // B changes parent from z to x

        x->right = subtreeB;
        if (subtreeB != nullptr) {
            subtreeB->parent = x;
        }

        transplant(x, z);  // z takes the place of x
        z->left = x;
        x->parent = z;
    }

    // ---------- Insertion fix-up ----------

    // Restores the properties after inserting a RED node.
    // Only property 3 (red-red) can be broken, and only when the parent is RED
    void fixInsert(Node* node) {
        while (node != root && isRed(node->parent)) {
            Node* parent = node->parent;
            // The parent is RED, so it is not the root: the grandparent always exists
            Node* grandparent = parent->parent;

            if (parent == grandparent->left) {
                Node* uncle = grandparent->right;

                if (isRed(uncle)) {
                    // Case 1: RED uncle -> recolor and move the problem two levels up
                    if (showCases) {
                        std::cout << "  [Insert Case 1] node " << node->item << ": RED uncle ("
                                  << uncle->item << ") -> parent " << parent->item
                                  << " and uncle turn BLACK, grandparent " << grandparent->item
                                  << " turns RED" << std::endl;
                    }
                    parent->color = Color::BLACK;
                    uncle->color = Color::BLACK;
                    grandparent->color = Color::RED;
                    node = grandparent;
                } else {
                    // BLACK uncle -> rotations
                    if (node == parent->right) {
                        // Case 2: Left-Right. Rotate the parent to turn it into Left-Left
                        if (showCases) {
                            std::cout << "  [Insert Case 2] node " << node->item
                                      << ": BLACK uncle, Left-Right -> LEFT rotation on parent "
                                      << parent->item << std::endl;
                        }
                        node = parent;
                        rotateLeft(node);
                        parent = node->parent;
                    }
                    // Case 3: Left-Left
                    if (showCases) {
                        std::cout << "  [Insert Case 3] node " << node->item
                                  << ": BLACK uncle, Left-Left -> RIGHT rotation on grandparent "
                                  << grandparent->item << " (parent turns BLACK, grandparent RED)"
                                  << std::endl;
                    }
                    parent->color = Color::BLACK;
                    grandparent->color = Color::RED;
                    rotateRight(grandparent);
                }
            } else {
                Node* uncle = grandparent->left;

                if (isRed(uncle)) {
                    // Case 1 (mirror): RED uncle
                    if (showCases) {
                        std::cout << "  [Insert Case 1] node " << node->item << ": RED uncle ("
                                  << uncle->item << ") -> parent " << parent->item
                                  << " and uncle turn BLACK, grandparent " << grandparent->item
                                  << " turns RED" << std::endl;
                    }
                    parent->color = Color::BLACK;
                    uncle->color = Color::BLACK;
                    grandparent->color = Color::RED;
                    node = grandparent;
                } else {
                    if (node == parent->left) {
                        // Case 2 (mirror): Right-Left
                        if (showCases) {
                            std::cout << "  [Insert Case 2] node " << node->item
                                      << ": BLACK uncle, Right-Left -> RIGHT rotation on parent "
                                      << parent->item << std::endl;
                        }
                        node = parent;
                        rotateRight(node);
                        parent = node->parent;
                    }
                    // Case 3 (mirror): Right-Right
                    if (showCases) {
                        std::cout << "  [Insert Case 3] node " << node->item
                                  << ": BLACK uncle, Right-Right -> LEFT rotation on grandparent "
                                  << grandparent->item << " (parent turns BLACK, grandparent RED)"
                                  << std::endl;
                    }
                    parent->color = Color::BLACK;
                    grandparent->color = Color::RED;
                    rotateLeft(grandparent);
                }
            }
        }

        // Property 2: the root is always BLACK
        root->color = Color::BLACK;
    }

    // ---------- Removal fix-up ----------

    // Restores the properties after removing a BLACK node.
    // x is the node that took its place (may be nullptr) and carries an "extra black".
    // The parent is passed separately because x can be nullptr
    void fixRemove(Node* x, Node* parent) {
        while (x != root && isBlack(x)) {
            if (x == parent->left) {
                Node* sibling = parent->right;

                // Case 1: RED sibling -> rotate to get a BLACK sibling
                if (isRed(sibling)) {
                    if (showCases) {
                        std::cout << "  [Remove Case 1] RED sibling " << sibling->item
                                  << " -> recolor and LEFT rotation on parent " << parent->item
                                  << std::endl;
                    }
                    sibling->color = Color::BLACK;
                    parent->color = Color::RED;
                    rotateLeft(parent);
                    sibling = parent->right;
                }

                Node* nearNephew = sibling->left;
                Node* farNephew = sibling->right;

                if (isBlack(nearNephew) && isBlack(farNephew)) {
                    // Case 2: BLACK sibling with BLACK nephews -> recolor, push the extra black up
                    if (showCases) {
                        std::cout << "  [Remove Case 2] BLACK sibling " << sibling->item
                                  << " with BLACK nephews -> sibling turns RED, extra black moves up to "
                                  << parent->item << std::endl;
                    }
                    sibling->color = Color::RED;
                    x = parent;
                    parent = x->parent;
                } else {
                    if (isBlack(farNephew)) {
                        // Case 3: far nephew BLACK, near nephew RED -> rotate to turn it into case 4
                        if (showCases) {
                            std::cout << "  [Remove Case 3] far nephew is BLACK, near nephew "
                                      << nearNephew->item << " is RED -> RIGHT rotation on sibling "
                                      << sibling->item << std::endl;
                        }
                        nearNephew->color = Color::BLACK;
                        sibling->color = Color::RED;
                        rotateRight(sibling);
                        sibling = parent->right;
                        farNephew = sibling->right;
                    }
                    // Case 4: far nephew RED -> one rotation finishes the fix-up
                    if (showCases) {
                        std::cout << "  [Remove Case 4] far nephew " << farNephew->item
                                  << " is RED -> LEFT rotation on parent " << parent->item
                                  << ", done" << std::endl;
                    }
                    sibling->color = parent->color;
                    parent->color = Color::BLACK;
                    farNephew->color = Color::BLACK;
                    rotateLeft(parent);
                    x = root;
                }
            } else {
                Node* sibling = parent->left;

                // Case 1 (mirror)
                if (isRed(sibling)) {
                    if (showCases) {
                        std::cout << "  [Remove Case 1] RED sibling " << sibling->item
                                  << " -> recolor and RIGHT rotation on parent " << parent->item
                                  << std::endl;
                    }
                    sibling->color = Color::BLACK;
                    parent->color = Color::RED;
                    rotateRight(parent);
                    sibling = parent->left;
                }

                Node* nearNephew = sibling->right;
                Node* farNephew = sibling->left;

                if (isBlack(nearNephew) && isBlack(farNephew)) {
                    // Case 2 (mirror)
                    if (showCases) {
                        std::cout << "  [Remove Case 2] BLACK sibling " << sibling->item
                                  << " with BLACK nephews -> sibling turns RED, extra black moves up to "
                                  << parent->item << std::endl;
                    }
                    sibling->color = Color::RED;
                    x = parent;
                    parent = x->parent;
                } else {
                    if (isBlack(farNephew)) {
                        // Case 3 (mirror)
                        if (showCases) {
                            std::cout << "  [Remove Case 3] far nephew is BLACK, near nephew "
                                      << nearNephew->item << " is RED -> LEFT rotation on sibling "
                                      << sibling->item << std::endl;
                        }
                        nearNephew->color = Color::BLACK;
                        sibling->color = Color::RED;
                        rotateLeft(sibling);
                        sibling = parent->left;
                        farNephew = sibling->left;
                    }
                    // Case 4 (mirror)
                    if (showCases) {
                        std::cout << "  [Remove Case 4] far nephew " << farNephew->item
                                  << " is RED -> RIGHT rotation on parent " << parent->item
                                  << ", done" << std::endl;
                    }
                    sibling->color = parent->color;
                    parent->color = Color::BLACK;
                    farNephew->color = Color::BLACK;
                    rotateRight(parent);
                    x = root;
                }
            }
        }

        // A RED x (or the root) simply becomes BLACK
        if (x != nullptr) {
            x->color = Color::BLACK;
        }
    }

    // ---------- Search helpers ----------
    // Only operator< is required from T; equality is derived from it

    Node* findNode(const T& item) const {
        Node* current = root;
        while (current != nullptr) {
            if (item < current->item) {
                current = current->left;
            } else if (current->item < item) {
                current = current->right;
            } else {
                return current;
            }
        }
        return nullptr;
    }

    Node* minNode(Node* node) const {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    // Height in edges: an empty subtree is -1 and a leaf is 0
    int heightOf(Node* node) const {
        if (node == nullptr) return -1;
        return 1 + std::max(heightOf(node->left), heightOf(node->right));
    }

    void destroyTree(Node* node) {
        if (node == nullptr) return;
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

    // ---------- Validation helper ----------

    // Returns the black-height of a subtree and sets valid to false if any property is broken.
    // lower and upper are the limits that the BST ordering imposes on the items of the subtree
    int validate(Node* node, const T* lower, const T* upper, bool& valid) const {
        if (node == nullptr) return 1;  // null leaves count as BLACK

        // BST ordering
        if (lower != nullptr && !(*lower < node->item)) valid = false;
        if (upper != nullptr && !(node->item < *upper)) valid = false;

        // Parent links
        if (node->left != nullptr && node->left->parent != node) valid = false;
        if (node->right != nullptr && node->right->parent != node) valid = false;

        // Property 3: no red-red
        if (isRed(node) && (isRed(node->left) || isRed(node->right))) valid = false;

        int leftBlackHeight = validate(node->left, lower, &node->item, valid);
        int rightBlackHeight = validate(node->right, &node->item, upper, valid);

        // Property 4: same number of BLACK nodes on every path
        if (leftBlackHeight != rightBlackHeight) valid = false;

        return leftBlackHeight + (isBlack(node) ? 1 : 0);
    }

    // ---------- Printing helpers ----------

    // Item followed by its color: 20(B) or 15(R)
    std::string label(Node* node) const {
        std::ostringstream builder;
        builder << node->item << (node->color == Color::RED ? "(R)" : "(B)");
        return builder.str();
    }

    void inOrder(Node* node) const {
        if (node == nullptr) return;
        inOrder(node->left);
        std::cout << label(node) << " ";
        inOrder(node->right);
    }

    void preOrder(Node* node) const {
        if (node == nullptr) return;
        std::cout << label(node) << " ";
        preOrder(node->left);
        preOrder(node->right);
    }

    void postOrder(Node* node) const {
        if (node == nullptr) return;
        postOrder(node->left);
        postOrder(node->right);
        std::cout << label(node) << " ";
    }

    // Breadth-first traversal, one level per line
    void levelOrder(Node* start) const {
        LinkedQueue<Node*> pending;
        pending.push(start);

        while (!pending.isEmpty()) {
            int levelSize = pending.size();
            for (int i = 0; i < levelSize; i++) {
                Node* current = pending.pop();

                std::cout << label(current) << " ";
                if (current->left != nullptr) pending.push(current->left);
                if (current->right != nullptr) pending.push(current->right);
            }
            std::cout << "\n";
        }
    }

    void drawTree() const {
        std::cout << label(root) << "\n";
        drawNode(root->left, "", root->right == nullptr);
        drawNode(root->right, "", true);
    }

    void drawNode(Node* node, const std::string& prefix, bool isLast) const {
        if (node == nullptr) return;
        std::cout << prefix << (isLast ? "└── " : "├── ") << label(node) << "\n";
        std::string nextPrefix = prefix + (isLast ? "    " : "│   ");
        drawNode(node->left, nextPrefix, node->right == nullptr);
        drawNode(node->right, nextPrefix, true);
    }

public:
    RedBlackTree() : root(nullptr), count(0), showCases(false) {}

    // Copying is disabled: a shallow copy would cause a double delete
    RedBlackTree(const RedBlackTree&) = delete;
    RedBlackTree& operator=(const RedBlackTree&) = delete;

    // Does not call the virtual clear() from inside the destructor
    ~RedBlackTree() override {
        destroyTree(root);
    }

    // Turns on/off the printing of each fix-up case (Red-Black only, not part of the Tree contract)
    void setShowCases(bool show) {
        showCases = show;
    }

    // Core Operations
    // Inserts an item as a RED leaf and fixes the properties. Duplicates are ignored.
    // The insertion is iterative (not recursive) because the fix-up walks up using parent pointers
    void insert(const T& item) override {
        Node* parent = nullptr;
        Node* current = root;

        while (current != nullptr) {
            parent = current;
            if (item < current->item) {
                current = current->left;
            } else if (current->item < item) {
                current = current->right;
            } else {
                return;  // duplicate
            }
        }

        Node* node = new Node(item);
        node->parent = parent;

        if (parent == nullptr) {
            root = node;
        } else if (item < parent->item) {
            parent->left = node;
        } else {
            parent->right = node;
        }

        count++;
        fixInsert(node);
    }

    // Inserts a random integer in [lowerBound, upperBound]. Only for numeric types
    void insertRandom(int lowerBound, int upperBound) override {
        if constexpr (std::is_arithmetic_v<T>) {
            static std::random_device device;
            static std::mt19937 generator(device());
            std::uniform_int_distribution<int> distribution(lowerBound, upperBound);
            insert(static_cast<T>(distribution(generator)));
        } else {
            throw std::logic_error("insertRandom requires a numeric item type.");
        }
    }

    // Removes an item and fixes the properties. Does nothing if the item is not found
    void remove(const T& item) override {
        Node* target = findNode(item);
        if (target == nullptr) return;

        // Two children: copy the in-order successor's item and remove the successor node instead
        if (target->left != nullptr && target->right != nullptr) {
            Node* successor = minNode(target->right);
            target->item = successor->item;
            target = successor;
        }

        // Now target has at most one child
        Node* child = (target->left != nullptr) ? target->left : target->right;
        Node* parent = target->parent;
        Color removedColor = target->color;

        transplant(target, child);
        delete target;
        count--;

        // Removing a RED node never breaks a property. Removing a BLACK one does
        if (removedColor == Color::BLACK) {
            fixRemove(child, parent);
        }
    }

    // Inspection
    bool search(const T& item) const override {
        return findNode(item) != nullptr;
    }

    void print(PrintStrategy strategy) const override {
        if (root == nullptr) {
            std::cout << "Empty tree\n\n";
            return;
        }

        switch (strategy) {
            case PrintStrategy::IN_ORDER:
                inOrder(root);
                std::cout << "\n";
                break;
            case PrintStrategy::PRE_ORDER:
                preOrder(root);
                std::cout << "\n";
                break;
            case PrintStrategy::POST_ORDER:
                postOrder(root);
                std::cout << "\n";
                break;
            case PrintStrategy::LEVEL_ORDER:
                levelOrder(root);
                break;
            case PrintStrategy::DRAW:
                drawTree();
                break;
        }
        std::cout << "\n";
    }

    // Checks the four Red-Black properties and the BST ordering. Useful for testing
    bool isValid() const {
        if (root == nullptr) return true;

        // Property 2: the root is BLACK (and has no parent)
        bool valid = (root->color == Color::BLACK) && (root->parent == nullptr);
        validate(root, nullptr, nullptr, valid);
        return valid;
    }

    // State
    // O(1): the counter is updated on every insert and remove
    int size() const override {
        return count;
    }

    // O(n): unlike the AVL tree, the nodes do not store their height
    int height() const override {
        return heightOf(root);
    }

    bool isEmpty() const override {
        return count == 0;
    }

    void clear() override {
        destroyTree(root);
        root = nullptr;
        count = 0;
    }
};

#endif //ED2_RED_BLACK_TREE_CPP_REDBLACKTREE_H