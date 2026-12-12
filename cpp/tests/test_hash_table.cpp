#include <gtest/gtest.h>
#include "HashTable.h"

TEST(HashTableTest, InsertLinearAndFind) {
    HashTable h;
    h.insertLinear(10);
    h.insertLinear(21);
    h.insertLinear(32);
    EXPECT_TRUE(h.findLinear(10));
    EXPECT_TRUE(h.findLinear(21));
    EXPECT_TRUE(h.findLinear(32));
    EXPECT_FALSE(h.findLinear(99));
    
    // Поиск элемента, который не влез из-за коллизии, но таблица не пуста
    h.insertLinear(12); 
    EXPECT_FALSE(h.findLinear(13));
}

TEST(HashTableTest, InsertLinearDuplicate) {
    HashTable h;
    h.insertLinear(10);
    h.insertLinear(10); // Покрытие ветки "if (table[pos].key == key) return;"
    EXPECT_TRUE(h.findLinear(10));
}

TEST(HashTableTest, InsertLinearOverflow) {
    HashTable h;
    for (int i = 0; i < 11; ++i) h.insertLinear(i);
    EXPECT_THROW(h.insertLinear(99), std::overflow_error);
}

TEST(HashTableTest, InsertDoubleAndFind) {
    HashTable h;
    h.insertDouble(10);
    h.insertDouble(21);
    h.insertDouble(32);
    EXPECT_TRUE(h.findDouble(10));
    EXPECT_TRUE(h.findDouble(21));
    EXPECT_TRUE(h.findDouble(32));
    EXPECT_FALSE(h.findDouble(99));
    
    // Поиск после заполнения
    h.insertDouble(15);
    EXPECT_FALSE(h.findDouble(16));
}

TEST(HashTableTest, InsertDoubleDuplicate) {
    HashTable h;
    h.insertDouble(10);
    h.insertDouble(10); // Покрытие ветки "if (table[pos].key == key) return;"
    EXPECT_TRUE(h.findDouble(10));
}

TEST(HashTableTest, InsertDoubleOverflow) {
    HashTable h;
    for (int i = 0; i < 11; ++i) h.insertDouble(i);
    EXPECT_THROW(h.insertDouble(99), std::overflow_error);
}

TEST(HashTableTest, FindOnEmpty) {
    HashTable h;
    EXPECT_FALSE(h.findLinear(42));
    EXPECT_FALSE(h.findDouble(42));
}

TEST(HashTableTest, ClearAndPrint) {
    HashTable h;
    h.insertLinear(10);
    h.insertDouble(20);
    h.print();          // покрытие print
    h.clear();
    EXPECT_FALSE(h.findLinear(10));
    EXPECT_FALSE(h.findDouble(20));
    h.print();          // print на пустой таблице
}

TEST(HashTableTest, SerializationRoundTrip) {
    HashTable h;
    h.insertLinear(10);
    h.insertLinear(21);
    h.insertLinear(32);

    std::stringstream ss;
    h.save(ss);

    ss.clear(); 
    ss.seekg(0, std::ios::beg);

    HashTable loaded;
    loaded.load(ss);
    EXPECT_TRUE(loaded.findLinear(10));
    EXPECT_TRUE(loaded.findLinear(21));
    EXPECT_TRUE(loaded.findLinear(32));
    EXPECT_FALSE(loaded.findLinear(99));
}

TEST(HashTableTest, FindLinearExhausted) {
    // Ключ отсутствует, но таблица заполнена так, что цикл проходит до конца
    HashTable h;
    for (int i = 0; i < 11; ++i) h.insertLinear(i);
    EXPECT_FALSE(h.findLinear(99));
}

TEST(HashTableTest, FindDoubleExhausted) {
    HashTable h;
    for (int i = 0; i < 11; ++i) h.insertDouble(i);
    EXPECT_FALSE(h.findDouble(99));
}