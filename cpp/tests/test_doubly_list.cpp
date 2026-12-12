#include <gtest/gtest.h>
#include "DoublyLinkedList.h"

TEST(DoublyListTest, PushFrontBack) {
    DoublyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.push_front(0);
    EXPECT_EQ(l.size(), 3);
    EXPECT_EQ(l.get_at(0), 0);
    EXPECT_EQ(l.get_at(2), 2);
}

TEST(DoublyListTest, InsertAfterBefore) {
    DoublyLinkedList l;
    l.push_back(1);
    l.push_back(3);
    l.insert_after(1, 2);
    EXPECT_EQ(l.get_at(1), 2);
    l.insert_before(3, 4);
    EXPECT_EQ(l.get_at(3), 3);
}

TEST(DoublyListTest, InsertMissing) {
    DoublyLinkedList l;
    l.push_back(1);
    l.insert_after(99, 2);
    l.insert_before(99, 2);
    EXPECT_EQ(l.size(), 1);
}

TEST(DoublyListTest, PopFrontBack) {
    DoublyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.pop_front();
    EXPECT_EQ(l.size(), 1);
    l.pop_back();
    EXPECT_EQ(l.size(), 0);
}

TEST(DoublyListTest, PopEmpty) {
    DoublyLinkedList l;
    l.pop_front();
    l.pop_back();
    EXPECT_EQ(l.size(), 0);
}

TEST(DoublyListTest, RemoveByValue) {
    DoublyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);
    l.remove_by_value(2);
    EXPECT_EQ(l.size(), 2);
    EXPECT_EQ(l.get_at(0), 1);
    EXPECT_EQ(l.get_at(1), 3);
}

TEST(DoublyListTest, RemoveMissing) {
    DoublyLinkedList l;
    l.push_back(1);
    l.remove_by_value(99);
    EXPECT_EQ(l.size(), 1);
}

TEST(DoublyListTest, FindAndGetAt) {
    DoublyLinkedList l;
    l.push_back(10);
    l.push_back(20);
    EXPECT_TRUE(l.find(20));
    EXPECT_FALSE(l.find(99));
    EXPECT_EQ(l.get_at(1), 20);
    EXPECT_THROW(l.get_at(5), std::out_of_range);
}

TEST(DoublyListTest, InsertAtRemoveAt) {
    DoublyLinkedList l;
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

TEST(DoublyListTest, InsertAtRemoveAtOutOfRange) {
    DoublyLinkedList l;
    l.push_back(1);
    EXPECT_THROW(l.insert_at(-1, 0), std::out_of_range);
    EXPECT_THROW(l.insert_at(5, 0), std::out_of_range);
    EXPECT_THROW(l.remove_at(-1), std::out_of_range);
    EXPECT_THROW(l.remove_at(5), std::out_of_range);
}

TEST(DoublyListTest, GetFrontBack) {
    DoublyLinkedList l;
    EXPECT_THROW(l.get_front(), std::out_of_range);
    EXPECT_THROW(l.get_back(), std::out_of_range);
    l.push_back(10);
    l.push_back(20);
    EXPECT_EQ(l.get_front(), 10);
    EXPECT_EQ(l.get_back(), 20);
}

TEST(DoublyListTest, Clear) {
    DoublyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.clear();
    EXPECT_EQ(l.size(), 0);
}

TEST(DoublyListTest, InsertAfterTailBranch) {
    DoublyLinkedList l;
    l.push_back(1);
    l.insert_after(1, 2);
    EXPECT_EQ(l.get_back(), 2);
}

TEST(DoublyListTest, InsertBeforeHeadBranch) {
    DoublyLinkedList l;
    l.push_back(5);
    l.insert_before(5, 1);
    EXPECT_EQ(l.get_front(), 1);
}

TEST(DoublyListTest, RemoveByValueHeadTailMiddle) {
    DoublyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);
    l.remove_by_value(1);  // голова
    EXPECT_EQ(l.get_front(), 2);
    l.remove_by_value(3);  // хвост
    EXPECT_EQ(l.get_back(), 2);
    l.push_back(3);
    l.remove_by_value(3);  // теперь снова хвост
    EXPECT_EQ(l.size(), 1);
}

TEST(DoublyListTest, SerializationRoundTrip) {
    DoublyLinkedList l;
    for (int i = 1; i <= 5; ++i) l.push_back(i);

    std::stringstream ss;
    l.save(ss);

    ss.clear(); 
    ss.seekg(0, std::ios::beg);

    DoublyLinkedList loaded;
    loaded.load(ss);
    ASSERT_EQ(loaded.size(), l.size());
    for (int i = 0; i < l.size(); ++i)
        EXPECT_EQ(loaded.get_at(i), l.get_at(i));
}

TEST(DoublyListTest, RemoveBeforeAfterEdgeCases) {
    DoublyLinkedList l;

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

TEST(DoublyListTest, RemoveAfterTailBranch) {
    DoublyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    
    l.remove_after(1); 
    EXPECT_EQ(l.size(), 1);
    EXPECT_EQ(l.get_back(), 1);
}

TEST(DoublyListTest, RemoveBeforeHeadBranch) {
    DoublyLinkedList l;
    l.push_back(1);
    l.push_back(2);
    
    l.remove_before(2); 
    EXPECT_EQ(l.size(), 1);
    EXPECT_EQ(l.get_front(), 2);
}