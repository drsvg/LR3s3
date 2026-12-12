use crate::array::Array;
use crate::singly_linked_list::SinglyLinkedList;
use crate::doubly_linked_list::DoublyLinkedList;
use crate::queue::Queue;
use crate::stack::Stack;
use crate::hash_table::HashTable;
use crate::complete_binary_tree::CompleteBinaryTree;

use std::fs;

#[test]
fn test_array_serialization() {
    let path = "test_array.txt";
    let mut arr = Array::new();
    arr.push_back(10);
    arr.push_back(20);
    arr.insert_at(1, 15);

    arr.save_to_file(path).unwrap();

    let mut loaded = Array::new();
    loaded.load_from_file(path).unwrap();

    assert_eq!(loaded.size(), 3);
    assert_eq!(loaded.get(0), 10);
    assert_eq!(loaded.get(1), 15);
    assert_eq!(loaded.get(2), 20);

    fs::remove_file(path).ok();
}

#[test]
fn test_singly_list_serialization() {
    let path = "test_sll.txt";
    let mut list = SinglyLinkedList::new();
    list.push_back(1);
    list.push_back(2);
    list.push_front(0);

    list.save_to_file(path).unwrap();

    let mut loaded = SinglyLinkedList::new();
    loaded.load_from_file(path).unwrap();

    assert_eq!(loaded.size(), 3);
    assert_eq!(loaded.get_front(), 0);
    assert_eq!(loaded.get_back(), 2);
    assert!(loaded.find(1));

    fs::remove_file(path).ok();
}

#[test]
fn test_doubly_list_serialization() {
    let path = "test_dll.txt";
    let mut list = DoublyLinkedList::new();
    list.push_back(5);
    list.push_back(6);
    list.push_front(4);

    list.save_to_file(path).unwrap();

    let mut loaded = DoublyLinkedList::new();
    loaded.load_from_file(path).unwrap();

    assert_eq!(loaded.size(), 3);
    assert_eq!(loaded.get_front(), 4);
    assert_eq!(loaded.get_back(), 6);

    fs::remove_file(path).ok();
}

#[test]
fn test_queue_serialization() {
    let path = "test_queue.txt";
    let mut q = Queue::new();
    q.push(100);
    q.push(200);
    q.push(300);

    q.save_to_file(path).unwrap();

    let mut loaded = Queue::new();
    loaded.load_from_file(path).unwrap();

    assert_eq!(loaded.size(), 3);
    assert_eq!(loaded.peek(), 100);

    fs::remove_file(path).ok();
}

#[test]
fn test_stack_serialization() {
    let path = "test_stack.txt";
    let mut s = Stack::new();
    s.push(1);
    s.push(2);
    s.push(3);

    s.save_to_file(path).unwrap();

    let mut loaded = Stack::new();
    loaded.load_from_file(path).unwrap();

    assert_eq!(loaded.size(), 3);
    assert_eq!(loaded.peek(), 3);

    fs::remove_file(path).ok();
}

#[test]
fn test_hash_table_serialization() {
    let path = "test_hash.txt";
    let mut ht = HashTable::new();
    ht.insert_linear(10);
    ht.insert_linear(21);
    ht.insert_double(32);

    ht.save_to_file(path).unwrap();

    let mut loaded = HashTable::new();
    loaded.load_from_file(path).unwrap();

    assert!(loaded.find_linear(10));
    assert!(loaded.find_linear(21));
    assert!(loaded.find_double(32));

    fs::remove_file(path).ok();
}

#[test]
fn test_tree_serialization() {
    let path = "test_tree.txt";
    let mut tree = CompleteBinaryTree::new();
    tree.insert(1);
    tree.insert(2);
    tree.insert(3);
    tree.insert(4);

    tree.save_to_file(path).unwrap();

    let mut loaded = CompleteBinaryTree::new();
    loaded.load_from_file(path).unwrap();

    assert_eq!(loaded.size(), 4);
    assert!(loaded.find(1));
    assert!(loaded.find(4));
    assert!(loaded.is_complete());

    fs::remove_file(path).ok();
}