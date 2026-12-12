use std::fs::File;
use std::io::{self, Write, Read};

pub struct Node {
    pub data: i32,
    pub next: Option<Box<Node>>,
}

pub struct SinglyLinkedList {
    head: Option<Box<Node>>,
    count: usize,
}

impl SinglyLinkedList {
    pub fn new() -> Self {
        SinglyLinkedList { head: None, count: 0 }
    }

    pub fn push_front(&mut self, value: i32) {
        let new_node = Box::new(Node { data: value, next: self.head.take() });
        self.head = Some(new_node);
        self.count += 1;
    }

    pub fn push_back(&mut self, value: i32) {
        let new_node = Box::new(Node { data: value, next: None });
        let mut cur = &mut self.head;
        while let Some(ref mut node) = *cur {
            cur = &mut node.next;
        }
        *cur = Some(new_node);
        self.count += 1;
    }

    pub fn pop_front(&mut self) {
        if let Some(old_head) = self.head.take() {
            self.head = old_head.next;
            self.count -= 1;
        }
    }

    pub fn pop_back(&mut self) {
        if self.head.is_none() { return; }
        if self.head.as_ref().unwrap().next.is_none() {
            self.head = None;
            self.count -= 1;
            return;
        }
        let mut cur = self.head.as_mut().unwrap();
        while cur.next.as_ref().unwrap().next.is_some() {
            cur = cur.next.as_mut().unwrap();
        }
        cur.next = None;
        self.count -= 1;
    }

    pub fn remove_by_value(&mut self, value: i32) {
        if self.head.is_none() { return; }
        if self.head.as_ref().unwrap().data == value {
            self.pop_front();
            return;
        }
        let mut cur = self.head.as_mut().unwrap();
        while cur.next.is_some() {
            if cur.next.as_ref().unwrap().data == value {
                let next_node = cur.next.take();
                cur.next = next_node.unwrap().next;
                self.count -= 1;
                return;
            }
            cur = cur.next.as_mut().unwrap();
        }
    }

    pub fn insert_at(&mut self, index: usize, value: i32) {
        if index > self.count { panic!("Index out of range"); }
        if index == 0 {
            self.push_front(value);
            return;
        }
        if index == self.count {
            self.push_back(value);
            return;
        }
        let mut cur = self.head.as_mut().unwrap();
        for _ in 0..(index - 1) {
            cur = cur.next.as_mut().unwrap();
        }
        let new_node = Box::new(Node { data: value, next: cur.next.take() });
        cur.next = Some(new_node);
        self.count += 1;
    }

    pub fn remove_at(&mut self, index: usize) {
        if index >= self.count { panic!("Index out of range"); }
        if index == 0 {
            self.pop_front();
            return;
        }
        let mut cur = self.head.as_mut().unwrap();
        for _ in 0..(index - 1) {
            cur = cur.next.as_mut().unwrap();
        }
        let next_node = cur.next.take();
        cur.next = next_node.unwrap().next;
        self.count -= 1;
    }

    pub fn get_front(&self) -> i32 {
        self.head.as_ref().expect("List is empty").data
    }

    pub fn get_back(&self) -> i32 {
        let mut cur = self.head.as_ref().expect("List is empty");
        while let Some(ref next) = cur.next {
            cur = next;
        }
        cur.data
    }

    pub fn clear(&mut self) {
        self.head = None;
        self.count = 0;
    }

    pub fn find(&self, value: i32) -> bool {
        let mut cur = self.head.as_ref();
        while let Some(node) = cur {
            if node.data == value { return true; }
            cur = node.next.as_ref();
        }
        false
    }

    pub fn size(&self) -> usize { self.count }

    pub fn print(&self) {
        print!("[ ");
        let mut cur = self.head.as_ref();
        while let Some(node) = cur {
            print!("{} ", node.data);
            cur = node.next.as_ref();
        }
        println!("]");
    }

    pub fn save_to_file(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        writeln!(file, "{}", self.count)?;
        let mut cur = self.head.as_ref();
        while let Some(node) = cur {
            writeln!(file, "{}", node.data)?;
            cur = node.next.as_ref();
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

    pub fn remove_after(&mut self, target: i32) {
        if self.head.is_none() { return; }
        
        let mut cur = self.head.as_mut();
        while let Some(node) = cur {
            if node.data == target {
                if let Some(mut next_node) = node.next.take() {
                    node.next = next_node.next.take(); 
                    self.count -= 1;
                }
                return;
            }
            cur = node.next.as_mut();
        }
    }

    pub fn remove_before(&mut self, target: i32) {
        if self.head.is_none() { return; }
        
        if self.head.as_ref().unwrap().data == target {
            return;
        }
        
        if let Some(next) = self.head.as_ref().unwrap().next.as_ref() {
            if next.data == target {
                self.pop_front();
                return;
            }
        }

        let mut cur = self.head.as_mut().unwrap();
        while let Some(next) = cur.next.as_mut() {
            if let Some(next_next) = next.next.as_ref() {
                if next_next.data == target {
                    let to_delete = cur.next.take();
                    cur.next = to_delete.unwrap().next; 
                    self.count -= 1;
                    return;
                }
            }
            cur = cur.next.as_mut().unwrap();
        }
    }

    pub fn insert_after(&mut self, target: i32, value: i32) {
        let mut cur = self.head.as_mut();
        while let Some(node) = cur {
            if node.data == target {
                let new_node = Box::new(Node { 
                    data: value, 
                    next: node.next.take() 
                });
                node.next = Some(new_node);
                self.count += 1;
                return;
            }
            cur = node.next.as_mut();
        }
    }

    pub fn insert_before(&mut self, target: i32, value: i32) {
        if self.head.is_none() { return; }

        if self.head.as_ref().unwrap().data == target {
            self.push_front(value);
            return;
        }

        let mut cur = self.head.as_mut().unwrap();
        while let Some(next_node) = cur.next.as_mut() {
            if next_node.data == target {
                let new_node = Box::new(Node { 
                    data: value, 
                    next: cur.next.take() 
                });
                cur.next = Some(new_node);
                self.count += 1;
                return;
            }
            cur = cur.next.as_mut().unwrap();
        }
    }

    pub fn save_binary(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        file.write_all(&self.count.to_le_bytes())?;
        
        let mut cur = self.head.as_ref();
        while let Some(node) = cur {
            file.write_all(&node.data.to_le_bytes())?;
            cur = node.next.as_ref();
        }
        Ok(())
    }

    pub fn load_binary(&mut self, path: &str) -> io::Result<()> {
        let mut file = File::open(path)?;
        
        let mut count_buf = [0u8; 8];
        if file.read_exact(&mut count_buf).is_err() { return Ok(()); }
        let count = usize::from_le_bytes(count_buf);
        
        if count > 1000000 { return Err(io::Error::new(io::ErrorKind::InvalidData, "Too big")); }

        self.clear();
        for _ in 0..count {
            let mut data_buf = [0u8; 4];
            if file.read_exact(&mut data_buf).is_err() { break; }
            self.push_back(i32::from_le_bytes(data_buf));
        }
        Ok(())
    }
}