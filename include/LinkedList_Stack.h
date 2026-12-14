// LinkedList_Stack.h - Doubly Linked List (trip history) + two Stack versions
#ifndef LINKEDLIST_STACK_H
#define LINKEDLIST_STACK_H

// ---------------------------------------------------------------------------
// DoublyLinkedList<T>: head/tail pointers, prev/next links.
// append / prepend / erase(node) are O(1); search is O(N).
// Used as the Trip History so users can browse forward AND backward.
// ---------------------------------------------------------------------------
template <typename T>
class DoublyLinkedList {
public:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(const T& d) : data(d), prev(nullptr), next(nullptr) {}
    };
private:
    Node* headPtr;
    Node* tailPtr;
    int count;
public:
    DoublyLinkedList() : headPtr(nullptr), tailPtr(nullptr), count(0) {}
    ~DoublyLinkedList() {
        Node* c = headPtr;
        while (c) { Node* nx = c->next; delete c; c = nx; }
    }
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    Node* append(const T& v) {                 // O(1)
        Node* n = new Node(v);
        if (tailPtr) { tailPtr->next = n; n->prev = tailPtr; }
        else headPtr = n;
        tailPtr = n;
        count++;
        return n;
    }
    Node* prepend(const T& v) {                // O(1)
        Node* n = new Node(v);
        if (headPtr) { headPtr->prev = n; n->next = headPtr; }
        else tailPtr = n;
        headPtr = n;
        count++;
        return n;
    }
    // Unlink and delete a node we already hold a pointer to. O(1).
    void erase(Node* n) {
        if (!n) return;
        if (n->prev) n->prev->next = n->next; else headPtr = n->next;
        if (n->next) n->next->prev = n->prev; else tailPtr = n->prev;
        delete n;
        count--;
    }
    // Linear search with predicate. O(N).
    template <typename F>
    Node* find(F pred) const {
        for (Node* c = headPtr; c; c = c->next) if (pred(c->data)) return c;
        return nullptr;
    }
    Node* head() const { return headPtr; }
    Node* tail() const { return tailPtr; }
    int size() const { return count; }
    bool empty() const { return count == 0; }

    template <typename F>
    void forEach(F fn) const { for (Node* c = headPtr; c; c = c->next) fn(c->data); }
    template <typename F>
    void forEachReverse(F fn) const { for (Node* c = tailPtr; c; c = c->prev) fn(c->data); }
};