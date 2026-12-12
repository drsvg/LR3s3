#ifndef SINGLY_LINKED_LIST_H
#define SINGLY_LINKED_LIST_H

#include <iostream>
#include <string>

class SinglyLinkedList {
private:
    struct Node {
        int data;
        Node* next;
        Node(int val);
    };
    Node* head;
    Node* tail;
    int count;

public:
    SinglyLinkedList();

    void push_front(int value);
    void push_back(int value);
    void insert_after(int target, int value);
    void insert_before(int target, int value);
    void pop_front();
    void pop_back();
    void remove_by_value(int value);
    bool find(int value) const;
    int get_at(int index) const;
    int size() const;
    void print() const;
    void insert_at(int index, int value); 
    void remove_at(int index);  
    void remove_after(int target);
    void remove_before(int target);
    int get_front() const;
    int get_back() const;
    void clear();
    void save(std::ostream& os) const;
    void load(std::istream& is);
    void save_binary(const std::string& filename) const;
    void load_binary(const std::string& filename);

    ~SinglyLinkedList();
};

#endif 