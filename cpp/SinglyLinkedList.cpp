#include "SinglyLinkedList.h"
#include <iostream>
#include <stdexcept>
#include <fstream>

using namespace std;

SinglyLinkedList::Node::Node(int val) : data(val), next(nullptr) {}

SinglyLinkedList::SinglyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

void SinglyLinkedList::push_front(int value) {
    Node* node = new Node(value);
    node->next = head;
    head = node;
    if (!tail) tail = node;
    ++count;
}

void SinglyLinkedList::push_back(int value) {
    Node* node = new Node(value);
    if (tail) {
        tail->next = node;
        tail = node;
    } else {
        head = tail = node;
    }
    ++count;
}

void SinglyLinkedList::insert_after(int target, int value) {
    Node* cur = head;
    while (cur && cur->data != target)
        cur = cur->next;
    if (!cur) return;
    Node* node = new Node(value);
    node->next = cur->next;
    cur->next = node;
    if (cur == tail) tail = node;
    ++count;
}

void SinglyLinkedList::insert_before(int target, int value) {
    if (!head) return;
    if (head->data == target) {
        push_front(value);
        return;
    }
    Node* cur = head;
    while (cur->next && cur->next->data != target)
        cur = cur->next;
    if (!cur->next) return;
    Node* node = new Node(value);
    node->next = cur->next;
    cur->next = node;
    ++count;
}

void SinglyLinkedList::pop_front() {
    if (!head) return;
    Node* tmp = head;
    head = head->next;
    if (!head) tail = nullptr;
    delete tmp;
    --count;
}

void SinglyLinkedList::pop_back() {
    if (!head) return;
    if (head == tail) {
        delete head;
        head = tail = nullptr;
        --count;
        return;
    }
    Node* cur = head;
    while (cur->next != tail)
        cur = cur->next;
    delete tail;
    tail = cur;
    tail->next = nullptr;
    --count;
}

void SinglyLinkedList::remove_by_value(int value) {
    if (!head) return;
    if (head->data == value) {
        pop_front();
        return;
    }
    Node* cur = head;
    while (cur->next && cur->next->data != value)
        cur = cur->next;
    if (!cur->next) return;
    Node* tmp = cur->next;
    cur->next = tmp->next;
    if (tmp == tail) tail = cur;
    delete tmp;
    --count;
}

bool SinglyLinkedList::find(int value) const {
    Node* cur = head;
    while (cur) {
        if (cur->data == value) return true;
        cur = cur->next;
    }
    return false;
}

int SinglyLinkedList::get_at(int index) const {
    if (index < 0 || index >= count)
        throw out_of_range("Index out of range");
    Node* cur = head;
    for (int i = 0; i < index; ++i)
        cur = cur->next;
    return cur->data;
}

int SinglyLinkedList::size() const { return count; }

void SinglyLinkedList::print() const {
    Node* cur = head;
    cout << "[ ";
    while (cur) {
        cout << cur->data << " ";
        cur = cur->next;
    }
    cout << "]" << endl;
}

void SinglyLinkedList::insert_at(int index, int value) {
    if (index < 0 || index > count)
        throw std::out_of_range("Index out of range");
    if (index == 0) { push_front(value); return; }
    if (index == count) { push_back(value); return; }
    Node* cur = head;
    for (int i = 0; i < index - 1; ++i)
        cur = cur->next;
    Node* node = new Node(value);
    node->next = cur->next;
    cur->next = node;
    ++count;
}

void SinglyLinkedList::remove_at(int index) {
    if (index < 0 || index >= count)
        throw std::out_of_range("Index out of range");
    if (index == 0) { pop_front(); return; }
    Node* cur = head;
    for (int i = 0; i < index - 1; ++i)
        cur = cur->next;
    Node* tmp = cur->next;
    cur->next = tmp->next;
    if (tmp == tail) tail = cur;
    delete tmp;
    --count;
}

int SinglyLinkedList::get_front() const {
    if (!head) throw std::out_of_range("List is empty");
    return head->data;
}

int SinglyLinkedList::get_back() const {
    if (!tail) throw std::out_of_range("List is empty");
    return tail->data;
}

void SinglyLinkedList::clear() {
    while (head) pop_front();
}

void SinglyLinkedList::save(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (Node* cur = head; cur; cur = cur->next)
        os.write(reinterpret_cast<const char*>(&cur->data), sizeof(int));
}

void SinglyLinkedList::load(std::istream& is) {
    clear();
    int newCount = 0;
    if (!is.read(reinterpret_cast<char*>(&newCount), sizeof(newCount))) return;
    if (newCount < 0 || newCount > 1000000) throw std::runtime_error("Corrupted data");
    
    for (int i = 0; i < newCount; ++i) {
        int val;
        if (!is.read(reinterpret_cast<char*>(&val), sizeof(int))) break;
        push_back(val);
    }
    count = newCount;
}

void SinglyLinkedList::remove_after(int target) {
    if (!head) return;
    Node* cur = head;
    while (cur && cur->data != target)
        cur = cur->next;
    
    if (!cur || !cur->next) return;
    
    Node* tmp = cur->next;
    cur->next = tmp->next;
    if (tmp == tail) tail = cur; 
    delete tmp;
    --count;
}

void SinglyLinkedList::remove_before(int target) {
    if (!head) return;
    if (head->data == target) return;
    if (head->next && head->next->data == target) {
        pop_front();
        return;
    }
    
    Node* cur = head;
    while (cur->next && cur->next->next && cur->next->next->data != target)
        cur = cur->next;
        
    if (!cur->next || !cur->next->next) return;
    
    Node* tmp = cur->next;
    cur->next = tmp->next;
    delete tmp;
    --count;
}

SinglyLinkedList::~SinglyLinkedList() {
    Node* cur = head;
    while (cur) {
        Node* tmp = cur;
        cur = cur->next;
        delete tmp;
    }
}

void SinglyLinkedList::save_binary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file");
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    Node* cur = head;
    while (cur) {
        out.write(reinterpret_cast<const char*>(&cur->data), sizeof(int));
        cur = cur->next;
    }
}

void SinglyLinkedList::load_binary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open file");
    clear();
    int newCount = 0;
    in.read(reinterpret_cast<char*>(&newCount), sizeof(newCount));
    if (newCount < 0 || newCount > 1000000) throw std::runtime_error("Corrupted data");
    for (int i = 0; i < newCount; ++i) {
        int val;
        in.read(reinterpret_cast<char*>(&val), sizeof(int));
        push_back(val);
    }
}