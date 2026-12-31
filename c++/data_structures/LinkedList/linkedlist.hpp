#pragma once

#include <iostream>
#include <sstream>
#include <memory>
#include <utility>

template<class T>
class LinkedList {
    public:
        class Node {
            public:
                int key;
                T item;
                std::unique_ptr<Node> next;

                Node(const int &key, const T &item) : key(key), item(item), next(nullptr) {}
        };

    std::unique_ptr<Node> head = nullptr;
    int size = 0;

    LinkedList() = default;

    ~LinkedList() {
        clear();
    }

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    LinkedList(LinkedList&& other) noexcept
        : head(std::move(other.head)), size(std::exchange(other.size, 0)) {}

    LinkedList& operator=(LinkedList&& other) noexcept {
        if (this != &other) {
            clear();                              // free our own nodes first
            head = std::move(other.head);
            size = std::exchange(other.size, 0);
        }
        return *this;
    }

    // Deletes the nodes one at a time, so a long list can't overflow the stack.
    void clear() {
        while (head) head = std::move(head->next);
        size = 0;
    }

    void add(const int &key, const T &item) {
        if(head == nullptr) {
            head = std::make_unique<Node>(key, item);
        }else {
            Node *current = head.get();
            while(current->next != nullptr) {
                current = current->next.get();
            }
            current->next = std::make_unique<Node>(key, item);
        }
        size++;
    }

    void remove(const int &key) {
        if(head == nullptr) return;
        if(head->key == key) {
            head = std::move(head->next);
            size--;
        }else {
            Node *current = head.get();
            while(current->next != nullptr) {
                if(current->next->key == key) {
                    current->next = std::move(current->next->next);
                    size--;
                    break;
                }
                current = current->next.get();
            }
        }
    }

     void print() {
        if(head == nullptr) return;

        Node *current = head.get();
        std::ostringstream oss;
        while(current->next != nullptr) {
            oss << current->key << " - " << current->item << " | ";
            current = current->next.get();
        }
        oss << current->key << " - " << current->item;
        std::cout << oss.str() << std::endl;
    }
};