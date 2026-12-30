#pragma once

#include <iostream>
#include <memory>

template<class T>
class BinarySearchTree {
    public:
        class Node {
            public:
                int key;
                T value;
                std::unique_ptr<Node> left, right;

                Node(const int key, const T &value) : key(key), value(value), left(nullptr), right(nullptr) {}

                Node* min() {
                    if(left == nullptr) {
                        return this;
                    }else {
                        return left->min();
                    }
                }
        };

        void insert(const int &key, const T &value) {
            root = insert(key, value, root);
        }

        void remove(const int &key) {
            root = remove(key,root);
        }

        void printInOrder() {
            std::cout <<  "Printing In Order"  << std::endl;
            printInOrder(root);
        }

        int size() const {
            return elements_numbers;
        }
    
    private:
       std::unique_ptr<Node> root = nullptr;
       int elements_numbers = 0;

       std::unique_ptr<Node> insert(const int &key, const T &value, std::unique_ptr<Node> &node) {
            if(node == nullptr) {
                elements_numbers++;
                return std::make_unique<Node>(key, value);
            }else if(key < node->key) {
                node->left = insert(key, value, node->left);
            }else if(key > node->key) {
                node->right = insert(key, value, node->right);
            }else{
                // overwrite value if key already exists
                node->value = value;
                return std::move(node);
            }
            return std::move(node);
        }

        std::unique_ptr<Node> remove(const int &key, std::unique_ptr<Node> &node) {
            if(node == nullptr) return nullptr;

            if(key < node->key) {
                node->left = remove(key,node->left);
            }else if(key > node->key) {
                node->right = remove(key, node->right);
            } else {
                // Case One
                if(node->left == nullptr && node->right == nullptr) {
                    elements_numbers--;
                    node = nullptr;
                }

                //Case Two
                else if(node->left == nullptr) {
                    elements_numbers--;
                    node = std::move(node->right);
                }else if(node->right == nullptr) {
                    elements_numbers--;
                    node = std::move(node->left);
                }

                //Case Three
                else {
                    Node* min_right = node->right->min();
                    node->key = min_right->key;
                    node->value = min_right->value;
                    node->right = remove(node->key, node->right);
                }
            }
         return std::move(node);
        }

        void printInOrder(const std::unique_ptr<Node> &node) {
            if (node == nullptr) return;
            if(node->left != nullptr) {
                printInOrder(node->left);
            }
            std::cout << node->key << ": " << node->value << std::endl;
            if(node->right != nullptr) {
                printInOrder(node->right);
            }
        }
};
