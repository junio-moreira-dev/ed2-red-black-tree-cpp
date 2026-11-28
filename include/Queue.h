//
// Created by Junio Moreira on 17/11/26.
//
#ifndef ED2_RED_BLACK_TREE_CPP_QUEUE_H
#define ED2_RED_BLACK_TREE_CPP_QUEUE_H

template <typename T>
class Queue {
public:
    virtual ~Queue() = default;

    // Core Operations
    virtual void push(const T& item) = 0;
    virtual T pop() = 0;

    // Inspection
    virtual T peek() const = 0;
    virtual T back() const = 0;

    // State
    virtual int size() const = 0;
    virtual bool isEmpty() const = 0;
    virtual bool isFull() const = 0;
    virtual void clear() = 0;
};

#endif //ED2_RED_BLACK_TREE_CPP_QUEUE_H
