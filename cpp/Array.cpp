#include "Array.h"
#include <iostream>
#include <stdexcept>
#include <fstream>

using namespace std;

Array::Array() : length(0) {}

void Array::push_back(int value) {
    if (length >= MAX_SIZE)
        throw out_of_range("Array is full");
    data[length++] = value;
}

void Array::insert_at(int index, int value) {
    if (index < 0 || index > length)
        throw out_of_range("Index out of range");
    if (length >= MAX_SIZE)
        throw out_of_range("Array is full");
    for (int i = length; i > index; --i)
        data[i] = data[i - 1];
    data[index] = value;
    ++length;
}

int Array::get(int index) const {
    if (index < 0 || index >= length)
        throw out_of_range("Index out of range");
    return data[index];
}

void Array::remove_at(int index) {
    if (index < 0 || index >= length)
        throw out_of_range("Index out of range");
    for (int i = index; i < length - 1; ++i)
        data[i] = data[i + 1];
    --length;
}

void Array::set(int index, int value) {
    if (index < 0 || index >= length)
        throw out_of_range("Index out of range");
    data[index] = value;
}

int Array::size() const { return length; }

void Array::print() const {
    cout << "[ ";
    for (int i = 0; i < length; ++i)
        cout << data[i] << " ";
    cout << "]" << endl;
}

void Array::clear() {
    length = 0;
}

void Array::save(std::ostream& os) const {
    os.write(reinterpret_cast<const char*>(&length), sizeof(length));
    os.write(reinterpret_cast<const char*>(data), sizeof(int) * length);
}

void Array::load(std::istream& is) {
    clear();
    int newLength = 0;
    if (!is.read(reinterpret_cast<char*>(&newLength), sizeof(newLength))) return;
    if (newLength < 0 || newLength > MAX_SIZE) throw std::runtime_error("Corrupted data");
    
    length = newLength;
    if (!is.read(reinterpret_cast<char*>(data), sizeof(int) * length)) {
        length = 0; 
    }
}

void Array::save_binary(const std::string& filename) const {
    std::ofstream out(filename, std::ios::binary);
    if (!out) throw std::runtime_error("Cannot open file");
    out.write(reinterpret_cast<const char*>(&length), sizeof(length));
    out.write(reinterpret_cast<const char*>(data), sizeof(int) * length);
}

void Array::load_binary(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary);
    if (!in) throw std::runtime_error("Cannot open file");
    in.read(reinterpret_cast<char*>(&length), sizeof(length));
    if (length < 0 || length > MAX_SIZE) throw std::runtime_error("Corrupted data");
    in.read(reinterpret_cast<char*>(data), sizeof(int) * length);
}