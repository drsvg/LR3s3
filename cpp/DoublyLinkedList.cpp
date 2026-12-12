#include "DoublyLinkedList.h"
#include <iostream>
#include <stdexcept>
#include <fstream>

using namespace std;

DoublyLinkedList::Node::Node(int val) : data(val), prev(nullptr), next(nullptr) {}

DoublyLinkedList::DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

void DoublyLinkedList::push_front(int value) {
    Node* node = new Node(value);
    node->next = head;
    if (head) head->prev = node;
    head = node;
    if (!tail) tail = node;
    ++count;
}

void DoublyLinkedList::push_back(int value) {
    Node* node = new Node(value);
    node->prev = tail;
    if (tail) tail->next = node;
    tail = node;
    if (!head) head = node;
    ++count;
}

void DoublyLinkedList::insert_after(int target, int value) {
    Node* cur = head;
    while (cur && cur->data != target)
        cur = cur->next;
    if (!cur) return;
    Node* node = new Node(value);
    node->next = cur->next;
    node->prev = cur;
    if (cur->next) cur->next->prev = node;
    cur->next = node;
    if (cur == tail) tail = node;
    ++count;
}

void DoublyLinkedList::insert_before(int target, int value) {
    Node* cur = head;
    while (cur && cur->data != target)
        cur = cur->next;
    if (!cur) return;
    if (cur == head) {
        push_front(value);
        return;
    }
    Node* node = new Node(value);
    node->next = cur;
    node->prev = cur->prev;
    cur->prev->next = node;
    cur->prev = node;
    ++count;
}

void DoublyLinkedList::pop_front() {
    if (!head) return;
    Node* tmp = head;
    head = head->next;
    if (head) head->prev = nullptr;
    else tail = nullptr;
    delete tmp;
    --count;
}

void DoublyLinkedList::pop_back() {
    if (!tail) return;
    Node* tmp = tail;
    tail = tail->prev;
    if (tail) tail->next = nullptr;
    else head = nullptr;
    delete tmp;
    --count;
}

void DoublyLinkedList::remove_by_value(int value) {
    Node* cur = head;
    while (cur && cur->data != value)
        cur = cur->next;
    if (!cur) return;
    if (cur->prev) cur->prev->next = cur->next;
    else head = cur->next;
    if (cur->next) cur->next->prev = cur->prev;
    else tail = cur->prev;
    delete cur;
    --count;
}

bool DoublyLinkedList::find(int value) const {
    Node* cur = head;
    while (cur) {
        if (cur->data == value) return true;
        cur = cur->next;
    }
    return false;
}

int DoublyLinkedList::get_at(int index) const {
    if (index < 0 || index >= count)
        throw out_of_range("Index out of range");
    Node* cur = head;
    for (int i = 0; i < index; ++i)
        cur = cur->next;
    return cur->data;
}

int DoublyLinkedList::size() const { return count; }

void DoublyLinkedList::print() const {
    Node* cur = head;
    cout << "[ ";
    while (cur) {
        cout << cur->data << " ";
        cur = cur->next;
    }
    cout << "]" << endl;
}

void DoublyLinkedList::insert_at(int index, int value) {
    if (index < 0 || index > count)
        throw std::out_of_range("Index out of range");
    if (index == 0) { push_front(value); return; }
    if (index == count) { push_back(value); return; }
    Node* cur = head;
    for (int i = 0; i < index; ++i)
        cur = cur->next;
    Node* node = new Node(value);
    node->prev = cur->prev;
    node->next = cur;
    cur->prev->next = node;
    cur->prev = node;
    ++count;
}

void DoublyLinkedList::remove_at(int index) {
    if (index < 0 || index >= count)
        throw std::out_of_range("Index out of range");
    if (index == 0) { pop_front(); return; }
    if (index == count - 1) { pop_back(); return; }
    Node* cur = head;
    for (int i = 0; i < index; ++i)
        cur = cur->next;
    cur->prev->next = cur->next;
    cur->next->prev = cur->prev;
    delete cur;
    --count;
}

int DoublyLinkedList::get_front() const {
    if (!head) throw std::out_of_range("List is empty");
    return head->data;
}

int DoublyLinkedList::get_back() const {
    if (!tail) throw std::out_of_range("List is empty");
    return tail->data;
}

void DoublyLinkedList::clear() {
    while (head) pop_front();
}

void DoublyLinkedList::save(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&count), sizeof(count));
    for (Node* cur = head; cur; cur = cur->next)
        os.write(reinterpret_cast<const char*>(&cur->data), sizeof(int));
}

void DoublyLinkedList::load(std::istream& is) {
    clear();
    int newCount = 0;
    if (!is.read(reinterpret_cast<char*>(&newCount), sizeof(newCount))) return;
    if (newCount < 0 || newCount > 1000000) throw std::runtime_error("Corrupted data");
    
    for (int i = 0; i < newCount; ++i) {
        int val;
        if (!is.read(reinterpret_cast<char*>(&val), sizeof(int))) break;
        push_back(val);
    }
}

void DoublyLinkedList::remove_after(int target) {
    if (!head) return;
    Node* cur = head;
    while (cur && cur->data != target)
        cur = cur->next;
        
    if (!cur || !cur->next) return; 
    
    Node* tmp = cur->next;
    cur->next = tmp->next;
    if (tmp->next) {
        tmp->next->prev = cur;
    } else {
        tail = cur; 
    }
    delete tmp;
    --count;
}

void DoublyLinkedList::remove_before(int target) {
    if (!head) return;
    Node* cur = head;
    while (cur && cur->data != target)
        cur = cur->next;
        
    if (!cur || !cur->prev) return; 
    
    Node* tmp = cur->prev;
    cur->prev = tmp->prev;
    if (tmp->prev) {
        tmp->prev->next = cur;
    } else {
        head = cur; 
    }
    delete tmp;
    --count;
}

DoublyLinkedList::~DoublyLinkedList() {
    Node* cur = head;
    while (cur) {
        Node* tmp = cur;
        cur = cur->next;
        delete tmp;
    }
}

void DoublyLinkedList::save_binary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file");
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    Node* cur = head;
    while (cur) {
        out.write(reinterpret_cast<const char*>(&cur->data), sizeof(int));
        cur = cur->next;
    }
}

void DoublyLinkedList::load_binary(const std::string& filename) {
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