#include <iostream>
#include <sstream>
#include <bitset>
#include <optional>

template<typename T>
class HashTable {
    public:
        class Node {
            public:
                std::string key;
                T value;
                Node *next;

                Node(const std::string &key, const T &value) {
                    this->key = key;
                    this->value = value;
                    this->next = nullptr;
                }
        };

    static const int default_value = 10; 
    Node *array[default_value] = {nullptr};
    int array_size = default_value;
    int elements_numbers = 0;

    size_t getIndex(const std::string &key) {
        std::hash<std::string> str_hash;
        std::size_t hash = str_hash(key);
        return hash % array_size;
    }

    void add(const std::string &key, T value) {
        size_t index = getIndex(key);
        if(array[index] == nullptr) {
            array[index] = new Node(key, value);
        }else {
            Node *current = array[index];
            while(current != nullptr) {
                if(current->key == key) {
                    current->value = value;
                    return;
                }
                current = current->next;
            }
            Node *node = new Node(key, value);
            node->next = array[index];
            array[index] = node;
        }
        elements_numbers++;
    }

    std::optional<T> get(const std::string &key) {
        size_t index = getIndex(key);
        if(array[index] != nullptr) {
            Node *current = array[index];
            while(current != nullptr) {
                if(current->key.compare(key) == 0) {
                    return current->value;
                }
                current = current->next;
            }
        }
        return std::nullopt;
    }

    void remove(const std::string &key) {
        size_t index = getIndex(key);
        if(array[index] == nullptr)
            return;

        Node* trash = nullptr;
        if(array[index]->key.compare(key) == 0) {
            trash = array[index];
            array[index] = array[index]->next;
        }else {
            Node *prev = array[index];
            Node *current = array[index]->next;
            while(current != nullptr) {
                if(current->key.compare(key) == 0) {
                    trash = current;
                    prev->next = current->next;
                    break;
                }
                prev = current;
                current = current->next;
            }
        }
        if(trash) {
            delete(trash);
            elements_numbers--;
        }
    }
};