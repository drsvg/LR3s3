#include <gtest/gtest.h>
#include "Stack.h"

TEST(StackTest, PushPopPeek) {
    Stack s;
    s.push(1);
    s.push(2);
    EXPECT_EQ(s.peek(), 2);
    EXPECT_EQ(s.size(), 2);
    s.pop();
    EXPECT_EQ(s.peek(), 1);
    EXPECT_EQ(s.size(), 1);
}

TEST(StackTest, Empty) {
    Stack s;
    EXPECT_TRUE(s.empty());
    s.push(1);
    EXPECT_FALSE(s.empty());
    s.pop();
    EXPECT_TRUE(s.empty());
}

TEST(StackTest, PeekEmpty) {
    Stack s;
    EXPECT_THROW(s.peek(), std::out_of_range);
}

TEST(StackTest, PopEmpty) {
    Stack s;
    // Покрытие ветки, когда topNode == nullptr
    s.pop();
    EXPECT_TRUE(s.empty());
    
    // Заполняем и очищаем полностью
    s.push(10);
    s.push(20);
    s.pop();
    s.pop();
    s.pop(); // Еще один pop на пустом стеке
    EXPECT_TRUE(s.empty());
    s.print();
}

TEST(StackTest, Clear) {
    Stack s;
    s.push(1);
    s.push(2);
    s.clear();
    EXPECT_TRUE(s.empty());
    EXPECT_EQ(s.size(), 0);
}

TEST(StackTest, SerializationRoundTrip) {
    Stack s;
    s.push(10);
    s.push(20);
    s.push(30);
    // Вершина = 30, основание = 10

    std::stringstream ss;
    s.save(ss);

    ss.clear(); 
    ss.seekg(0, std::ios::beg);

    Stack loaded;
    loaded.load(ss);
    ASSERT_EQ(loaded.size(), s.size());
    EXPECT_EQ(loaded.peek(), 30);   // вершина сохранилась
    loaded.pop();
    EXPECT_EQ(loaded.peek(), 20);
    loaded.pop();
    EXPECT_EQ(loaded.peek(), 10);
}