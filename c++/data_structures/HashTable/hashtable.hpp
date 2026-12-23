#include <iostream>
#include <sstream>
#include <bitset>
#include <optional>
#include <memory>

template<typename T>
class HashTable {
    public:
        struct Node {
                std::string key;
                T value;
                std::unique_ptr<Node> next;

                Node(std::string_view key, const T &value, std::unique_ptr<Node> next = nullptr) 
                    : key(key), value(value), next(std::move(next)) {}
        };

    static const int default_value = 10; 
    std::unique_ptr<Node> array[default_value] = {nullptr};
    int array_size = default_value;
    size_t elements_numbers = 0;

    size_t getIndex(std::string_view key) {
        std::hash<std::string_view> str_hash;
        std::size_t hash = str_hash(key);
        return hash % array_size;
    }

    void add(std::string_view key, T value) {
        size_t index = getIndex(key);
        if(array[index] == nullptr) {
            array[index] = std::make_unique<Node>(key, value);
        }else {
            Node *current = array[index].get();
            while(current != nullptr) {
                if(current->key == key) {
                    current->value = value;
                    return;
                }
                current = current->next.get();
            }
            array[index] = std::make_unique<Node>(key, value, std::move(array[index]));
        }
        elements_numbers++;
    }

    std::optional<T> get(std::string_view key) {
        size_t index = getIndex(key);
        if(array[index] != nullptr) {
            Node *current = array[index].get();
            while(current != nullptr) {
                if(current->key == key) {
                    return current->value;
                }
                current = current->next.get();
            }
        }
        return std::nullopt;
    }

    void remove(std::string_view key) {
        size_t index = getIndex(key);

        std::unique_ptr<Node>* current = &array[index];

        while(*current != nullptr) {
            if((*current)->key == key) {
                *current = std::move((*current)->next);
                elements_numbers--;
                return;
            }
            current = &((*current)->next);
        }
    }
};