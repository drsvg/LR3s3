use std::fs::File;
use std::io::{self, Write, Read};

pub struct Array {
    data: [i32; 100],
    length: usize,
}

impl Array {
    pub fn new() -> Self {
        Array { data: [0; 100], length: 0 }
    }

    pub fn push_back(&mut self, value: i32) {
        if self.length >= 100 {
            panic!("Array is full");
        }
        self.data[self.length] = value;
        self.length += 1;
    }

    pub fn insert_at(&mut self, index: usize, value: i32) {
        if index > self.length {
            panic!("Index out of range");
        }
        if self.length >= 100 {
            panic!("Array is full");
        }
        for i in (index..self.length).rev() {
            self.data[i + 1] = self.data[i];
        }
        self.data[index] = value;
        self.length += 1;
    }

    pub fn get(&self, index: usize) -> i32 {
        if index >= self.length {
            panic!("Index out of range");
        }
        self.data[index]
    }

    pub fn remove_at(&mut self, index: usize) {
        if index >= self.length {
            panic!("Index out of range");
        }
        for i in index..(self.length - 1) {
            self.data[i] = self.data[i + 1];
        }
        self.length -= 1;
    }

    pub fn set(&mut self, index: usize, value: i32) {
        if index >= self.length {
            panic!("Index out of range");
        }
        self.data[index] = value;
    }

    pub fn size(&self) -> usize {
        self.length
    }

    pub fn print(&self) {
        print!("[ ");
        for i in 0..self.length {
            print!("{} ", self.data[i]);
        }
        println!("]");
    }

    pub fn save_to_file(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        writeln!(file, "{}", self.length)?;
        for i in 0..self.length {
            writeln!(file, "{}", self.data[i])?;
        }
        Ok(())
    }

    pub fn load_from_file(&mut self, path: &str) -> io::Result<()> {
        let mut file = File::open(path)?;
        let mut content = String::new();
        file.read_to_string(&mut content)?;
        
        self.length = 0;
        let mut lines = content.lines();
        if let Some(len_str) = lines.next() {
            let len: usize = len_str.trim().parse().unwrap_or(0);
            for i in 0..len {
                if let Some(val_str) = lines.next() {
                    if let Ok(val) = val_str.trim().parse::<i32>() {
                        self.data[i] = val;
                        self.length += 1;
                    }
                }
            }
        }
        Ok(())
    }

    pub fn save_binary(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        file.write_all(&self.length.to_le_bytes())?;
        for i in 0..self.length {
            file.write_all(&self.data[i].to_le_bytes())?;
        }
        Ok(())
    }

    pub fn load_binary(&mut self, path: &str) -> io::Result<()> {
        let mut file = File::open(path)?;
        
        let mut len_buf = [0u8; 8];
        if file.read_exact(&mut len_buf).is_err() { 
            return Ok(()); 
        }
        let len = usize::from_le_bytes(len_buf);
        
        if len > 100 {
            return Err(io::Error::new(io::ErrorKind::InvalidData, "Too big"));
        }

        self.length = 0;
        for i in 0..len {
            let mut data_buf = [0u8; 4];
            if file.read_exact(&mut data_buf).is_err() { 
                break; 
            }
            self.data[i] = i32::from_le_bytes(data_buf);
            self.length += 1;
        }
        Ok(())
    }
}