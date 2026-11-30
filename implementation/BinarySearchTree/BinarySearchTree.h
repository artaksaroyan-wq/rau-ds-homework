#ifndef BINARYSEARCHTREE_H
#define BINARYSEARCHTREE_H

#include <iostream>
#include <algorithm>

template <typename T>
class BinarySearchTree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node(const T& d) : data(d), left(nullptr), right(nullptr) {}
    };

    Node* _root;
    int _size;

    Node* insert_recursive(Node* node, const T& value) {
        if (node == nullptr) {
            _size++;
            return new Node(value);
        }
        if (value < node->data) {
            node->left = insert_recursive(node->left, value);
        }
        else if (value > node->data) {
            node->right = insert_recursive(node->right, value);
        }
        return node;
    }

    Node* find_min(Node* node) const {
        while (node != nullptr && node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    Node* remove_recursive(Node* node, const T& value) {
        if (node == nullptr) {
            return nullptr;
        }
        if (value < node->data) {
            node->left = remove_recursive(node->left, value);
        }
        else if (value > node->data) {
            node->right = remove_recursive(node->right, value);
        }
        else {
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                _size--;
                return nullptr;
            }
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                _size--;
                return temp;
            }
            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                _size--;
                return temp;
            }
            Node* minNode = find_min(node->right);
            node->data = minNode->data;
            node->right = remove_recursive(node->right, minNode->data);
        }
        return node;
    }

    bool find_recursive(Node* node, const T& value) const {
        if (node == nullptr) {
            return false;
        }
        if (value == node->data) {
            return true;
        }
        if (value < node->data) {
            return find_recursive(node->left, value);
        }
        return find_recursive(node->right, value);
    }

    void inorder_recursive(Node* node) const {
        if (node == nullptr) {
            return;
        }
        inorder_recursive(node->left);
        std::cout << node->data << " ";
        inorder_recursive(node->right);
    }

    void preorder_recursive(Node* node) const {
        if (node == nullptr) {
            return;
        }
        std::cout << node->data << " ";
        preorder_recursive(node->left);
        preorder_recursive(node->right);
    }

    void postorder_recursive(Node* node) const {
        if (node == nullptr) {
            return;
        }
        postorder_recursive(node->left);
        postorder_recursive(node->right);
        std::cout << node->data << " ";
    }

    void clear_recursive(Node* node) {
        if (node == nullptr) {
            return;
        }
        clear_recursive(node->left);
        clear_recursive(node->right);
        delete node;
    }

    int height_recursive(Node* node) const {
        if (node == nullptr) {
            return 0;
        }
        return 1 + std::max(height_recursive(node->left), height_recursive(node->right));
    }

    Node* copy_recursive(Node* node) {
        if (node == nullptr) {
            return nullptr;
        }
        Node* newNode = new Node(node->data);
        newNode->left = copy_recursive(node->left);
        newNode->right = copy_recursive(node->right);
        return newNode;
    }

public:
    /// 1. Конструктор по умолчанию
    BinarySearchTree() : _root(nullptr), _size(0) {}

    /// 2. Деструктор
    ~BinarySearchTree() {
        clear();
    }

    /// 3. Конструктор копирования
    BinarySearchTree(const BinarySearchTree& other) : _root(nullptr), _size(0) {
        _root = copy_recursive(other._root);
        _size = other._size;
    }

    /// 4. Оператор присваивания
    BinarySearchTree& operator=(const BinarySearchTree& other) {
        if (this != &other) {
            clear();
            _root = copy_recursive(other._root);
            _size = other._size;
        }
        return *this;
    }

    /// 5. insert(const T& value) - вставить
    void insert(const T& value) {
        _root = insert_recursive(_root, value);
    }

    /// 6. remove(const T& value) - удалить
    void remove(const T& value) {
        _root = remove_recursive(_root, value);
    }

    /// 7. find(const T& value) - найти элемент
    bool find(const T& value) const {
        return find_recursive(_root, value);
    }

    /// 8. inorder() - обход в порядке (выводит на консоль)
    void inorder() const {
        inorder_recursive(_root);
        std::cout << std::endl;
    }

    /// 9. preorder() - префиксный обход
    void preorder() const {
        preorder_recursive(_root);
        std::cout << std::endl;
    }

    /// 10. postorder() - постфиксный обход
    void postorder() const {
        postorder_recursive(_root);
        std::cout << std::endl;
    }

    /// 11. size() - количество элементов
    int size() const {
        return _size;
    }

    /// 12. height() - высота дерева
    int height() const {
        return height_recursive(_root);
    }

    /// 13. clear() - очистить
    void clear() {
        clear_recursive(_root);
        _root = nullptr;
        _size = 0;
    }

    /// 14. is_empty() - пусто ли
    bool is_empty() const {
        return _size == 0;
    }
};

#endif // BINARYSEARCHTREE_H