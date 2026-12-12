use std::fs::File;
use std::io::{self, Write, Read};
use std::collections::VecDeque;

struct Node {
    data: i32,
    left: Option<Box<Node>>,
    right: Option<Box<Node>>,
}

pub struct CompleteBinaryTree {
    root: Option<Box<Node>>,
    count: usize,
    max_nodes: usize,
}

impl CompleteBinaryTree {
    pub fn new() -> Self {
        CompleteBinaryTree { root: None, count: 0, max_nodes: 100 }
    }

    pub fn insert(&mut self, value: i32) {
        if self.count >= self.max_nodes {
            panic!("Tree is full");
        }
        
        self.count += 1;
        
        if self.root.is_none() {
            self.root = Some(Box::new(Node { data: value, left: None, right: None }));
            return;
        }
        
        Self::insert_rec(self.root.as_mut().unwrap(), value, 1, self.count);
    }

    fn insert_rec(node: &mut Node, value: i32, index: usize, total_nodes: usize) {
        if node.left.is_none() {
            if 2 * index <= total_nodes {
                node.left = Some(Box::new(Node { data: value, left: None, right: None }));
            }
            return;
        }
        if node.right.is_none() {
            if 2 * index + 1 <= total_nodes {
                node.right = Some(Box::new(Node { data: value, left: None, right: None }));
            }
            return;
        }
        if 2 * index <= total_nodes {
            Self::insert_rec(node.left.as_mut().unwrap(), value, 2 * index, total_nodes);
        } else {
            Self::insert_rec(node.right.as_mut().unwrap(), value, 2 * index + 1, total_nodes);
        }
    }

    pub fn find(&self, value: i32) -> bool {
        Self::find_rec(self.root.as_ref(), value)
    }

    fn find_rec(node: Option<&Box<Node>>, value: i32) -> bool {
        if let Some(n) = node {
            if n.data == value { return true; }
            return Self::find_rec(n.left.as_ref(), value) || Self::find_rec(n.right.as_ref(), value);
        }
        false
    }

    pub fn is_complete(&self) -> bool {
        Self::is_complete_rec(self.root.as_ref(), 1, self.count)
    }

    fn is_complete_rec(node: Option<&Box<Node>>, index: usize, total_nodes: usize) -> bool {
        if let Some(n) = node {
            if index > total_nodes { return false; }
            return Self::is_complete_rec(n.left.as_ref(), 2 * index, total_nodes) &&
                   Self::is_complete_rec(n.right.as_ref(), 2 * index + 1, total_nodes);
        }
        true
    }

    pub fn size(&self) -> usize {
        self.count
    }

    pub fn print(&self) {
        print!("[ ");
        Self::print_rec(self.root.as_ref());
        println!("]");
    }

    fn print_rec(node: Option<&Box<Node>>) {
        if let Some(n) = node {
            print!("{} ", n.data);
            Self::print_rec(n.left.as_ref());
            Self::print_rec(n.right.as_ref());
        }
    }

    pub fn save_to_file(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        writeln!(file, "{}", self.count)?;
        
        if let Some(ref root) = self.root {
            let mut queue = VecDeque::new();
            queue.push_back(root);
            
            while let Some(node) = queue.pop_front() {
                writeln!(file, "{}", node.data)?;
                if let Some(ref left) = node.left { queue.push_back(left); }
                if let Some(ref right) = node.right { queue.push_back(right); }
            }
        }
        Ok(())
    }

    pub fn load_from_file(&mut self, path: &str) -> io::Result<()> {
        let mut file = File::open(path)?;
        let mut content = String::new();
        file.read_to_string(&mut content)?;
        
        self.root = None;
        self.count = 0;
        
        let mut lines = content.lines();
        if let Some(count_str) = lines.next() {
            let count: usize = count_str.trim().parse().unwrap_or(0);
            for _ in 0..count {
                if let Some(val_str) = lines.next() {
                    if let Ok(val) = val_str.trim().parse::<i32>() {
                        self.insert(val); 
                    }
                }
            }
        }
        Ok(())
    }

    pub fn save_binary(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        file.write_all(&self.count.to_le_bytes())?;
        
        if let Some(ref root) = self.root {
            let mut queue = VecDeque::new();
            queue.push_back(root);
            
            while let Some(node) = queue.pop_front() {
                file.write_all(&node.data.to_le_bytes())?;
                if let Some(ref left) = node.left { queue.push_back(left); }
                if let Some(ref right) = node.right { queue.push_back(right); }
            }
        }
        Ok(())
    }

    pub fn load_binary(&mut self, path: &str) -> io::Result<()> {
        let mut file = File::open(path)?;
        let mut count_buf = [0u8; 8];
        if file.read_exact(&mut count_buf).is_err() { return Ok(()); }
        let count = usize::from_le_bytes(count_buf);
        
        self.root = None;
        self.count = 0;
        
        for _ in 0..count {
            let mut data_buf = [0u8; 4];
            if file.read_exact(&mut data_buf).is_err() { break; }
            self.insert(i32::from_le_bytes(data_buf));
        }
        Ok(())
    }
}