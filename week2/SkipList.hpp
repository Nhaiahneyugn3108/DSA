#ifndef SKIPLIST_HPP
#define SKIPLIST_HPP

#include <iostream>
#include <vector>
#include <random>
#include <limits>

struct Node {
    int key;
    std::vector<Node*> forward;

    Node(int k, int level) : key(k), forward(level + 1, nullptr) {}
};
class SkipList {
private:
    int maxLevel;
    double p;
    int currentLevel;
    Node* head;
    std::mt19937 rng;
    std::uniform_real_distribution<double> dist;
    int randomLevel() {
        int lvl = 0;
        while (dist(rng) < p && lvl < maxLevel) {
            lvl++;
        }
        return lvl;
    }
public:
    SkipList(int maxLvl = 16, double prob = 0.5, unsigned int seed = 42)
        : maxLevel(maxLvl), p(prob), currentLevel(0), rng(seed), dist(0.0, 1.0) {
        head = new Node(std::numeric_limits<int>::min(), maxLevel);
    }

    ~SkipList() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->forward[0];
            delete current;
            current = nextNode;
        }
    }
    // Chèn với chiều cao ngẫu nhiên (chính sách unique-key)
    bool insert(int key) {
        return insertWithLevel(key, randomLevel());
    }
    // Hàm hỗ trợ test ép chiều cao cố định cho bài hand-trace
    bool insertWithLevel(int key, int forcedLevel) {
        if (forcedLevel > maxLevel) forcedLevel = maxLevel;
        std::vector<Node*> update(maxLevel + 1, nullptr);
        Node* current = head;
        for (int i = currentLevel; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->key < key) {
                current = current->forward[i];
            }
            update[i] = current;
        }
        current = current->forward[0];
        // Từ chối nếu trùng khóa
        if (current != nullptr && current->key == key) {
            return false;
        }
        if (forcedLevel > currentLevel) {
            for (int i = currentLevel + 1; i <= forcedLevel; i++) {
                update[i] = head;
            }
            currentLevel = forcedLevel;
        }
        Node* newNode = new Node(key, forcedLevel);
        for (int i = 0; i <= forcedLevel; i++) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }
        return true;
    }
    // Tìm kiếm (tùy chọn in đường đi để đối chiếu hand-trace)
    bool search(int key, bool trace = false) const {
        Node* current = head;
        if (trace) {
            std::cout << "Trace search(" << key << "): head(L" << currentLevel << ")";
        }
        for (int i = currentLevel; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->key < key) {
                current = current->forward[i];
                if (trace) {
                    std::cout << " -> " << current->key << "(L" << i << ")";
                }
            }
            if (trace && i > 0) {
                if (current == head)
                    std::cout << " -> head(L" << (i - 1) << ")";
                else
                    std::cout << " -> " << current->key << "(L" << (i - 1) << ")";
            }
        }
        current = current->forward[0];
        bool found = (current != nullptr && current->key == key);
        if (trace) {
            if (found)
                std::cout << " -> " << current->key << "(L0) [FOUND]\n";
            else
                std::cout << " [NOT FOUND]\n";
        }
        return found;
    }
    bool deleteKey(int key) {
        std::vector<Node*> update(maxLevel + 1, nullptr);
        Node* current = head;
        for (int i = currentLevel; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->key < key) {
                current = current->forward[i];
            }
            update[i] = current;
        }
        current = current->forward[0];
        if (current == nullptr || current->key != key) {
            return false; // Không tìm thấy hoặc danh sách rỗng
        }
        for (int i = 0; i <= currentLevel; i++) {
            if (update[i]->forward[i] != current) {
                break;
            }
            update[i]->forward[i] = current->forward[i];
        }
        delete current;
        // Giảm currentLevel nếu các tầng trên cùng bị rỗng
        while (currentLevel > 0 && head->forward[currentLevel] == nullptr) {
            currentLevel--;
        }
        return true;
    }
    void display() const {
        std::cout << "----- Skip List Structure -----\n";
        for (int i = currentLevel; i >= 0; i--) {
            Node* node = head->forward[i];
            std::cout << "Level " << i << ": head -> ";
            while (node != nullptr) {
                std::cout << node->key << " -> ";
                node = node->forward[i];
            }
            std::cout << "nullptr\n";
        }
        std::cout << "-------------------------------\n";
    }
};
#endif