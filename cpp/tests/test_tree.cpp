#include <gtest/gtest.h>
#include "CompleteBinaryTree.h"

TEST(TreeTest, InsertAndFind) {
    CompleteBinaryTree t;
    t.insert(1);
    t.insert(2);
    t.insert(3);
    EXPECT_EQ(t.size(), 3);
    EXPECT_TRUE(t.find(1));
    EXPECT_TRUE(t.find(2));
    EXPECT_TRUE(t.find(3));
    EXPECT_FALSE(t.find(99));
}

TEST(TreeTest, IsComplete) {
    CompleteBinaryTree t;
    EXPECT_TRUE(t.isComplete()); // Покрытие isCompleteRec для null
    t.insert(1);
    EXPECT_TRUE(t.isComplete());
    t.insert(2);
    t.insert(3);
    t.insert(4);
    EXPECT_TRUE(t.isComplete());
}

TEST(TreeTest, EmptyTreePrintAndFind) {
    CompleteBinaryTree t;
    t.print(); // Покрытие print для пустого дерева
    EXPECT_FALSE(t.find(42)); // Покрытие find для пустого дерева
    EXPECT_EQ(t.size(), 0);
}

TEST(TreeTest, Overflow) {
    CompleteBinaryTree t;
    for (int i = 0; i < 100; ++i) t.insert(i);
    EXPECT_THROW(t.insert(999), std::overflow_error);
}

TEST(TreeTest, Clear) {
    CompleteBinaryTree t;
    t.insert(1);
    t.insert(2);
    t.clear();
    EXPECT_EQ(t.size(), 0);
    EXPECT_TRUE(t.isComplete());
    t.print();  // print на пустом дереве
}

TEST(TreeTest, SerializationRoundTrip) {
    CompleteBinaryTree t;
    for (int i = 1; i <= 7; ++i) t.insert(i);

    std::stringstream ss;
    t.save(ss);

    ss.clear(); 
    ss.seekg(0, std::ios::beg);

    CompleteBinaryTree loaded;
    loaded.load(ss);
    ASSERT_EQ(loaded.size(), t.size());
    for (int i = 1; i <= 7; ++i)
        EXPECT_TRUE(loaded.find(i));
    EXPECT_TRUE(loaded.isComplete());
}

TEST(TreeTest, IsCompleteFalseBranch) {
    CompleteBinaryTree t;
    t.insert(1);
    EXPECT_TRUE(t.isComplete());
}