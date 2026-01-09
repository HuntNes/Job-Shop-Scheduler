#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Node.h"
#include <cstddef>  // size_t
#include <utility>  // std::move

template <typename T>
class LinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    size_t listSize;

public:
    // --------------------
    // Constructor / Destructor
    // --------------------
    LinkedList()
        : head(nullptr), tail(nullptr), listSize(0) {}

    ~LinkedList() {
        clear();
    }

    // --------------------
    // COPY KAPALI (double free önleme)
    // --------------------
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // --------------------
    // MOVE AÇIK (Rule of 5)
    // --------------------
    LinkedList(LinkedList&& other) noexcept
        : head(other.head), tail(other.tail), listSize(other.listSize) {
        other.head = nullptr;
        other.tail = nullptr;
        other.listSize = 0;
    }

    LinkedList& operator=(LinkedList&& other) noexcept {
        if (this != &other) {
            clear();
            head = other.head;
            tail = other.tail;
            listSize = other.listSize;
            other.head = nullptr;
            other.tail = nullptr;
            other.listSize = 0;
        }
        return *this;
    }

    // --------------------
    // Core operations
    // --------------------

    // LVALUE (copy)
    void pushBack(const T& value) {
        Node<T>* node = new Node<T>(value);

        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        listSize++;
    }

    // RVALUE (move)
    void pushBack(T&& value) {
        Node<T>* node = new Node<T>(std::move(value));

        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
        listSize++;
    }

    // LVALUE (copy)
    void pushFront(const T& value) {
        Node<T>* node = new Node<T>(value);

        if (!head) {
            head = tail = node;
        } else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        listSize++;
    }

    // RVALUE (move)
    void pushFront(T&& value) {
        Node<T>* node = new Node<T>(std::move(value));

        if (!head) {
            head = tail = node;
        } else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        listSize++;
    }

    // --------------------
    // Utilities
    // --------------------
    bool empty() const {
        return listSize == 0;
    }

    size_t size() const {
        return listSize;
    }

    void clear() {
        Node<T>* curr = head;
        while (curr) {
            Node<T>* next = curr->next;
            delete curr;
            curr = next;
        }
        head = tail = nullptr;
        listSize = 0;
    }

    // --------------------
    // Iteration support
    // --------------------
    Node<T>* getHead() const {
        return head;
    }
};

#endif