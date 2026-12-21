
#pragma once

#include <vector>
#include <functional>
#include <cstddef>


using namespace std;


template <typename K, typename V>
class HashMap
{
private:

    struct Node
    {
        K key;
        V value;
        Node* next;

        Node(const K& k, const V& v, Node* n = nullptr)
            : key(k), value(v), next(n)
        {
        }
    };

    vector<Node*> buckets;
    size_t currentSize;

    // Hash function
    size_t getIndex(const K& key) const
    {
        return std::hash<K>{}(key) % buckets.size();
    }

    // Increase capacity when necessary
    void rehash(size_t newCapacity)
    {
        vector<Node*> newBuckets(newCapacity, nullptr);

        for (Node* head : buckets)
        {
            Node* current = head;

            while (current != nullptr)
            {
                Node* nextNode = current->next;

                size_t index =
                    hash<K>{}(current->key) % newCapacity;

                current->next = newBuckets[index];
                newBuckets[index] = current;

                current = nextNode;
            }
        }

        buckets.swap(newBuckets);
    }

public:

    // Constructor
    explicit HashMap(size_t capacity = 16)
        : buckets(capacity == 0 ? 16 : capacity, nullptr),
        currentSize(0)
    {
    }

    // Prevent accidental shallow copies
    HashMap(const HashMap&) = delete;
    HashMap& operator=(const HashMap&) = delete;

    // Destructor
    ~HashMap()
    {
        clear();
    }

    // Insert or update an element
    // Returns true if a new element was inserted
    bool insertOrAssign(const K& key, const V& value)
    {
        size_t index = getIndex(key);

        Node* current = buckets[index];

        while (current != nullptr)
        {
            if (current->key == key)
            {
                current->value = value;
                return false;
            }

            current = current->next;
        }

        buckets[index] =
            new Node(key, value, buckets[index]);

        currentSize++;

        // Maintain a reasonable load factor
        if (static_cast<double>(currentSize) /
            buckets.size() > 0.75)
        {
            rehash(buckets.size() * 2);
        }

        return true;
    }

    // Find an element
    V* find(const K& key)
    {
        size_t index = getIndex(key);

        Node* current = buckets[index];

        while (current != nullptr)
        {
            if (current->key == key)
            {
                return &current->value;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Const version of find
    const V* find(const K& key) const
    {
        size_t index = getIndex(key);

        Node* current = buckets[index];

        while (current != nullptr)
        {
            if (current->key == key)
            {
                return &current->value;
            }

            current = current->next;
        }

        return nullptr;
    }

    // Check whether a key exists
    bool contains(const K& key) const
    {
        return find(key) != nullptr;
    }

    // Remove an element
    bool erase(const K& key)
    {
        size_t index = getIndex(key);

        Node* current = buckets[index];
        Node* previous = nullptr;

        while (current != nullptr)
        {
            if (current->key == key)
            {
                if (previous == nullptr)
                {
                    buckets[index] = current->next;
                }
                else
                {
                    previous->next = current->next;
                }

                delete current;
                currentSize--;

                return true;
            }

            previous = current;
            current = current->next;
        }

        return false;
    }

    // Return number of elements
    size_t size() const
    {
        return currentSize;
    }

    // Check whether HashMap is empty
    bool empty() const
    {
        return currentSize == 0;
    }

    // Remove all elements
    void clear()
    {
        for (Node*& head : buckets)
        {
            while (head != nullptr)
            {
                Node* temp = head;
                head = head->next;
                delete temp;
            }
        }

        currentSize = 0;
    }
};
