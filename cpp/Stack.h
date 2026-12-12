#ifndef STACK_H
#define STACK_H

#include <iostream>
#include <string>

class Stack {
private:
    struct Node {
        int data;
        Node* next;
        Node(int val);
    };
    Node* topNode;
    int count;

public:
    Stack();

    void push(int value);
    void pop();
    int peek() const;
    bool empty() const;
    int size() const;
    void print() const;
    void clear();
    void save_binary(const std::string& filename) const;
    void load_binary(const std::string& filename);
    
    void save(std::ostream& os) const;
    void load(std::istream& is);

    ~Stack();
};

#endif 