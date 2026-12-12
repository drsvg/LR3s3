#include <iostream>
#include "Array.h"
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "HashTable.h"
#include "CompleteBinaryTree.h"

using namespace std;

int main() {
    cout << "=== 1. Array ===" << endl;
    Array arr;
    arr.push_back(10);
    cout << "push_back(10): ";
    arr.print();

    arr.push_back(20);
    cout << "push_back(20): ";
    arr.print();

    arr.insert_at(1, 15);
    cout << "insert_at(1, 15): ";
    arr.print();

    cout << "get(1): " << arr.get(1) << endl;

    arr.set(1, 99);
    cout << "set(1, 99): ";
    arr.print();

    arr.remove_at(0);
    cout << "remove_at(0): ";
    arr.print();

    cout << "size(): " << arr.size() << endl;

    cout << "\n=== 2a. SinglyLinkedList ===" << endl;
    SinglyLinkedList sll;
    sll.push_back(1);
    cout << "push_back(1): ";
    sll.print();

    sll.push_back(2);
    cout << "push_back(2): ";
    sll.print();

    sll.push_front(0);
    cout << "push_front(0): ";
    sll.print();

    sll.insert_after(1, 15);
    cout << "insert_after(1, 15): ";
    sll.print();

    sll.insert_before(2, 25);
    cout << "insert_before(2, 25): ";
    sll.print();

    sll.remove_by_value(15);
    cout << "remove_by_value(15): ";
    sll.print();

    cout << "find(25): " << (sll.find(25) ? "true" : "false") << endl;
    cout << "get_at(2): " << sll.get_at(2) << endl;

    sll.pop_front();
    cout << "pop_front(): ";
    sll.print();

    sll.pop_back();
    cout << "pop_back(): ";
    sll.print();

    cout << "\n=== 2b. DoublyLinkedList ===" << endl;
    DoublyLinkedList dll;
    dll.push_back(1);
    cout << "push_back(1): ";
    dll.print();

    dll.push_back(2);
    cout << "push_back(2): ";
    dll.print();

    dll.push_front(0);
    cout << "push_front(0): ";
    dll.print();

    dll.insert_after(1, 15);
    cout << "insert_after(1, 15): ";
    dll.print();

    dll.insert_before(2, 25);
    cout << "insert_before(2, 25): ";
    dll.print();

    dll.remove_by_value(15);
    cout << "remove_by_value(15): ";
    dll.print();

    cout << "find(25): " << (dll.find(25) ? "true" : "false") << endl;

    dll.pop_front();
    cout << "pop_front(): ";
    dll.print();

    dll.pop_back();
    cout << "pop_back(): ";
    dll.print();

    cout << "\n=== 3. Queue ===" << endl;
    Queue q;
    q.push(1);
    cout << "push(1): ";
    q.print();

    q.push(2);
    cout << "push(2): ";
    q.print();

    q.push(3);
    cout << "push(3): ";
    q.print();

    cout << "peek(): " << q.peek() << endl;

    q.pop();
    cout << "pop(): ";
    q.print();

    cout << "\n=== 4. Stack ===" << endl;
    Stack s;
    s.push(1);
    cout << "push(1): ";
    s.print();

    s.push(2);
    cout << "push(2): ";
    s.print();

    s.push(3);
    cout << "push(3): ";
    s.print();

    cout << "peek(): " << s.peek() << endl;

    s.pop();
    cout << "pop(): ";
    s.print();

    cout << "\n=== 5. HashTable ===" << endl;
    HashTable ht;
    cout << "-- Linear probing --" << endl;
    ht.insertLinear(10);
    ht.insertLinear(21);
    ht.insertLinear(32);
    cout << "insertLinear(10), insertLinear(21), insertLinear(32):" << endl;
    ht.print();
    cout << "findLinear(21): " << (ht.findLinear(21) ? "true" : "false") << endl;

    HashTable ht2;
    cout << "-- Double hashing --" << endl;
    ht2.insertDouble(10);
    ht2.insertDouble(21);
    ht2.insertDouble(32);
    cout << "insertDouble(10), insertDouble(21), insertDouble(32):" << endl;
    ht2.print();
    cout << "findDouble(32): " << (ht2.findDouble(32) ? "true" : "false") << endl;

    cout << "\n=== 6. CompleteBinaryTree ===" << endl;
    CompleteBinaryTree tree;
    tree.insert(1);
    cout << "insert(1): ";
    tree.print();

    tree.insert(2);
    cout << "insert(2): ";
    tree.print();

    tree.insert(3);
    cout << "insert(3): ";
    tree.print();

    tree.insert(4);
    cout << "insert(4): ";
    tree.print();

    cout << "find(3): " << (tree.find(3) ? "true" : "false") << endl;
    cout << "isComplete(): " << (tree.isComplete() ? "true" : "false") << endl;

    return 0;
}