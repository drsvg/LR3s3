#ifndef COMPLETE_BINARY_TREE_H
#define COMPLETE_BINARY_TREE_H

#include <iostream> 

class CompleteBinaryTree {
private:
    static const int MAX_NODES = 100;

    struct Node {
        int data;
        Node* left;
        Node* right;
        Node(int val);
    };

    Node* root;
    int count;

    void destroy(Node* node);
    bool isCompleteRec(Node* node, int index, int totalNodes) const;
    bool findRec(Node* node, int value) const;
    void printRec(Node* node) const;

public:
    CompleteBinaryTree();

    void insert(int value);
    bool find(int value) const;
    bool isComplete() const;
    int size() const;
    void print() const;
    void clear();

    void save(std::ostream& os) const;
    void load(std::istream& is);
    void save_binary(const std::string& filename) const;
    void load_binary(const std::string& filename);

    ~CompleteBinaryTree();
};

#endif