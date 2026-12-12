use rust::array::Array;
use rust::singly_linked_list::SinglyLinkedList;
use rust::doubly_linked_list::DoublyLinkedList;
use rust::queue::Queue;
use rust::stack::Stack;
use rust::hash_table::HashTable;
use rust::complete_binary_tree::CompleteBinaryTree;

// ARRAY
#[test]
fn test_array_full_coverage() {
    let mut arr = Array::new();
    assert_eq!(arr.size(), 0);

    arr.push_back(10);
    arr.push_back(20);
    arr.insert_at(1, 15);
    assert_eq!(arr.get(1), 15);
    arr.set(1, 99);
    assert_eq!(arr.get(1), 99);
    arr.remove_at(0);
    arr.print();

    let mut arr2 = Array::new();
    for i in 0..100 {
        arr2.push_back(i);
    }
    
    let path = "test_array.bin";
    arr2.save_to_file(path).unwrap();
    let mut loaded = Array::new();
    loaded.load_from_file(path).unwrap();
    std::fs::remove_file(path).ok();
}

#[test]
#[should_panic(expected = "Index out of range")]
fn test_array_get_panic() { Array::new().get(0); }

#[test]
#[should_panic(expected = "Index out of range")]
fn test_array_set_panic() { Array::new().set(0, 1); }

#[test]
#[should_panic(expected = "Index out of range")]
fn test_array_insert_panic() { Array::new().insert_at(5, 1); }

#[test]
#[should_panic(expected = "Index out of range")]
fn test_array_remove_panic() { Array::new().remove_at(0); }

#[test]
#[should_panic(expected = "Array is full")]
fn test_array_push_overflow() {
    let mut arr = Array::new();
    for i in 0..100 { arr.push_back(i); }
    arr.push_back(101);
}

#[test]
fn test_array_binary_serialization() {
    let path = "test_array_unique.bin"; 
    let mut arr = Array::new();
    arr.push_back(10);
    arr.push_back(20);
    
    arr.save_binary(path).unwrap();
    let mut loaded = Array::new();
    loaded.load_binary(path).unwrap();
    
    assert_eq!(loaded.size(), 2);
    assert_eq!(loaded.get(0), 10);
    assert_eq!(loaded.get(1), 20);
    
    std::fs::remove_file(path).ok();
}

// SINGLY LINKED LIST
#[test]
fn test_sll_full_coverage() {
    let mut list = SinglyLinkedList::new();
    list.push_back(10);
    list.push_back(20);
    list.push_front(5);
    list.insert_at(1, 7);
    assert!(list.find(10));

    list.remove_at(1);
    list.remove_by_value(10);
    list.pop_front();
    list.pop_back();
    list.clear();
    list.print();
}

#[test]
fn test_sll_empty_ops() {
    let mut list = SinglyLinkedList::new();
    list.pop_front();
    list.pop_back();
    list.remove_by_value(10);
    list.remove_after(10);
    list.remove_before(10);
}

#[test]
fn test_sll_deep_edges() {
    let mut list = SinglyLinkedList::new();

    list.insert_at(0, 100);
    assert_eq!(list.get_front(), 100);
    
    list.insert_at(1, 200);
    assert_eq!(list.get_back(), 200);

    let mut empty = SinglyLinkedList::new();
    empty.pop_back(); 
    empty.pop_front();
    
    list.pop_front();
    list.pop_back(); 
    assert_eq!(list.size(), 0);

    list.push_back(10);
    list.push_back(20);
    list.remove_by_value(10); 
    assert_eq!(list.get_front(), 20);

    list.remove_by_value(999);
    assert_eq!(list.size(), 1);

    list.pop_front();
    let res = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
        list.get_front();
    }));
    assert!(res.is_err());
}

#[test]
fn test_sll_extreme_edges() {
    let mut list = SinglyLinkedList::new();
    
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.remove_at(1); 
    assert_eq!(list.size(), 2);
    assert!(!list.find(20));

    list.remove_at(1); 
    list.remove_at(0); 
    assert_eq!(list.size(), 0);

    list.push_back(1);
    list.push_back(2);
    list.remove_before(2); 
    assert_eq!(list.get_front(), 2);

    list.push_back(3);
    list.remove_before(999); 
    assert_eq!(list.size(), 2);

    list.remove_after(3); 
    assert_eq!(list.size(), 2);

    list.remove_after(999);
    assert_eq!(list.size(), 2);

    list.remove_after(2); 
    assert_eq!(list.size(), 1);
    assert_eq!(list.get_back(), 2);
}

#[test]
fn test_sll_insert_before_after() {
    let mut list = SinglyLinkedList::new();
    
    list.insert_after(999, 1);
    list.insert_before(999, 1);
    assert_eq!(list.size(), 0);

    list.push_back(10);
    list.insert_before(10, 5);  
    list.insert_after(10, 20);  
    assert_eq!(list.size(), 3);
    assert_eq!(list.get_front(), 5);
    assert_eq!(list.get_back(), 20);

    list.insert_after(10, 15);  
    list.insert_before(20, 18); 
    assert_eq!(list.size(), 5);
    
    assert_eq!(list.get_front(), 5);
    list.pop_front();
    assert_eq!(list.get_front(), 10);
    list.pop_front();
    assert_eq!(list.get_front(), 15);

    list.insert_after(999, 1);
    list.insert_before(999, 1);
    assert_eq!(list.size(), 3);
}

#[test]
fn test_sll_binary_serialization() {
    let path = "test_sll.bin";
    let mut list = SinglyLinkedList::new();
    list.push_back(5);
    list.push_back(6);
    
    list.save_binary(path).unwrap();
    let mut loaded = SinglyLinkedList::new();
    loaded.load_binary(path).unwrap();
    
    assert_eq!(loaded.size(), 2);
    assert_eq!(loaded.get_front(), 5);
    
    std::fs::remove_file(path).ok();
}

#[test]
fn test_sll_binary_serialization_full() {
    let path = "test_sll_bin.bin";
    let mut list = SinglyLinkedList::new();
    
    list.save_binary(path).unwrap();
    let mut loaded = SinglyLinkedList::new();
    loaded.load_binary(path).unwrap();
    assert_eq!(loaded.size(), 0);

    list.push_back(10);
    list.push_back(20);
    list.save_binary(path).unwrap();
    let mut loaded2 = SinglyLinkedList::new();
    loaded2.load_binary(path).unwrap();
    
    assert_eq!(loaded2.size(), 2);
    assert_eq!(loaded2.get_front(), 10);
    assert_eq!(loaded2.get_back(), 20);

    std::fs::write(path, [0xFF; 8]).unwrap(); 
    let mut loaded3 = SinglyLinkedList::new();
    let _ = loaded3.load_binary(path); 
    
    std::fs::remove_file(path).ok();
}

#[test]
fn test_sll_extra_coverage() {
    let mut list = SinglyLinkedList::new();
    
    list.insert_at(0, 1);
    assert_eq!(list.get_front(), 1);
    
    list.pop_front();
    list.pop_back();
    assert_eq!(list.size(), 0);

    list.insert_before(999, 1);
    list.insert_after(999, 1);
    assert_eq!(list.size(), 0);

    list.remove_before(999);
    list.remove_after(999);
    assert_eq!(list.size(), 0);

    let res = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
        list.get_front();
    }));
    assert!(res.is_err());
}

#[test]
fn test_sll_deep_branches() {
    let mut list = SinglyLinkedList::new();
    
    list.insert_at(0, 10);
    list.insert_at(1, 20); 
    assert_eq!(list.size(), 2);
    
    list.insert_at(1, 15); 
    assert_eq!(list.size(), 3);

    list.remove_before(999);
    assert_eq!(list.size(), 3); 

    list.remove_before(20); 
    assert_eq!(list.size(), 2); 

    list.push_back(30);
    list.remove_before(30); 
    assert_eq!(list.size(), 2);

    list.remove_after(30);
    assert_eq!(list.size(), 2);

    list.remove_after(list.get_front()); 
    assert_eq!(list.size(), 1); 

    let path = "test_sll_text.txt";
    list.save_to_file(path).unwrap();
    let mut loaded = SinglyLinkedList::new();
    loaded.load_from_file(path).unwrap();
    assert_eq!(loaded.size(), 1);
    std::fs::remove_file(path).ok();
}

// DOUBLY LINKED LIST
#[test]
fn test_dll_full_coverage() {
    let mut list = DoublyLinkedList::new();
    list.push_back(10);
    list.push_back(20);
    list.push_front(5);
    list.insert_at(1, 7);
    assert!(list.find(10));

    list.remove_at(1);
    list.pop_front();
    list.pop_back();
    list.clear();
    list.print();

    let mut list2 = DoublyLinkedList::new();
    list2.push_back(1);
    list2.push_back(2);
    list2.push_back(3);
    list2.remove_after(1);
    list2.remove_before(3);

    let path = "test_dll.bin";
    list2.save_to_file(path).unwrap();
    let mut loaded = DoublyLinkedList::new();
    loaded.load_from_file(path).unwrap();
    std::fs::remove_file(path).ok();
}

#[test]
fn test_dll_empty_ops() {
    let mut list = DoublyLinkedList::new();
    list.pop_front();
    list.pop_back();
    list.remove_after(10);
    list.remove_before(10);
}

#[test]
fn test_dll_deep_edges() {
    let mut list = DoublyLinkedList::new();

    list.insert_at(0, 100);
    assert_eq!(list.get_front(), 100);
    list.insert_at(1, 200);
    assert_eq!(list.get_back(), 200);

    let mut empty = DoublyLinkedList::new();
    empty.pop_back();
    empty.pop_front();
    
    let res = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
        list.insert_at(5, 999);
    }));
    assert!(res.is_err());

    let res = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
        list.remove_at(5);
    }));
    assert!(res.is_err());

    list.remove_at(1); 
    assert_eq!(list.get_back(), 100);
    list.remove_at(0); 
    assert_eq!(list.size(), 0);

    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    
    list.remove_after(10); 
    assert_eq!(list.size(), 2); 
    assert!(list.find(10));
    assert!(!list.find(20));
    assert!(list.find(30));

    list.remove_before(30);
    assert_eq!(list.size(), 1); 
    assert!(!list.find(10));
    assert!(list.find(30));
}

#[test]
fn test_dll_insert_before_after() {
        let mut list = DoublyLinkedList::new();
    
    list.insert_after(999, 1);
    list.insert_before(999, 1);
    assert_eq!(list.size(), 0);

    list.push_back(10);
    list.insert_before(10, 5);  
    list.insert_after(10, 20); 
    assert_eq!(list.size(), 3);
    assert_eq!(list.get_front(), 5);
    assert_eq!(list.get_back(), 20);

    list.insert_after(10, 15); 
    list.insert_before(20, 18); 
    assert_eq!(list.size(), 5);
    
    assert_eq!(list.get_front(), 5);
    list.pop_front();
    assert_eq!(list.get_front(), 10);
    list.pop_front();
    assert_eq!(list.get_front(), 15);

    list.insert_after(999, 1);
    list.insert_before(999, 1);
    assert_eq!(list.size(), 3);
}

#[test]
fn test_dll_binary_serialization() {
    let path = "test_dll.bin";
    let mut list = DoublyLinkedList::new();
    list.push_back(100);
    list.push_back(200);
    
    list.save_binary(path).unwrap();
    let mut loaded = DoublyLinkedList::new();
    loaded.load_binary(path).unwrap();
    
    assert_eq!(loaded.size(), 2);
    assert_eq!(loaded.get_front(), 100);
    assert_eq!(loaded.get_back(), 200);
    
    std::fs::remove_file(path).ok();
}

// QUEUE
#[test]
fn test_queue_full_coverage() {
    let mut q = Queue::new();
    assert!(q.empty());
    
    q.push(1);
    q.push(2);
    assert_eq!(q.size(), 2);
    assert_eq!(q.peek(), 1);
    
    q.pop();
    q.pop();
    q.pop();
    assert!(q.empty());
    q.print();
}

#[test]
#[should_panic(expected = "Queue is empty")]
fn test_queue_peek_panic() { Queue::new().peek(); }

#[test]
fn test_queue_binary_serialization() {
    let path = "test_queue.bin";
    let mut q = Queue::new();
    q.push(1);
    q.push(2);
    q.push(3);
    
    q.save_binary(path).unwrap();
    let mut loaded = Queue::new();
    loaded.load_binary(path).unwrap();
    
    assert_eq!(loaded.size(), 3);
    assert_eq!(loaded.peek(), 1);
    
    std::fs::remove_file(path).ok();
}

#[test]
fn test_queue_binary_serialization_full() {
    let path = "test_q_bin.bin";
    let mut q = Queue::new();
    
    q.save_binary(path).unwrap();
    let mut loaded = Queue::new();
    loaded.load_binary(path).unwrap();
    assert!(loaded.empty());

    q.push(1);
    q.push(2);
    q.save_binary(path).unwrap();
    let mut loaded2 = Queue::new();
    loaded2.load_binary(path).unwrap();
    
    assert_eq!(loaded2.size(), 2);
    assert_eq!(loaded2.peek(), 1);
    
    std::fs::write(path, [0xFF; 8]).unwrap(); 
    let mut loaded3 = Queue::new();
    let _ = loaded3.load_binary(path);
    
    std::fs::remove_file(path).ok();
}

#[test]
fn test_queue_text_serialization() {
    let path = "test_q_text.txt";
    let mut q = Queue::new();
    q.push(10);
    q.push(20);
    
    q.save_to_file(path).unwrap();
    
    let mut loaded = Queue::new();
    loaded.load_from_file(path).unwrap();
    
    assert_eq!(loaded.size(), 2);
    assert_eq!(loaded.peek(), 10);
    
    std::fs::remove_file(path).ok();
}

// STACK
#[test]
fn test_stack_full_coverage() {
    let mut s = Stack::new();
    assert!(s.empty());

    s.push(10);
    s.push(20);
    assert_eq!(s.peek(), 20);

    s.pop();
    s.pop();
    s.pop();
    assert!(s.empty());
    s.print();

    s.push(10);
    let path = "test_stack.bin";
    s.save_to_file(path).unwrap();
    let mut loaded = Stack::new();
    loaded.load_from_file(path).unwrap();
    std::fs::remove_file(path).ok();
}

#[test]
#[should_panic(expected = "Stack is empty")]
fn test_stack_peek_panic() { Stack::new().peek(); }

#[test]
fn test_stack_binary_serialization() {
    let path = "test_stack_bin.bin"; 
    let mut s = Stack::new();
    s.push(10);
    s.push(20);
    
    s.save_binary(path).unwrap();
    
    let mut loaded = Stack::new();
    loaded.load_binary(path).unwrap();
    
    assert_eq!(loaded.size(), 2, "Размер должен быть 2");
    assert_eq!(loaded.peek(), 20, "Вершина должна быть 20");
    
    std::fs::remove_file(path).ok();
}

// HASH TABLE
#[test]
fn test_hash_table_full_coverage() {
    let mut ht = HashTable::new();
    ht.insert_linear(10);
    ht.insert_linear(21);
    ht.insert_linear(10);
    assert!(ht.find_linear(10));
    assert!(!ht.find_linear(99));

    let mut ht2 = HashTable::new();
    ht2.insert_double(10);
    ht2.insert_double(21);
    ht2.insert_double(10);
    assert!(ht2.find_double(10));
    assert!(!ht2.find_double(99));
    
    ht.print();
    ht2.print();

    let path = "test_hash.bin";
    ht.save_to_file(path).unwrap();
    let mut loaded = HashTable::new();
    loaded.load_from_file(path).unwrap();
    std::fs::remove_file(path).ok();
}

#[test]
#[should_panic(expected = "Hash table is full")]
fn test_hash_linear_overflow() {
    let mut ht = HashTable::new();
    for i in 0..11 { ht.insert_linear(i); }
    ht.insert_linear(99);
}

#[test]
#[should_panic(expected = "Hash table is full")]
fn test_hash_double_overflow() {
    let mut ht = HashTable::new();
    for i in 0..11 { ht.insert_double(i); }
    ht.insert_double(99);
}

#[test]
fn test_hash_binary_serialization() {
    let path = "test_hash.bin";
    let mut ht = HashTable::new();
    ht.insert_linear(10);
    ht.insert_linear(21);
    
    ht.save_binary(path).unwrap();
    let mut loaded = HashTable::new();
    loaded.load_binary(path).unwrap();
    
    assert!(loaded.find_linear(10));
    assert!(loaded.find_linear(21));
    
    std::fs::remove_file(path).ok();
}

// TREE 
#[test]
fn test_tree_full_coverage() {
    let mut tree = CompleteBinaryTree::new();
    assert!(!tree.find(1));
    tree.print();

    tree.insert(1);
    tree.insert(2);
    tree.insert(3);
    assert!(tree.find(2));
    assert!(tree.is_complete());
    assert_eq!(tree.size(), 3);
    tree.print();

    let path = "test_tree.bin";
    tree.save_to_file(path).unwrap();
    let mut loaded = CompleteBinaryTree::new();
    loaded.load_from_file(path).unwrap();
    std::fs::remove_file(path).ok();
}

#[test]
#[should_panic(expected = "Tree is full")]
fn test_tree_overflow() {
    let mut tree = CompleteBinaryTree::new();
    for i in 0..100 { tree.insert(i); }
    tree.insert(999);
}

#[test]
fn test_tree_binary_serialization() {
    let path = "test_tree_bin.bin"; 
    let mut tree = CompleteBinaryTree::new();
    tree.insert(1);
    tree.insert(2);
    tree.insert(3);
    
    tree.save_binary(path).unwrap();
    
    let mut loaded = CompleteBinaryTree::new();
    loaded.load_binary(path).unwrap();
    
    assert_eq!(loaded.size(), 3, "Размер должен быть 3");
    assert!(loaded.find(2));
    
    std::fs::remove_file(path).ok();
}