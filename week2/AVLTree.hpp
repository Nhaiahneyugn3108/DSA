#ifndef AVLTREE_HPP
#define AVLTREE_HPP

#include <iostream>
#include <algorithm> // dùng std::max

struct AVLNode {
    int key;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(int k) : key(k), left(nullptr), right(nullptr), height(1) {}
};

class AVLTree {
private:
    AVLNode* root;

    // Lấy chiều cao của 1 node (nullptr thì trả về 0)
    int getHeight(AVLNode* node) const {
        if (node == nullptr) return 0;
        return node->height;
    }

    // Tính Balance Factor = Height(Left) - Height(Right)
    int getBalanceFactor(AVLNode* node) const {
        if (node == nullptr) return 0;
        return getHeight(node->left) - getHeight(node->right);
    }

    // Xoay phải (Right Rotation)
    AVLNode* rotateRight(AVLNode* y) {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;

        // Thực hiện xoay
        x->right = y;
        y->left = T2;

        // Cập nhật lại chiều cao
        y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;
        x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;

        return x; // x là gốc mới
    }

    // Xoay trái (Left Rotation)
    AVLNode* rotateLeft(AVLNode* x) {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;

        // Thực hiện xoay
        y->left = x;
        x->right = T2;

        // Cập nhật lại chiều cao
        x->height = std::max(getHeight(x->left), getHeight(x->right)) + 1;
        y->height = std::max(getHeight(y->left), getHeight(y->right)) + 1;

        return y; // y là gốc mới
    }

    // Giải phóng bộ nhớ khi hủy cây
    void freeTree(AVLNode* node) {
        if (node == nullptr) return;
        freeTree(node->left);
        freeTree(node->right);
        delete node;
    }

public:
    AVLTree() : root(nullptr) {}

    ~AVLTree() {
        freeTree(root);
    }

    int getTreeHeight() const {
        return getHeight(root);
    }

    // Các hàm chính sẽ hoàn thiện ở Tuần 3
    void insert(int key) {
        // TODO (Week 3): Cài đặt chèn và cân bằng lại bằng 4 trường hợp LL, RR, LR, RL
    }

    bool search(int key) const {
        AVLNode* current = root;
        while (current != nullptr) {
            if (key == current->key) return true;
            if (key < current->key) current = current->left;
            else current = current->right;
        }
        return false;
    }

    void deleteKey(int key) {
        // TODO (Week 3): Cài đặt xóa và cân bằng lại
    }
};

#endif