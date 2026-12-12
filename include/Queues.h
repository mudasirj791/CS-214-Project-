// Queues.h - Linked-List FIFO Queue + Array-based Binary Min-Heap (Priority Queue)
#ifndef QUEUES_H
#define QUEUES_H

// ---------------------------------------------------------------------------
// LinkedQueue<T>: FIFO queue on a singly linked list with head & tail pointers.
// enqueue / dequeue / front are all O(1).
// ---------------------------------------------------------------------------
template <typename T>
class LinkedQueue {
    struct Node {
        T data;
        Node* next;
        Node(const T& d) : data(d), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    int count;
public:
    LinkedQueue() : head(nullptr), tail(nullptr), count(0) {}
    ~LinkedQueue() { clear(); }
    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;

    void enqueue(const T& v) {
        Node* n = new Node(v);
        if (tail) tail->next = n; else head = n;
        tail = n;
        count++;
    }
    bool dequeue(T& out) {
        if (!head) return false;
        Node* n = head;
        out = n->data;
        head = head->next;
        if (!head) tail = nullptr;
        delete n;
        count--;
        return true;
    }
    bool front(T& out) const {
        if (!head) return false;
        out = head->data;
        return true;
    }
    bool empty() const { return head == nullptr; }
    int size() const { return count; }
    void clear() { T tmp; while (dequeue(tmp)) {} }

    template <typename F>
    void forEach(F fn) const { for (Node* c = head; c; c = c->next) fn(c->data); }
};