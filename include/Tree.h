//
// Created by Junio Moreira on 26/11/26.
//

#ifndef ED2_RED_BLACK_TREE_CPP_TREE_H
#define ED2_RED_BLACK_TREE_CPP_TREE_H

enum class PrintStrategy {
    IN_ORDER,
    PRE_ORDER,
    POST_ORDER,
    LEVEL_ORDER,
    DRAW
};

template <typename T>
class Tree {
public:
    virtual ~Tree() = default;

    // Core Operations
    virtual void insert(const T& item) = 0;
    virtual void insertRandom(int lowerBound, int upperBound) = 0;
    virtual void remove(const T& item) = 0;

    // Inspection
    virtual bool search(const T& item) const = 0;
    virtual void print(PrintStrategy strategy) const = 0;

    // State
    virtual int size() const = 0;
    // Height counted in edges: empty tree = -1, single node (leaf) = 0
    virtual int height() const = 0;
    virtual bool isEmpty() const = 0;
    virtual void clear() = 0;
};

#endif //ED2_RED_BLACK_TREE_CPP_TREE_H