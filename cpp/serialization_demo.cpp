#include <iostream>
#include <fstream>
#include "Array.h"
#include "SinglyLinkedList.h"
#include "DoublyLinkedList.h"
#include "Queue.h"
#include "Stack.h"
#include "HashTable.h"
#include "CompleteBinaryTree.h"

using namespace std;

int main() {
    cout << "=== Binary Serialization Demo (C++) ===\n\n";

    // 1. Array
    {
        Array arr;
        arr.push_back(10);
        arr.push_back(20);
        arr.insert_at(1, 15);
        cout << "Array original: "; arr.print();

        arr.save_binary("array.bin");

        Array loaded;
        loaded.load_binary("array.bin");
        cout << "Array loaded:   "; loaded.print();
        cout << "Match: " << (arr.get(1) == loaded.get(1) ? "OK" : "FAIL") << "\n\n";
    }

    // 2. SinglyLinkedList
    {
        SinglyLinkedList sll;
        sll.push_back(1);
        sll.push_back(2);
        sll.push_back(3);
        cout << "SinglyLinkedList original: "; sll.print();

        sll.save_binary("sll.bin");

        SinglyLinkedList loaded;
        loaded.load_binary("sll.bin");
        cout << "SinglyLinkedList loaded:   "; loaded.print();
        cout << "Match: " << (loaded.get_at(1) == 2 ? "OK" : "FAIL") << "\n\n";
    }

    // 3. DoublyLinkedList
    {
        DoublyLinkedList dll;
        dll.push_back(4);
        dll.push_back(5);
        dll.push_back(6);
        cout << "DoublyLinkedList original: "; dll.print();

        dll.save_binary("dll.bin");

        DoublyLinkedList loaded;
        loaded.load_binary("dll.bin");
        cout << "DoublyLinkedList loaded:   "; loaded.print();
        cout << "Match: " << (loaded.get_back() == 6 ? "OK" : "FAIL") << "\n\n";
    }

    // 4. Queue
    {
        Queue q;
        q.push(7); q.push(8); q.push(9);
        cout << "Queue original: "; q.print();

        q.save_binary("queue.bin");

        Queue loaded;
        loaded.load_binary("queue.bin");
        cout << "Queue loaded:   "; loaded.print();
        cout << "Match: " << (loaded.peek() == 7 ? "OK" : "FAIL") << "\n\n";
    }

    // 5. Stack
    {
        Stack s;
        s.push(11); s.push(12); s.push(13);
        cout << "Stack original: "; s.print();

        s.save_binary("stack.bin");

        Stack loaded;
        loaded.load_binary("stack.bin");
        cout << "Stack loaded:   "; loaded.print();
        cout << "Match: " << (loaded.peek() == 13 ? "OK" : "FAIL") << "\n\n";
    }

    // 6. HashTable
    {
        HashTable h;
        h.insertLinear(10);
        h.insertLinear(21);
        cout << "HashTable original:\n"; h.print();

        h.save_binary("hash.bin");

        HashTable loaded;
        loaded.load_binary("hash.bin");
        cout << "HashTable loaded:\n"; loaded.print();
        cout << "Match: " << (loaded.findLinear(21) ? "OK" : "FAIL") << "\n\n";
    }

    // 7. CompleteBinaryTree
    {
        CompleteBinaryTree t;
        t.insert(1); t.insert(2); t.insert(3); t.insert(4);
        cout << "CompleteBinaryTree original: "; t.print();

        t.save_binary("tree.bin");

        CompleteBinaryTree loaded;
        loaded.load_binary("tree.bin");
        cout << "CompleteBinaryTree loaded:   "; loaded.print();
        cout << "Match: " << (loaded.find(4) ? "OK" : "FAIL") << "\n\n";
    }

    cout << "=== Serialization completed successfully! ===\n";
    cout << "\nTo verify that files are truly BINARY, run:\n";
    cout << "  hexdump -C array.bin\n";

    return 0;
}