#pragma once

#include <iostream>



enum class PrintOrder {
    PRE_ORDER,
    IN_ORDER,
    POST_ORDER
};

class AVLTree {
    public:
        class Node {
            public:
                int key, value, height;
                Node *left, *right;

                Node(const int &key, const int &value) : 
                    key(key), value(value), height(1), left(nullptr), right(nullptr) {}
        };

        AVLTree() = default;

        // Frees every node when the tree goes out of scope.
        ~AVLTree() {
            destroy(root);
        }

        // Copying would share the same nodes, and both trees would delete
        // them. Forbid it; moving hands the nodes over instead.
        AVLTree(const AVLTree &) = delete;
        AVLTree &operator=(const AVLTree &) = delete;

        AVLTree(AVLTree &&other) noexcept : root(other.root) {
            other.root = nullptr;
        }

        AVLTree &operator=(AVLTree &&other) noexcept {
            if (this != &other) {
                destroy(root);
                root = other.root;
                other.root = nullptr;
            }
            return *this;
        }

        int height(Node *node) {
            return node ? node->height : 0;
        }

        int max(const int &a, const int &b) {
            return (a > b) ? a : b;
        }

        void insert(const int &key, const int &value){
            root = insert(root, key, value);
        }

        bool remove(const int &key){
            if(root == nullptr) return false;
            if(!contains(key)) return false;
            root = remove(root, key);
            return true;
        }

        int* find(const int &key){
            Node *node = root;
            while(node != nullptr){
                if(key == node->key) return &node->value;
                else if(key < node->key) node = node->left;
                else node = node->right;
            }
            return nullptr; // or throw an exception if key not found
        }

        bool contains(const int &key){
            int *value = find(key);
            return value != nullptr;
        }

        void print(PrintOrder order = PrintOrder::IN_ORDER){
            if (root == nullptr) return;
            switch(order){
                case PrintOrder::PRE_ORDER:
                    printPreOrder(*root);
                    break;
                case PrintOrder::IN_ORDER:
                    printInOrder(*root);
                    break;
                case PrintOrder::POST_ORDER:
                    printPostOrder(*root);
                    break;
            }
        }

    private:
        Node *root = nullptr;

        void destroy(Node *node) {
            if (node == nullptr) return;
            destroy(node->left);
            destroy(node->right);
            delete node;
        }

        Node* insert(Node *node, const int &key, const int &value){
            // 1. Empty tree case
            if(node == nullptr){
                return new Node(key, value);
            }
            // 2. Insert in left or right subtree
            if(key < node->key){
                node->left = insert(node->left, key, value);
            }else if(key > node->key){
                node->right = insert(node->right, key, value);
            }else{
                // overwrite value if key already exists
                node->value = value;
                return node;
            }
            // 3. Update height
            node->height = 1 + max(height(node->left), height(node->right));
            // 4. Rebalance the tree
            node = rebalance(node);
            return node;
        }

        Node* remove(Node *node, const int &key){
            if(node == nullptr) return nullptr;

            if(key < node->key){
                node->left = remove(node->left, key);
            }else if(key > node->key){
                node->right = remove(node->right, key);
            }else{
                // Node with only one child or no child
                if(node->left == nullptr){
                    Node *temp = node->right;
                    delete node;
                    return temp;
                }else if(node->right == nullptr){
                    Node *temp = node->left;
                    delete node;
                    return temp;
                }
                // Node with two children: Get the inorder successor (smallest in the right subtree)
                Node *temp = getMin(node->right);
                // Copy the inorder successor's content to this node
                node->key = temp->key;
                node->value = temp->value;
                // Delete the inorder successor
                node->right = remove(node->right, temp->key);
            }
            // Update height and rebalance
            node->height = 1 + max(height(node->left), height(node->right));
            return rebalance(node);
        }

        Node* getMin(Node *node){
            Node *current = node;
            while(current && current->left != nullptr){
                current = current->left;
            }
            return current;
        }



        int balanceFactor(Node *node) {
            return node ? height(node->left) - height(node->right) : 0;
        }

        /*
        * AVL Tree can be rebalance using one of the follows operations
        * Left-left -> Rotate right
        * Right-right -> Rotate left
        * Right-Left -> Rotate right then left 
        * Left-Right -> Rotate left then right
        */
        Node* rebalance(Node *node){
            int bf = balanceFactor(node);
            // Left branch heavy
            if(bf > 1){
                if(balanceFactor(node->left) < 0){
                    node->left = leftRotate(node->left);
                }
                return rightRotate(node);
            }
            // Right branch heavy
            if(bf < -1){
                if(balanceFactor(node->right) > 0){
                    node->right = rightRotate(node->right);
                }
                return leftRotate(node);
            }
            return node;
        }

        Node* leftRotate(Node *node){
            Node *newRoot = node->right;
            node->right = newRoot->left;
            newRoot->left = node;
            node->height = 1 + max(height(node->left), height(node->right));
            newRoot->height = 1 + max(height(newRoot->left), height(newRoot->right));
            return newRoot;
        }

        Node* rightRotate(Node *node){
            Node *newRoot = node->left;
            node->left = newRoot->right;
            newRoot->right = node;
            node->height = 1 + max(height(node->left), height(node->right));
            newRoot->height = 1 + max(height(newRoot->left), height(newRoot->right));
            return newRoot;
        }

        void printInOrder(Node &node){
            if(node.left != nullptr){
                printInOrder(*node.left);
            }
            std::cout << node.value << std::endl;
            if(node.right != nullptr) {
                printInOrder(*node.right);
            }
        }

        void printPreOrder(Node &node){
            std::cout << node.key << std::endl;
             if(node.left != nullptr){
                printPreOrder(*node.left);
            }
            if(node.right != nullptr) {
                printPreOrder(*node.right);
            }
        }

        void printPostOrder(Node &node){
             if(node.left != nullptr){
                printPostOrder(*node.left);
            }
            if(node.right != nullptr) {
                printPostOrder(*node.right);
            }
            std::cout << node.value << std::endl;
        }

};