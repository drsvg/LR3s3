#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <iostream>
#include <string>

class HashTable {
private:
    static const int TABLE_SIZE = 11;
    struct Entry {
        int key;
        bool occupied;
        Entry();
    };
    Entry table[TABLE_SIZE];

    int hash1(int key) const;
    int hash2(int key) const;

public:
    HashTable();

    void insertLinear(int key);
    void insertDouble(int key);
    bool findLinear(int key) const;
    bool findDouble(int key) const;
    void print() const;
    void clear();
    void save_binary(const std::string& filename) const;
    void load_binary(const std::string& filename);
    
    void save(std::ostream& os) const;
    void load(std::istream& is);
};

#endif 