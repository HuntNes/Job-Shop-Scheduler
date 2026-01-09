#include <cassert>
#include <iostream>
#include "data_structures/LinkedList.h"

int main() {
    LinkedList<int> list;

    // Construction
    assert(list.empty());
    assert(list.size() == 0);

    // Insertion
    list.pushBack(1);
    list.pushBack(2);
    list.pushFront(0);

    assert(list.size() == 3);
    assert(list.find(1) != nullptr);
    assert(list.find(99) == nullptr);

    // Deletion
    assert(list.remove(1));
    assert(list.size() == 2);
    assert(!list.remove(42));

    // Edge cases
    list.clear();
    assert(list.empty());

    std::cout << "LinkedList unit tests passed!" << std::endl;
    return 0;
}