#include "HashTable.h"
#include <iostream>
#include <stdexcept>
#include <fstream>

using namespace std;

HashTable::Entry::Entry() : key(0), occupied(false) {}

HashTable::HashTable() {}

int HashTable::hash1(int key) const {
    return ((key % TABLE_SIZE) + TABLE_SIZE) % TABLE_SIZE;
}

int HashTable::hash2(int key) const {
    return 1 + (((key % (TABLE_SIZE - 1)) + (TABLE_SIZE - 1)) % (TABLE_SIZE - 1));
}

void HashTable::insertLinear(int key) {
    int idx = hash1(key);
    for (int i = 0; i < TABLE_SIZE; ++i) {
        int pos = (idx + i) % TABLE_SIZE;
        if (!table[pos].occupied) {
            table[pos].key = key;
            table[pos].occupied = true;
            return;
        }
        if (table[pos].key == key) return;
    }
    throw overflow_error("Hash table is full");
}

void HashTable::insertDouble(int key) {
    int h1 = hash1(key);
    int h2 = hash2(key);
    for (int i = 0; i < TABLE_SIZE; ++i) {
        int pos = (h1 + i * h2) % TABLE_SIZE;
        if (!table[pos].occupied) {
            table[pos].key = key;
            table[pos].occupied = true;
            return;
        }
        if (table[pos].key == key) return;
    }
    throw overflow_error("Hash table is full");
}

bool HashTable::findLinear(int key) const {
    int idx = hash1(key);
    for (int i = 0; i < TABLE_SIZE; ++i) {
        int pos = (idx + i) % TABLE_SIZE;
        if (!table[pos].occupied) return false;
        if (table[pos].key == key) return true;
    }
    return false;
}

bool HashTable::findDouble(int key) const {
    int h1 = hash1(key);
    int h2 = hash2(key);
    for (int i = 0; i < TABLE_SIZE; ++i) {
        int pos = (h1 + i * h2) % TABLE_SIZE;
        if (!table[pos].occupied) return false;
        if (table[pos].key == key) return true;
    }
    return false;
}

void HashTable::print() const {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        cout << i << ": ";
        if (table[i].occupied)
            cout << table[i].key;
        else
            cout << "empty";
        cout << endl;
    }
}

void HashTable::clear() {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        table[i].key = 0;
        table[i].occupied = false;
    }
}

void HashTable::save(std::ostream& os) const {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        os.write(reinterpret_cast<const char*>(&table[i].occupied), sizeof(bool));
        if (table[i].occupied)
            os.write(reinterpret_cast<const char*>(&table[i].key), sizeof(int));
    }
}

void HashTable::load(std::istream& is) {
    clear();
    for (int i = 0; i < TABLE_SIZE; ++i) {
        bool occupied = false;
        if (!is.read(reinterpret_cast<char*>(&occupied), sizeof(bool))) return;
        
        table[i].occupied = occupied;
        if (occupied) {
            if (!is.read(reinterpret_cast<char*>(&table[i].key), sizeof(int))) return;
        } else {
            table[i].key = 0;
        }
    }
}

void HashTable::save_binary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file");
    for (int i = 0; i < TABLE_SIZE; ++i) {
        out.write(reinterpret_cast<const char*>(&table[i].occupied), sizeof(bool));
        if (table[i].occupied) {
            out.write(reinterpret_cast<const char*>(&table[i].key), sizeof(int));
        }
    }
}

void HashTable::load_binary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open file");
    clear();
    for (int i = 0; i < TABLE_SIZE; ++i) {
        bool occupied = false;
        in.read(reinterpret_cast<char*>(&occupied), sizeof(bool));
        table[i].occupied = occupied;
        if (occupied) {
            in.read(reinterpret_cast<char*>(&table[i].key), sizeof(int));
        }
    }
}