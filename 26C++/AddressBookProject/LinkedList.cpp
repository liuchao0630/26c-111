#include "LinkedList.h"

LinkedList::LinkedList() : head(nullptr), tail(nullptr), size(0) {}

LinkedList::~LinkedList() {
    clear();
}

void LinkedList::append(Person p) {
    Node* newNode = new Node(p);
    if (!head) {
        head = tail = newNode;
    } else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }
    size++;
}

bool LinkedList::remove(std::string name, std::string phone) {
    Node* curr = head;
    while (curr) {
        if (curr->data.name == name && curr->data.phone == phone) {
            if (curr->prev) curr->prev->next = curr->next;
            else head = curr->next;

            if (curr->next) curr->next->prev = curr->prev;
            else tail = curr->prev;

            delete curr;
            size--;
            return true;
        }
        curr = curr->next;
    }
    return false;
}

void LinkedList::clear() {
    Node* curr = head;
    while (curr) {
        Node* next = curr->next;
        delete curr;
        curr = next;
    }
    head = tail = nullptr;
    size = 0;
}

void LinkedList::sortBy(int criterion) {
    if (size < 2) return;
    bool swapped;
    do {
        swapped = false;
        Node* curr = head;
        while (curr && curr->next) {
            bool shouldSwap = false;
            if (criterion == 1) { // Name
                if (curr->data.name > curr->next->data.name) shouldSwap = true;
            } else if (criterion == 2) { // Address
                if (curr->data.address > curr->next->data.address) shouldSwap = true;
            } else if (criterion == 3) { // Group
                if (curr->data.group > curr->next->data.group) shouldSwap = true;
            }

            if (shouldSwap) {
                // Swap data
                Person temp = curr->data;
                curr->data = curr->next->data;
                curr->next->data = temp;
                swapped = true;
            }
            curr = curr->next;
        }
    } while (swapped);
}
