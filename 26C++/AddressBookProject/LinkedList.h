#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include "Person.h"

struct Node {
    Person data;
    Node* next;
    Node* prev;

    Node(Person p) : data(p), next(nullptr), prev(nullptr) {}
};

class LinkedList {
private:
    Node* head;
    Node* tail;
    int size;

public:
    LinkedList();
    ~LinkedList();

    void append(Person p);
    bool remove(std::string name, std::string phone);
    void clear();
    int getSize() const { return size; }
    Node* getHead() const { return head; }

    // Sort function (Bubble sort for simplicity on linked list)
    void sortBy(int criterion); // 1:Name, 2:Address, 3:Group
};

#endif
