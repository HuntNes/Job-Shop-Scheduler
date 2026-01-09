#ifndef NODE_H
#define NODE_H

#include <utility> // std::move

template <typename T>
struct Node {
    T data;
    Node<T>* next;
    Node<T>* prev;

    // Move constructor ile veri al
    Node(T&& value)
        : data(std::move(value)), next(nullptr), prev(nullptr) {}

    // Copy almayı da desteklemek istersek (güvenli)
    Node(const T& value)
        : data(value), next(nullptr), prev(nullptr) {}
};

#endif