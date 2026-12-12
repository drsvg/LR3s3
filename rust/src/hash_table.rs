use std::fs::File;
use std::io::{self, Write, Read};

const TABLE_SIZE: usize = 11;

#[derive(Clone, Copy)]
struct Entry {
    key: i32,
    occupied: bool,
}

pub struct HashTable {
    table: [Entry; TABLE_SIZE],
}

impl HashTable {
    pub fn new() -> Self {
        HashTable { table: [Entry { key: 0, occupied: false }; TABLE_SIZE] }
    }

    fn hash1(&self, key: i32) -> usize {
        ((key % TABLE_SIZE as i32 + TABLE_SIZE as i32) % TABLE_SIZE as i32) as usize
    }

    fn hash2(&self, key: i32) -> usize {
        (1 + ((key % (TABLE_SIZE as i32 - 1) + (TABLE_SIZE as i32 - 1)) % (TABLE_SIZE as i32 - 1))) as usize
    }

    pub fn insert_linear(&mut self, key: i32) {
        let idx = self.hash1(key);
        for i in 0..TABLE_SIZE {
            let pos = (idx + i) % TABLE_SIZE;
            if !self.table[pos].occupied {
                self.table[pos].key = key;
                self.table[pos].occupied = true;
                return;
            }
            if self.table[pos].key == key { return; }
        }
        panic!("Hash table is full");
    }

    pub fn insert_double(&mut self, key: i32) {
        let h1 = self.hash1(key);
        let h2 = self.hash2(key);
        for i in 0..TABLE_SIZE {
            let pos = (h1 + i * h2) % TABLE_SIZE;
            if !self.table[pos].occupied {
                self.table[pos].key = key;
                self.table[pos].occupied = true;
                return;
            }
            if self.table[pos].key == key { return; }
        }
        panic!("Hash table is full");
    }

    pub fn find_linear(&self, key: i32) -> bool {
        let idx = self.hash1(key);
        for i in 0..TABLE_SIZE {
            let pos = (idx + i) % TABLE_SIZE;
            if !self.table[pos].occupied { return false; }
            if self.table[pos].key == key { return true; }
        }
        false
    }

    pub fn find_double(&self, key: i32) -> bool {
        let h1 = self.hash1(key);
        let h2 = self.hash2(key);
        for i in 0..TABLE_SIZE {
            let pos = (h1 + i * h2) % TABLE_SIZE;
            if !self.table[pos].occupied { return false; }
            if self.table[pos].key == key { return true; }
        }
        false
    }

    pub fn print(&self) {
        for i in 0..TABLE_SIZE {
            print!("{}: ", i);
            if self.table[i].occupied {
                println!("{}", self.table[i].key);
            } else {
                println!("empty");
            }
        }
    }

    pub fn save_to_file(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        let occupied_count = self.table.iter().filter(|e| e.occupied).count();
        writeln!(file, "{}", occupied_count)?;
        
        for (i, entry) in self.table.iter().enumerate() {
            if entry.occupied {
                writeln!(file, "{} {}", i, entry.key)?;
            }
        }
        Ok(())
    }

    pub fn load_from_file(&mut self, path: &str) -> io::Result<()> {
        let mut file = File::open(path)?;
        let mut content = String::new();
        file.read_to_string(&mut content)?;
        
        self.table = [Entry { key: 0, occupied: false }; TABLE_SIZE];
        
        let mut lines = content.lines();
        if let Some(count_str) = lines.next() {
            let count: usize = count_str.trim().parse().unwrap_or(0);
            for _ in 0..count {
                if let Some(line) = lines.next() {
                    let parts: Vec<&str> = line.trim().split_whitespace().collect();
                    if parts.len() == 2 {
                        let idx: usize = parts[0].parse().unwrap_or(0);
                        let key: i32 = parts[1].parse().unwrap_or(0);
                        if idx < TABLE_SIZE {
                            self.table[idx].key = key;
                            self.table[idx].occupied = true;
                        }
                    }
                }
            }
        }
        Ok(())
    }

    pub fn save_binary(&self, path: &str) -> io::Result<()> {
        let mut file = File::create(path)?;
        for i in 0..TABLE_SIZE {
            let occ: u8 = if self.table[i].occupied { 1 } else { 0 };
            file.write_all(&[occ])?;
            
            if self.table[i].occupied {
                file.write_all(&self.table[i].key.to_le_bytes())?;
            }
        }
        Ok(())
    }

    pub fn load_binary(&mut self, path: &str) -> io::Result<()> {
        let mut file = File::open(path)?;
        
        self.table = [Entry { key: 0, occupied: false }; TABLE_SIZE];
        
        for i in 0..TABLE_SIZE {
            let mut occ_buf = [0u8; 1];
            if file.read_exact(&mut occ_buf).is_err() { break; }
            
            if occ_buf[0] == 1 {
                let mut key_buf = [0u8; 4];
                if file.read_exact(&mut key_buf).is_err() { break; }
                
                self.table[i].key = i32::from_le_bytes(key_buf);
                self.table[i].occupied = true;
            }
        }
        Ok(())
    }
}
