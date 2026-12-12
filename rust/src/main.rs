mod array;
mod singly_linked_list;
mod doubly_linked_list;
mod queue;
mod stack;
mod hash_table;
mod complete_binary_tree;

use rust::array::Array;
use rust::singly_linked_list::SinglyLinkedList;
use rust::doubly_linked_list::DoublyLinkedList;
use rust::queue::Queue;
use rust::stack::Stack;
use rust::hash_table::HashTable;
use rust::complete_binary_tree::CompleteBinaryTree;

pub fn run() {
    println!("=== 1. Array ===");
    let mut arr = Array::new();
    arr.push_back(10);
    print!("push_back(10): ");
    arr.print();

    arr.push_back(20);
    print!("push_back(20): ");
    arr.print();

    arr.insert_at(1, 15);
    print!("insert_at(1, 15): ");
    arr.print();

    println!("get(1): {}", arr.get(1));

    arr.set(1, 99);
    print!("set(1, 99): ");
    arr.print();

    arr.remove_at(0);
    print!("remove_at(0): ");
    arr.print();

    println!("size(): {}", arr.size());


    println!("\n=== 2a. SinglyLinkedList ===");
    let mut sll = SinglyLinkedList::new();
    sll.push_back(1);
    sll.push_back(2);
    sll.push_back(3);
    sll.push_back(4);
    print!("push_back(1..4): ");
    sll.print();

    sll.push_front(0);
    print!("push_front(0): ");
    sll.print();

    sll.insert_at(2, 15);
    print!("insert_at(2, 15): ");
    sll.print();

    sll.remove_after(1);
    print!("remove_after(1): ");
    sll.print();

    sll.remove_before(4);
    print!("remove_before(4): ");
    sll.print();

    sll.remove_by_value(0);
    print!("remove_by_value(0): ");
    sll.print();

    println!("find(4): {}", if sll.find(4) { "true" } else { "false" });

    sll.pop_front();
    print!("pop_front(): ");
    sll.print();

    sll.pop_back();
    print!("pop_back(): ");
    sll.print();

    println!("size(): {}", sll.size());


    println!("\n=== 2b. DoublyLinkedList ===");
    let mut dll = DoublyLinkedList::new();
    dll.push_back(1);
    dll.push_back(2);
    dll.push_back(3);
    dll.push_back(4);
    print!("push_back(1..4): ");
    dll.print();

    dll.push_front(0);
    print!("push_front(0): ");
    dll.print();

    dll.insert_at(2, 15);
    print!("insert_at(2, 15): ");
    dll.print();

    dll.remove_after(1);
    print!("remove_after(1): ");
    dll.print();

    dll.remove_before(4);
    print!("remove_before(4): ");
    dll.print();

    dll.pop_front();
    print!("pop_front(): ");
    dll.print();

    dll.pop_back();
    print!("pop_back(): ");
    dll.print();

    println!("size(): {}", dll.size());


    println!("\n=== 3. Queue ===");
    let mut q = Queue::new();
    q.push(1);
    q.push(2);
    q.push(3);
    print!("push(1..3): ");
    q.print();

    println!("peek(): {}", q.peek());

    q.pop();
    print!("pop(): ");
    q.print();
    
    println!("size(): {}", q.size());


    println!("\n=== 4. Stack ===");
    let mut s = Stack::new();
    s.push(1);
    s.push(2);
    s.push(3);
    print!("push(1..3): ");
    s.print();

    println!("peek(): {}", s.peek());

    s.pop();
    print!("pop(): ");
    s.print();

    println!("size(): {}", s.size());


    println!("\n=== 5. HashTable ===");
    let mut ht = HashTable::new();
    println!("-- Linear probing --");
    ht.insert_linear(10);
    ht.insert_linear(21);
    ht.insert_linear(32);
    ht.print();
    println!("findLinear(21): {}", if ht.find_linear(21) { "true" } else { "false" });

    let mut ht2 = HashTable::new();
    println!("-- Double hashing --");
    ht2.insert_double(10);
    ht2.insert_double(21);
    ht2.insert_double(32);
    ht2.print();
    println!("findDouble(32): {}", if ht2.find_double(32) { "true" } else { "false" });


    println!("\n=== 6. CompleteBinaryTree ===");
    let mut tree = CompleteBinaryTree::new();
    tree.insert(1);
    tree.insert(2);
    tree.insert(3);
    tree.insert(4);
    print!("insert(1..4): ");
    tree.print();

    println!("find(3): {}", if tree.find(3) { "true" } else { "false" });
    println!("isComplete(): {}", if tree.is_complete() { "true" } else { "false" });
    println!("size(): {}", tree.size());


    println!("\n=== 7. Serialization ===");
    
    let mut arr2 = Array::new();
    arr2.push_back(100);
    arr2.save_to_file("array.bin").unwrap();
    let mut arr_loaded = Array::new();
    arr_loaded.load_from_file("array.bin").unwrap();
    println!("Array loaded (0): {}", arr_loaded.get(0));
    
    let mut sll2 = SinglyLinkedList::new();
    sll2.push_back(10);
    sll2.push_back(20);
    sll2.save_to_file("sll.bin").unwrap();
    let mut sll_loaded = SinglyLinkedList::new();
    sll_loaded.load_from_file("sll.bin").unwrap();
    println!("SLL loaded front: {}", sll_loaded.get_front());
    
    std::fs::remove_file("array.bin").ok();
    std::fs::remove_file("sll.bin").ok();
}

fn main() {
    run();
}