#ifndef ARRAY_H
#define ARRAY_H

#include <iostream>
#include <string>

class Array {
private:
    static const int MAX_SIZE = 100;
    int data[MAX_SIZE];
    int length;

public:
    Array();

    void push_back(int value);
    void insert_at(int index, int value);
    int get(int index) const;
    void remove_at(int index);
    void set(int index, int value);
    int size() const;
    void print() const;
    void clear();
    void save_binary(const std::string& filename) const;
    void load_binary(const std::string& filename);

    void save(std::ostream& os) const;
    void load(std::istream& is);
};

#endif 