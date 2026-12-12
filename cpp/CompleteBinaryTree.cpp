#include "CompleteBinaryTree.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <queue>
#include <fstream>
#include <queue>
#include <stdexcept>

using namespace std;

CompleteBinaryTree::Node::Node(int val) : data(val), left(nullptr), right(nullptr) {}

CompleteBinaryTree::CompleteBinaryTree() : root(nullptr), count(0) {}

void CompleteBinaryTree::destroy(Node* node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
}

#include <queue>

void CompleteBinaryTree::insert(int value) {
    if (count >= MAX_NODES) throw std::overflow_error("Tree is full");
    Node* node = new Node(value);
    ++count;
    if (!root) {
        root = node;
        return;
    }
    std::queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* cur = q.front();
        q.pop();
        if (!cur->left) {
            cur->left = node;
            return;
        } else {
            q.push(cur->left);
        }
        if (!cur->right) {
            cur->right = node;
            return;
        } else {
            q.push(cur->right);
        }
    }
}

bool CompleteBinaryTree::find(int value) const {
    return findRec(root, value);
}

bool CompleteBinaryTree::findRec(Node* node, int value) const {
    if (!node) return false;
    if (node->data == value) return true;
    return findRec(node->left, value) || findRec(node->right, value);
}

bool CompleteBinaryTree::isComplete() const {
    return isCompleteRec(root, 1, count);
}

bool CompleteBinaryTree::isCompleteRec(Node* node, int index, int totalNodes) const {
    if (!node) return true;
    if (index > totalNodes) return false;
    return isCompleteRec(node->left, 2 * index, totalNodes) &&
           isCompleteRec(node->right, 2 * index + 1, totalNodes);
}

int CompleteBinaryTree::size() const { return count; }

void CompleteBinaryTree::print() const {
    cout << "[ ";
    printRec(root);
    cout << "]" << endl;
}

void CompleteBinaryTree::printRec(Node* node) const {
    if (!node) return;
    cout << node->data << " ";
    printRec(node->left);
    printRec(node->right);
}

void CompleteBinaryTree::clear() {
    destroy(root);
    root = nullptr;
    count = 0;
}

void CompleteBinaryTree::save(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&count), sizeof(count));
    if (!root) return;
    
    std::queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* cur = q.front();
        q.pop();
        os.write(reinterpret_cast<const char*>(&cur->data), sizeof(int));
        if (cur->left) q.push(cur->left);
        if (cur->right) q.push(cur->right);
    }
}

void CompleteBinaryTree::load(std::istream& is) {
    clear();
    int newCount = 0;
    if (!is.read(reinterpret_cast<char*>(&newCount), sizeof(newCount))) return;
    if (newCount < 0 || newCount > MAX_NODES) throw std::runtime_error("Corrupted data");
    
    for (int i = 0; i < newCount; ++i) {
        int val;
        if (!is.read(reinterpret_cast<char*>(&val), sizeof(int))) break;
        insert(val); 
    }
}

void CompleteBinaryTree::save_binary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file");

    out.write(reinterpret_cast<const char*>(&count), sizeof(count));

    if (root) {
        std::queue<Node*> q;
        q.push(root);
        while (!q.empty()) {
            Node* cur = q.front(); 
            q.pop();
            out.write(reinterpret_cast<const char*>(&cur->data), sizeof(int));
            if (cur->left) q.push(cur->left);
            if (cur->right) q.push(cur->right);
        }
    }
    out.close();
}

void CompleteBinaryTree::load_binary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open file");

    clear();

    int new_count = 0;
    in.read(reinterpret_cast<char*>(&new_count), sizeof(new_count));
    if (new_count < 0 || new_count > MAX_NODES) throw std::runtime_error("Corrupted binary file");

    for (int i = 0; i < new_count; ++i) {
        int val;
        if (!in.read(reinterpret_cast<char*>(&val), sizeof(int))) break;
        insert(val);
    }
    in.close();
}

CompleteBinaryTree::~CompleteBinaryTree() {
    destroy(root);
}