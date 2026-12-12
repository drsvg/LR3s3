#include <gtest/gtest.h>
#include "Queue.h"

TEST(QueueTest, PushPopPeek) {
    Queue q;
    q.push(1);
    q.push(2);
    EXPECT_EQ(q.peek(), 1);
    EXPECT_EQ(q.size(), 2);
    q.pop();
    EXPECT_EQ(q.peek(), 2);
    EXPECT_EQ(q.size(), 1);
}

TEST(QueueTest, Empty) {
    Queue q;
    EXPECT_TRUE(q.empty());
    q.push(1);
    EXPECT_FALSE(q.empty());
    q.pop();
    EXPECT_TRUE(q.empty());
}

TEST(QueueTest, PeekEmpty) {
    Queue q;
    EXPECT_THROW(q.peek(), std::out_of_range);
}

TEST(QueueTest, PopEmpty) {
    Queue q;
    // Покрытие ветки, когда front == nullptr
    q.pop();
    EXPECT_TRUE(q.empty());
    
    // Заполняем и очищаем полностью
    q.push(10);
    q.push(20);
    q.pop();
    q.pop();
    q.pop(); // Еще один pop на пустой очереди
    EXPECT_TRUE(q.empty());
    q.print();
}

TEST(QueueTest, PushIntoEmptyBranch) {
    Queue q;
    q.push(42);
    EXPECT_EQ(q.peek(), 42);
    EXPECT_EQ(q.size(), 1);
}

TEST(QueueTest, Clear) {
    Queue q;
    q.push(1);
    q.push(2);
    q.clear();
    EXPECT_TRUE(q.empty());
    EXPECT_EQ(q.size(), 0);
}

TEST(QueueTest, SerializationRoundTrip) {
    Queue q;
    q.push(10);
    q.push(20);
    q.push(30);

    std::stringstream ss;
    q.save(ss);

    ss.clear(); 
    ss.seekg(0, std::ios::beg);

    Queue loaded;
    loaded.load(ss);
    ASSERT_EQ(loaded.size(), q.size());
    EXPECT_EQ(loaded.peek(), 10);
    loaded.pop();
    EXPECT_EQ(loaded.peek(), 20);
    loaded.pop();
    EXPECT_EQ(loaded.peek(), 30);
}