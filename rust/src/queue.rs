use std::collections::VecDeque;
use std::fs::File;
use std::io::{self, Write, Read};

pub struct Queue {
    data: VecDeque<i32>,
}

impl Queue {
    pub fn new() -> Self {
        Queue { data: VecDeque::new() }
    }

    pub fn push(&mut self, value: i32) {
        self.data.push_back(value);
    }

    pub fn pop(&mut self) {
        self.data.pop_front();
    }

    pub fn peek(&self) -> i32 {
        *self.data.front().expect("Queue is empty")
    }

    pub fn empty(&self) -> bool {
        self.data.is_empty()
    }

    pub fn size(&self) -> usize {
        self.data.len()
    }

    pub fn print(&self) {
        print!("[ ");
        for &val in &self.data {
            print!("{} ", val);
        }
        println!("]");
    }

    pub fn save_to_file(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        writeln!(file, "{}", self.data.len())?;
        for &val in &self.data {
            writeln!(file, "{}", val)?;
        }
        Ok(())
    }

    pub fn load_from_file(&mut self, path: &str) -> io::Result<()> {
        let mut file = File::open(path)?;
        let mut content = String::new();
        file.read_to_string(&mut content)?;
        
        self.data.clear();
        let mut lines = content.lines();
        if let Some(len_str) = lines.next() {
            let len: usize = len_str.trim().parse().unwrap_or(0);
            for _ in 0..len {
                if let Some(val_str) = lines.next() {
                    if let Ok(val) = val_str.trim().parse::<i32>() {
                        self.data.push_back(val);
                    }
                }
            }
        }
        Ok(())
    }

    pub fn save_binary(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        file.write_all(&self.data.len().to_le_bytes())?;
        for &val in &self.data {
            file.write_all(&val.to_le_bytes())?;
        }
        Ok(())
    }

    pub fn load_binary(&mut self, path: &str) -> io::Result<()> {
        let mut file = File::open(path)?;
        let mut len_buf = [0u8; 8];
        if file.read_exact(&mut len_buf).is_err() { return Ok(()); }
        let len = usize::from_le_bytes(len_buf);
        
        self.data.clear();
        for _ in 0..len {
            let mut data_buf = [0u8; 4];
            if file.read_exact(&mut data_buf).is_err() { break; }
            self.data.push_back(i32::from_le_bytes(data_buf));
        }
        Ok(())
    }
}