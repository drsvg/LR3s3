#include "Stack.h"
#include <iostream>
#include <stdexcept>
#include <fstream>
#include <vector> 

using namespace std;

Stack::Node::Node(int val) : data(val), next(nullptr) {}

Stack::Stack() : topNode(nullptr), count(0) {}

void Stack::push(int value) {
    Node* node = new Node(value);
    node->next = topNode;
    topNode = node;
    ++count;
}

void Stack::pop() {
    if (!topNode) return;
    Node* tmp = topNode;
    topNode = topNode->next;
    delete tmp;
    --count;
}

int Stack::peek() const {
    if (!topNode) throw out_of_range("Stack is empty");
    return topNode->data;
}

bool Stack::empty() const { return topNode == nullptr; }

int Stack::size() const { return count; }

void Stack::print() const {
    Node* cur = topNode;
    cout << "[ ";
    while (cur) {
        cout << cur->data << " ";
        cur = cur->next;
    }
    cout << "]" << endl;
}

void Stack::clear() {
    while (topNode) pop();
}

void Stack::save(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (Node* cur = topNode; cur; cur = cur->next)
        os.write(reinterpret_cast<const char*>(&cur->data), sizeof(int));
}

void Stack::load(std::istream& is) {
    clear();
    int newCount = 0;
    if (!is.read(reinterpret_cast<char*>(&newCount), sizeof(newCount))) return;
    if (newCount < 0 || newCount > 1000000) throw std::runtime_error("Corrupted data");
    
    std::vector<int> vals(newCount);
    for (int i = 0; i < newCount; ++i) {
        if (!is.read(reinterpret_cast<char*>(&vals[i]), sizeof(int))) break;
    }
    for (int i = newCount - 1; i >= 0; --i) {
        push(vals[i]);
    }
}

void Stack::save_binary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file");
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    Node* cur = topNode;
    while (cur) {
        out.write(reinterpret_cast<const char*>(&cur->data), sizeof(int));
        cur = cur->next;
    }
}

void Stack::load_binary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open file");
    clear();
    int newCount = 0;
    in.read(reinterpret_cast<char*>(&newCount), sizeof(newCount));
    if (newCount < 0 || newCount > 1000000) throw std::runtime_error("Corrupted data");
    std::vector<int> vals(newCount);
    for (int i = 0; i < newCount; ++i) {
        in.read(reinterpret_cast<char*>(&vals[i]), sizeof(int));
    }
    for (int i = newCount - 1; i >= 0; --i) {
        push(vals[i]);
    }
}

Stack::~Stack() {
    while (topNode) {
        Node* tmp = topNode;
        topNode = topNode->next;
        delete tmp;
    }
}