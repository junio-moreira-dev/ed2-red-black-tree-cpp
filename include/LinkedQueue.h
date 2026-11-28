//
// Created by Junio Moreira on 18/11/26.
//

#ifndef ED2_RED_BLACK_TREE_CPP_LINKEDQUEUE_H
#define ED2_RED_BLACK_TREE_CPP_LINKEDQUEUE_H

#include "Queue.h"
#include <iostream>
#include <stdexcept>
#include <sstream>
#include <string>

template <typename T>
class LinkedQueue : public Queue<T> {
private:
    // Internal struct to represent a node
    struct Node {
        T item;
        Node* next;

        explicit Node(const T& item) : item(item), next(nullptr) {}
        Node(const T& item, Node* next) : item(item), next(next) {}
    };

    Node* head;
    Node* tail;
    int count; // Standardized as 'count' to avoid shadowing the size() member function

    const std::string QUEUE_EMPTY = "Queue is empty.";

public:
    LinkedQueue() : head(nullptr), tail(nullptr), count(0) {}

    // Destructor to free dynamically allocated heap memory across all nodes
    ~LinkedQueue() override {
        clear();
    }

    // Core Operations
    // Enqueues a new item at the rear of the queue using the tail pointer
    void push(const T& item) override {
        Node* newNode = new Node(item);

        if (count == 0) {
            head = newNode;
        } else {
            tail->next = newNode;
        }

        tail = newNode;
        count++;
    }

    // Dequeues and returns the front element of the queue
    T pop() override {
        if (count == 0) {
            throw std::runtime_error(QUEUE_EMPTY);
        }

        Node* nodeToDelete = head;
        T removed = nodeToDelete->item;

        head = head->next;
        delete nodeToDelete;
        count--;

        if (count == 0) {
            tail = nullptr;
        }

        return removed;
    }

    // Inspection
    // Retrieves the element at the front of the queue without removing it
    T peek() const override {
        if (count == 0) {
            throw std::runtime_error(QUEUE_EMPTY);
        }
        return head->item;
    }

    // Retrieves the element at the rear of the queue without removing it
    T back() const override {
        if (count == 0) {
            throw std::runtime_error(QUEUE_EMPTY);
        }
        return tail->item;
    }

    // State
    int size() const override {
        return count;
    }

    bool isEmpty() const override {
        return count == 0;
    }

    bool isFull() const override {
        return false;
    }

    // Deallocates all nodes and resets the queue to an empty state
    void clear() override {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    // Generates a string representation of the queue from front to rear [item1, item2, ...]
    std::string toString() const {
        if (count == 0) {
            return "[]";
        }

        std::ostringstream builder;
        builder << "[";
        Node* current = head;

        while (current != nullptr) {
            builder << current->item;
            if (current->next != nullptr) {
                builder << ", ";
            }
            current = current->next;
        }

        builder << "]";
        return builder.str();
    }
};

#endif //ED2_RED_BLACK_TREE_CPP_LINKEDQUEUE_H