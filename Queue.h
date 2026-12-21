#pragma once

#include <cstddef>

using namespace std;

template <typename T>
class Queue
{
private:
    struct Node
    {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t count;

public:
    Queue() : head(nullptr), tail(nullptr), count(0) {}

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    ~Queue() { clear(); }

    // Add to the back
    void enqueue(const T& value)
    {
        Node* n = new Node(value);
        if (tail == nullptr) head = tail = n;
        else { tail->next = n; tail = n; }
        count++;
    }

    // Remove from the front. Returns false if the queue is empty.
    bool dequeue(T& out)
    {
        if (head == nullptr) return false;
        Node* temp = head;
        out = temp->data;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete temp;
        count--;
        return true;
    }

    size_t size() const { return count; }
    bool empty() const { return count == 0; }

    void clear()
    {
        T discard;
        while (dequeue(discard)) {}
    }
};