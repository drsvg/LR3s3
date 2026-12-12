#include <gtest/gtest.h>
#include "SinglyLinkedList.h"

TEST(SinglyListTest, PushFrontBack) {
    SinglyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.push_front(0);
    EXPECT_EQ(l.size(), 3);
    EXPECT_EQ(l.get_at(0), 0);
    EXPECT_EQ(l.get_at(1), 1);
    EXPECT_EQ(l.get_at(2), 2);
}

TEST(SinglyListTest, InsertAfterBefore) {
    SinglyLinkedList l;
    l.push_back(1);
    l.push_back(3);
    l.insert_after(1, 2);
    EXPECT_EQ(l.get_at(1), 2);
    l.insert_before(3, 4);
    EXPECT_EQ(l.get_at(3), 3);
    EXPECT_EQ(l.get_at(2), 4);
}

TEST(SinglyListTest, InsertMissing) {
    SinglyLinkedList l;
    l.push_back(1);
    l.insert_after(99, 2);
    l.insert_before(99, 2); 
    EXPECT_EQ(l.size(), 1);
}

TEST(SinglyListTest, PopFrontBack) {
    SinglyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.pop_front();
    EXPECT_EQ(l.size(), 1);
    EXPECT_EQ(l.get_at(0), 2);
    l.pop_back();
    EXPECT_EQ(l.size(), 0);
}

TEST(SinglyListTest, PopEmpty) {
    SinglyLinkedList l;
    l.pop_front();
    l.pop_back();
    EXPECT_EQ(l.size(), 0);
}

TEST(SinglyListTest, RemoveByValue) {
    SinglyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);
    l.remove_by_value(2);
    EXPECT_EQ(l.size(), 2);
    EXPECT_EQ(l.get_at(0), 1);
    EXPECT_EQ(l.get_at(1), 3);
}

TEST(SinglyListTest, RemoveMissing) {
    SinglyLinkedList l;
    l.push_back(1);
    l.remove_by_value(99);
    EXPECT_EQ(l.size(), 1);
}

TEST(SinglyListTest, FindAndGetAt) {
    SinglyLinkedList l;
    l.push_back(10);
    l.push_back(20);
    EXPECT_TRUE(l.find(10));
    EXPECT_FALSE(l.find(99));
    EXPECT_EQ(l.get_at(1), 20);
    EXPECT_THROW(l.get_at(5), std::out_of_range);
}

TEST(SinglyListTest, InsertAtRemoveAt) {
    SinglyLinkedList l;
    l.push_back(1);
    l.push_back(3);
    l.insert_at(1, 2);          // середина
    EXPECT_EQ(l.get_at(1), 2);
    l.insert_at(0, 0);          // голова
    EXPECT_EQ(l.get_at(0), 0);
    l.insert_at(l.size(), 4);   // хвост
    EXPECT_EQ(l.get_at(4), 4);

    l.remove_at(0);             // голова
    EXPECT_EQ(l.get_at(0), 1);
    l.remove_at(l.size() - 1);  // хвост
    EXPECT_EQ(l.size(), 3);
    l.remove_at(1);             // середина
    EXPECT_EQ(l.get_at(1), 3);
}

TEST(SinglyListTest, InsertAtRemoveAtOutOfRange) {
    SinglyLinkedList l;
    l.push_back(1);
    EXPECT_THROW(l.insert_at(-1, 0), std::out_of_range);
    EXPECT_THROW(l.insert_at(5, 0), std::out_of_range);
    EXPECT_THROW(l.remove_at(-1), std::out_of_range);
    EXPECT_THROW(l.remove_at(5), std::out_of_range);
}

TEST(SinglyListTest, GetFrontBack) {
    SinglyLinkedList l;
    EXPECT_THROW(l.get_front(), std::out_of_range);
    EXPECT_THROW(l.get_back(), std::out_of_range);
    l.push_back(10);
    l.push_back(20);
    EXPECT_EQ(l.get_front(), 10);
    EXPECT_EQ(l.get_back(), 20);
}

TEST(SinglyListTest, Clear) {
    SinglyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);
    l.clear();
    EXPECT_EQ(l.size(), 0);
}

TEST(SinglyListTest, InsertBeforeHeadBranch) {
    SinglyLinkedList l;
    l.push_back(5);
    l.insert_before(5, 1);
    EXPECT_EQ(l.get_at(0), 1);
    EXPECT_EQ(l.get_at(1), 5);
}

TEST(SinglyListTest, SerializationRoundTrip) {
    SinglyLinkedList l;
    for (int i = 1; i <= 5; ++i) l.push_back(i);

    std::stringstream ss;
    l.save(ss);

    ss.clear(); 
    ss.seekg(0, std::ios::beg);

    SinglyLinkedList loaded;
    loaded.load(ss);
    ASSERT_EQ(loaded.size(), l.size());
    for (int i = 0; i < l.size(); ++i)
        EXPECT_EQ(loaded.get_at(i), l.get_at(i));
}

TEST(SinglyListTest, PopBackMultipleElements) {
    SinglyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);
    
    l.pop_back();
    EXPECT_EQ(l.size(), 2);
    EXPECT_EQ(l.get_back(), 2);
    
    l.pop_back();
    EXPECT_EQ(l.size(), 1);
    EXPECT_EQ(l.get_back(), 1);
}

TEST(SinglyListTest, RemoveBeforeAfterEdgeCases) {
    SinglyLinkedList l;

    l.remove_after(1);
    l.remove_before(1);
    EXPECT_EQ(l.size(), 0);

    l.push_back(1);
    l.remove_after(99);
    l.remove_before(99);
    EXPECT_EQ(l.size(), 1);

    l.push_back(2);
    l.push_back(3);
    l.remove_after(1); 
    EXPECT_EQ(l.size(), 2);
    EXPECT_EQ(l.get_at(1), 3);

    l.remove_after(3); 
    EXPECT_EQ(l.size(), 2);

    l.remove_before(1); 
    EXPECT_EQ(l.size(), 2);
}

TEST(SinglyListTest, RemoveBeforeSecondElement) {
    SinglyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);
    
    l.remove_before(2);
    EXPECT_EQ(l.size(), 2);
    EXPECT_EQ(l.get_at(0), 2); 
}

TEST(SinglyListTest, RemoveBeforeNotFoundAtEnd) {
    SinglyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);
    
    l.remove_before(99);
    EXPECT_EQ(l.size(), 3);
}

TEST(SinglyListTest, InsertAtBounds) {
    SinglyLinkedList l;
    l.insert_at(0, 10); 
    EXPECT_EQ(l.size(), 1);
    
    l.insert_at(1, 20); 
    EXPECT_EQ(l.size(), 2);
    
    EXPECT_THROW(l.insert_at(5, 30), std::out_of_range);
}