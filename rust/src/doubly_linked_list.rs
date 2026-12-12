use std::rc::Rc;
use std::cell::RefCell;
use std::fs::File;
use std::io::{self, Write, Read};

type Link = Option<Rc<RefCell<Node>>>;

pub struct Node {
    pub data: i32,
    pub prev: Option<std::rc::Weak<RefCell<Node>>>,
    pub next: Link,
}

pub struct DoublyLinkedList {
    head: Link,
    tail: Link,
    count: usize,
}

impl DoublyLinkedList {
    pub fn new() -> Self {
        DoublyLinkedList { head: None, tail: None, count: 0 }
    }

    pub fn push_front(&mut self, value: i32) {
        let new_node = Rc::new(RefCell::new(Node { data: value, prev: None, next: self.head.clone() }));
        if let Some(old_head) = self.head.take() {
            old_head.borrow_mut().prev = Some(Rc::downgrade(&new_node));
        } else {
            self.tail = Some(new_node.clone());
        }
        self.head = Some(new_node);
        self.count += 1;
    }

    pub fn push_back(&mut self, value: i32) {
        let new_node = Rc::new(RefCell::new(Node { data: value, prev: self.tail.as_ref().map(Rc::downgrade), next: None }));
        if let Some(old_tail) = self.tail.take() {
            old_tail.borrow_mut().next = Some(new_node.clone());
        } else {
            self.head = Some(new_node.clone());
        }
        self.tail = Some(new_node);
        self.count += 1;
    }

    pub fn pop_front(&mut self) {
        if let Some(old_head) = self.head.take() {
            if let Some(next) = old_head.borrow_mut().next.take() {
                next.borrow_mut().prev = None;
                self.head = Some(next);
            } else {
                self.tail = None;
            }
            self.count -= 1;
        }
    }

    pub fn pop_back(&mut self) {
        if let Some(old_tail) = self.tail.take() {
            if let Some(prev_weak) = old_tail.borrow_mut().prev.take() {
                if let Some(prev) = prev_weak.upgrade() {
                    prev.borrow_mut().next = None;
                    self.tail = Some(prev);
                }
            } else {
                self.head = None;
            }
            self.count -= 1;
        }
    }

    pub fn insert_at(&mut self, index: usize, value: i32) {
        if index > self.count { panic!("Index out of range"); }
        if index == 0 { self.push_front(value); return; }
        if index == self.count { self.push_back(value); return; }
        
        let mut cur = self.head.clone();
        for _ in 0..index {
            cur = cur.unwrap().borrow().next.clone();
        }
        let next_node = cur.unwrap();
        let prev_node = next_node.borrow().prev.as_ref().unwrap().upgrade().unwrap();
        
        let new_node = Rc::new(RefCell::new(Node { 
            data: value, 
            prev: Some(Rc::downgrade(&prev_node)), 
            next: Some(next_node.clone()) 
        }));
        
        prev_node.borrow_mut().next = Some(new_node.clone());
        next_node.borrow_mut().prev = Some(Rc::downgrade(&new_node));
        self.count += 1;
    }

    pub fn remove_at(&mut self, index: usize) {
        if index >= self.count { panic!("Index out of range"); }
        if index == 0 { self.pop_front(); return; }
        if index == self.count - 1 { self.pop_back(); return; }

        let mut cur = self.head.clone();
        for _ in 0..index {
            cur = cur.unwrap().borrow().next.clone();
        }
        let node_to_remove = cur.unwrap();
        let prev = node_to_remove.borrow().prev.as_ref().unwrap().upgrade().unwrap();
        let next = node_to_remove.borrow().next.clone().unwrap();

        prev.borrow_mut().next = Some(next.clone());
        next.borrow_mut().prev = Some(Rc::downgrade(&prev));
        self.count -= 1;
    }

    pub fn find(&self, value: i32) -> bool {
        let mut cur = self.head.clone();
        while let Some(node) = cur {
            if node.borrow().data == value { return true; }
            cur = node.borrow().next.clone();
        }
        false
    }

    pub fn get_front(&self) -> i32 {
        self.head.as_ref().expect("List is empty").borrow().data
    }

    pub fn get_back(&self) -> i32 {
        self.tail.as_ref().expect("List is empty").borrow().data
    }

    pub fn clear(&mut self) {
        self.head = None;
        self.tail = None;
        self.count = 0;
    }

    pub fn size(&self) -> usize { self.count }

    pub fn print(&self) {
        print!("[ ");
        let mut cur = self.head.clone();
        while let Some(node) = cur {
            print!("{} ", node.borrow().data);
            cur = node.borrow().next.clone();
        }
        println!("]");
    }

    pub fn save_to_file(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        writeln!(file, "{}", self.count)?;
        let mut cur = self.head.clone();
        while let Some(node) = cur {
            writeln!(file, "{}", node.borrow().data)?;
            cur = node.borrow().next.clone();
        }
        Ok(())
    }

    pub fn load_from_file(&mut self, path: &str) -> io::Result<()> {
        let mut file = File::open(path)?;
        let mut content = String::new();
        file.read_to_string(&mut content)?;
        
        self.clear();
        let mut lines = content.lines();
        if let Some(count_str) = lines.next() {
            let count: usize = count_str.trim().parse().unwrap_or(0);
            for _ in 0..count {
                if let Some(val_str) = lines.next() {
                    if let Ok(val) = val_str.trim().parse::<i32>() {
                        self.push_back(val);
                    }
                }
            }
        }
        Ok(())
    }

    pub fn save_binary(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        
        file.write_all(&self.count.to_le_bytes())?;
        
        let mut cur = self.head.clone();
        while let Some(node) = cur {
            let data = node.borrow().data;
            file.write_all(&data.to_le_bytes())?;
            cur = node.borrow().next.clone();
        }
        
        Ok(())
    }

    pub fn load_binary(&mut self, path: &str) -> io::Result<()> {
        let mut file = File::open(path)?;
        
        let mut count_buf = [0u8; 8];
        if file.read_exact(&mut count_buf).is_err() { return Ok(()); }
        let count = usize::from_le_bytes(count_buf);
        
        self.clear();
        
        for _ in 0..count {
            let mut data_buf = [0u8; 4];
            if file.read_exact(&mut data_buf).is_err() { break; }
            let data = i32::from_le_bytes(data_buf);
            self.push_back(data);
        }
        
        Ok(())
    }

    pub fn remove_after(&mut self, target: i32) {
        let mut cur = self.head.clone();
        while let Some(node_rc) = cur {
            if node_rc.borrow().data == target {
                let next_node = node_rc.borrow().next.clone();
                if let Some(next_node) = next_node {
                    let next_next = next_node.borrow().next.clone();
                    
                    node_rc.borrow_mut().next = next_next.clone();
                    
                    if let Some(nn) = next_next {
                        nn.borrow_mut().prev = Some(Rc::downgrade(&node_rc));
                    } else {
                        self.tail = Some(node_rc.clone());
                    }
                    self.count -= 1;
                }
                return;
            }
            let next = node_rc.borrow().next.clone();
            cur = next;
        }
    }

    pub fn remove_before(&mut self, target: i32) {
        let mut cur = self.head.clone();
        while let Some(node_rc) = cur {
            if node_rc.borrow().data == target {
                let prev_weak = node_rc.borrow().prev.clone();
                
                if let Some(prev_weak) = prev_weak {
                    if let Some(prev_rc) = prev_weak.upgrade() {
                        let prev_prev_weak = prev_rc.borrow().prev.clone();
                        
                        if let Some(pp_weak) = prev_prev_weak {
                            if let Some(pp_rc) = pp_weak.upgrade() {
                                pp_rc.borrow_mut().next = Some(node_rc.clone());
                                node_rc.borrow_mut().prev = Some(Rc::downgrade(&pp_rc));
                            }
                        } else {
                            self.head = Some(node_rc.clone());
                            node_rc.borrow_mut().prev = None;
                        }
                        self.count -= 1;
                    }
                }
                return;
            }
            let next = node_rc.borrow().next.clone();
            cur = next;
        }
    }

    pub fn insert_after(&mut self, target: i32, value: i32) {
        let mut cur = self.head.clone();
        while let Some(node_rc) = cur {
            if node_rc.borrow().data == target {
                let new_node = Rc::new(RefCell::new(Node {
                    data: value,
                    prev: Some(Rc::downgrade(&node_rc)),
                    next: node_rc.borrow().next.clone(),
                }));

                let old_next = node_rc.borrow_mut().next.replace(new_node.clone());

                if let Some(old_next_rc) = old_next {
                    old_next_rc.borrow_mut().prev = Some(Rc::downgrade(&new_node));
                } else {
                    self.tail = Some(new_node);
                }
                self.count += 1;
                return;
            }
            let next = node_rc.borrow().next.clone();
            cur = next;
        }
    }

    pub fn insert_before(&mut self, target: i32, value: i32) {
        let mut cur = self.head.clone();
        while let Some(node_rc) = cur {
            if node_rc.borrow().data == target {
                if node_rc.borrow().prev.is_none() {
                    self.push_front(value);
                    return;
                }

                let prev_weak = node_rc.borrow().prev.clone().unwrap();
                let prev_rc = prev_weak.upgrade().unwrap();

                let new_node = Rc::new(RefCell::new(Node {
                    data: value,
                    prev: Some(Rc::downgrade(&prev_rc)),
                    next: Some(node_rc.clone()),
                }));

                prev_rc.borrow_mut().next = Some(new_node.clone());
                node_rc.borrow_mut().prev = Some(Rc::downgrade(&new_node));

                self.count += 1;
                return;
            }
            let next = node_rc.borrow().next.clone();
            cur = next;
        }
    }
}