#include <gtest/gtest.h>
#include "Array.h"

TEST(ArrayTest, EmptyArray) {
    Array arr;
    EXPECT_EQ(arr.size(), 0);
    arr.print(); // Покрытие метода print для пустого массива
}

TEST(ArrayTest, PushBackAndSize) {
    Array arr;
    EXPECT_EQ(arr.size(), 0);
    arr.push_back(10);
    arr.push_back(20);
    EXPECT_EQ(arr.size(), 2);
}

TEST(ArrayTest, InsertAt) {
    Array arr;
    arr.push_back(10);
    arr.push_back(20);
    
    // Вставка в начало
    arr.insert_at(0, 5);
    EXPECT_EQ(arr.get(0), 5);
    
    // Вставка в середину
    arr.insert_at(2, 15);
    EXPECT_EQ(arr.get(2), 15);
    
    // Вставка в конец
    arr.insert_at(arr.size(), 99);
    EXPECT_EQ(arr.get(arr.size() - 1), 99);
    
    EXPECT_EQ(arr.size(), 5);
}

TEST(ArrayTest, InsertAtOutOfRange) {
    Array arr;
    arr.push_back(10);
    EXPECT_THROW(arr.insert_at(5, 99), std::out_of_range);
    EXPECT_THROW(arr.insert_at(-1, 99), std::out_of_range);
}

TEST(ArrayTest, InsertAtOverflow) {
    Array arr;
    for (int i = 0; i < 100; ++i) arr.push_back(i);
    // Проверка переполнения при вставке по индексу
    EXPECT_THROW(arr.insert_at(50, 999), std::out_of_range);
}

TEST(ArrayTest, GetSet) {
    Array arr;
    arr.push_back(10);
    arr.push_back(20);
    EXPECT_EQ(arr.get(0), 10);
    EXPECT_EQ(arr.get(1), 20);
    arr.set(1, 99);
    EXPECT_EQ(arr.get(1), 99);
}

TEST(ArrayTest, GetOutOfRange) {
    Array arr;
    EXPECT_THROW(arr.get(0), std::out_of_range);
    arr.push_back(10);
    EXPECT_THROW(arr.get(1), std::out_of_range);
}

TEST(ArrayTest, SetOutOfRange) {
    Array arr;
    arr.push_back(10);
    EXPECT_THROW(arr.set(5, 99), std::out_of_range);
}

TEST(ArrayTest, RemoveAt) {
    Array arr;
    arr.push_back(10);
    arr.push_back(20);
    arr.push_back(30);
    
    // Удаление из середины
    arr.remove_at(1);
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr.get(0), 10);
    EXPECT_EQ(arr.get(1), 30);
    
    // Удаление из конца
    arr.remove_at(1);
    EXPECT_EQ(arr.size(), 1);
    
    // Удаление из начала
    arr.remove_at(0);
    EXPECT_EQ(arr.size(), 0);
}

TEST(ArrayTest, RemoveAtOutOfRange) {
    Array arr;
    arr.push_back(10);
    EXPECT_THROW(arr.remove_at(5), std::out_of_range);
}

TEST(ArrayTest, Overflow) {
    Array arr;
    for (int i = 0; i < 100; ++i) arr.push_back(i);
    EXPECT_THROW(arr.push_back(999), std::out_of_range);
}

TEST(ArrayTest, Clear) {
    Array arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.clear();
    EXPECT_EQ(arr.size(), 0);
}

TEST(ArrayTest, SerializationRoundTrip) {
    Array arr;
    arr.push_back(10);
    arr.push_back(20);
    arr.insert_at(1, 15);

    std::stringstream ss;
    arr.save(ss);

    ss.clear(); 
    ss.seekg(0, std::ios::beg);

    Array loaded;
    loaded.load(ss);
    ASSERT_EQ(loaded.size(), arr.size());
    for (int i = 0; i < arr.size(); ++i)
        EXPECT_EQ(loaded.get(i), arr.get(i));
}

TEST(ArrayTest, SerializationCorrupted) {
    std::stringstream ss;
    int badLen = 999;
    ss.write(reinterpret_cast<const char*>(&badLen), sizeof(badLen));
    Array arr;
    EXPECT_THROW(arr.load(ss), std::runtime_error);
}