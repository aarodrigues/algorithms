#pragma once

#include <iostream>
#include <memory>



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
                std::unique_ptr<Node> left, right;

                Node(const int &key, const int &value) : 
                    key(key), value(value), height(1), left(nullptr), right(nullptr) {}
        };

        AVLTree() = default;

        int height(std::unique_ptr<Node> &node) {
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
            std::unique_ptr<Node> *node = &root;
            while(*node != nullptr){
                if(key == (*node)->key) return &(*node)->value;
                else if(key < (*node)->key) node = &(*node)->left;
                else node = &(*node)->right;
            }
            return nullptr;
        }

        bool contains(const int &key){
            int *value = find(key);
            return value != nullptr;
        }

        void print(PrintOrder order = PrintOrder::IN_ORDER){
            if (root == nullptr) return;
            switch(order){
                case PrintOrder::PRE_ORDER:
                    printPreOrder(root);
                    break;
                case PrintOrder::IN_ORDER:
                    printInOrder(root);
                    break;
                case PrintOrder::POST_ORDER:
                    printPostOrder(root);
                    break;
            }
        }

    private:
        std::unique_ptr<Node> root = nullptr;

        std::unique_ptr<Node> insert(std::unique_ptr<Node> &node, const int &key, const int &value){
            // 1. Empty tree case
            if(node == nullptr){
                return std::make_unique<Node>(key, value);
            }
            // 2. Insert in left or right subtree
            if(key < node->key){
                node->left = insert(node->left, key, value);
            }else if(key > node->key){
                node->right = insert(node->right, key, value);
            }else{
                // overwrite value if key already exists
                node->value = value;
                return std::move(node);
            }
            // 3. Update height
            node->height = 1 + max(height(node->left), height(node->right));
            // 4. Rebalance the tree
            return rebalance(node);
        }

        std::unique_ptr<Node> remove(std::unique_ptr<Node> &node, const int &key){
            if(node == nullptr) return nullptr;

            if(key < node->key){
                node->left = remove(node->left, key);
            }else if(key > node->key){
                node->right = remove(node->right, key);
            }else{
                // Node with only one child or no child
                if(node->left == nullptr){
                    std::unique_ptr<Node> temp = std::move(node->right);
                    node.reset();
                    return temp;
                }else if(node->right == nullptr){
                    std::unique_ptr<Node> temp = std::move(node->left);
                    node.reset();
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

        Node* getMin(std::unique_ptr<Node> &node){
            Node *current = node.get();
            while(current && current->left != nullptr){
                current = current->left.get();
            }
            return current;
        }



        int balanceFactor(std::unique_ptr<Node> &node) {
            return node ? height(node->left) - height(node->right) : 0;
        }

        /*
        * AVL Tree can be rebalance using one of the follows operations
        * Left-left -> Rotate right
        * Right-right -> Rotate left
        * Right-Left -> Rotate right then left 
        * Left-Right -> Rotate left then right
        */
        std::unique_ptr<Node> rebalance(std::unique_ptr<Node> &node){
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
            return std::move(node);
        }

        std::unique_ptr<Node> leftRotate(std::unique_ptr<Node> &node){
            std::unique_ptr<Node> newRoot = std::move(node->right);
            node->right = std::move(newRoot->left);
            node->height = 1 + max(height(node->left), height(node->right));
            newRoot->left = std::move(node);
            newRoot->height = 1 + max(height(newRoot->left), height(newRoot->right));
            return newRoot;
        }

        std::unique_ptr<Node> rightRotate(std::unique_ptr<Node> &node){
            std::unique_ptr<Node> newRoot = std::move(node->left);
            node->left = std::move(newRoot->right);
            node->height = 1 + max(height(node->left), height(node->right));
            newRoot->right = std::move(node);
            newRoot->height = 1 + max(height(newRoot->left), height(newRoot->right));
            return newRoot;
        }

        void printInOrder(std::unique_ptr<Node> &node){
            if(node->left != nullptr){
                printInOrder(node->left);
            }
            std::cout << node->value << std::endl;
            if(node->right != nullptr) {
                printInOrder(node->right);
            }
        }

        void printPreOrder(std::unique_ptr<Node> &node){
            std::cout << node->key << std::endl;
             if(node->left != nullptr){
                printPreOrder(node->left);
            }
            if(node->right != nullptr) {
                printPreOrder(node->right);
            }
        }

        void printPostOrder(std::unique_ptr<Node> &node){
             if(node->left != nullptr){
                printPostOrder(node->left);
            }
            if(node->right != nullptr) {
                printPostOrder(node->right);
            }
            std::cout << node->value << std::endl;
        }

};