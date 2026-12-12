#include "Queue.h"
#include <iostream>
#include <stdexcept>
#include <fstream>

using namespace std;

Queue::Node::Node(int val) : data(val), next(nullptr) {}

Queue::Queue() : front(nullptr), rear(nullptr), count(0) {}

void Queue::push(int value) {
    Node* node = new Node(value);
    if (rear) rear->next = node;
    else front = node;
    rear = node;
    ++count;
}

void Queue::pop() {
    if (!front) return;
    Node* tmp = front;
    front = front->next;
    if (!front) rear = nullptr;
    delete tmp;
    --count;
}

int Queue::peek() const {
    if (!front) throw out_of_range("Queue is empty");
    return front->data;
}

bool Queue::empty() const { return front == nullptr; }

int Queue::size() const { return count; }

void Queue::print() const {
    Node* cur = front;
    cout << "[ ";
    while (cur) {
        cout << cur->data << " ";
        cur = cur->next;
    }
    cout << "]" << endl;
}

void Queue::clear() {
    while (front) pop();
}

void Queue::save(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (Node* cur = front; cur; cur = cur->next)
        os.write(reinterpret_cast<const char*>(&cur->data), sizeof(int));
}

void Queue::load(std::istream& is) {
    clear();
    int newCount = 0;
    if (!is.read(reinterpret_cast<char*>(&newCount), sizeof(newCount))) return;
    if (newCount < 0 || newCount > 1000000) throw std::runtime_error("Corrupted data");
    
    for (int i = 0; i < newCount; ++i) {
        int val;
        if (!is.read(reinterpret_cast<char*>(&val), sizeof(int))) break;
        push(val); 
    }
}

Queue::~Queue() {
    while (front) {
        Node* tmp = front;
        front = front->next;
        delete tmp;
    }
}

void Queue::save_binary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file");
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    Node* cur = front;
    while (cur) {
        out.write(reinterpret_cast<const char*>(&cur->data), sizeof(int));
        cur = cur->next;
    }
}

void Queue::load_binary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open file");
    clear();
    int newCount = 0;
    in.read(reinterpret_cast<char*>(&newCount), sizeof(newCount));
    if (newCount < 0 || newCount > 1000000) throw std::runtime_error("Corrupted data");
    for (int i = 0; i < newCount; ++i) {
        int val;
        in.read(reinterpret_cast<char*>(&val), sizeof(int));
        push(val);
    }
}