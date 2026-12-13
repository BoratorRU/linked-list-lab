#include <gtest/gtest.h>
#include "list.h"

//Тесты базовых операций односвязного списка
TEST(LinkedListTest, PushFrontAndBack) {
    LinkedList<int> list;
    EXPECT_TRUE(list.isEmpty());

    list.pushBack(20);
    list.pushFront(10);
    list.pushBack(30);

    EXPECT_FALSE(list.isEmpty());
    EXPECT_EQ(list.front(), 10);
    EXPECT_TRUE(list.contains(20));
    EXPECT_TRUE(list.contains(30));
    EXPECT_FALSE(list.contains(99));
}

TEST(LinkedListTest, PopFrontAndRemove) {
    LinkedList<int> list;
    list.pushBack(1);
    list.pushBack(2);
    list.pushBack(3);

    list.popFront(); 
    EXPECT_EQ(list.front(), 2);

    EXPECT_TRUE(list.remove(3)); 
    EXPECT_FALSE(list.contains(3));
    EXPECT_FALSE(list.remove(42)); 
}

TEST(LinkedListTest, ThrowsOnEmpty) {
    LinkedList<int> list;
    EXPECT_THROW(list.popFront(), std::underflow_error);
    EXPECT_THROW(list.front(), std::underflow_error);
}

//Тесты задачи №4 
TEST(FindMiddleTest, EmptyListThrows) {
    LinkedList<int> list;
    EXPECT_THROW(findMiddle(list.getHead()), std::underflow_error);
}

TEST(FindMiddleTest, SingleElement) {
    LinkedList<int> list;
    list.pushBack(77);

    std::vector<int> res = findMiddle(list.getHead());
    ASSERT_EQ(res.size(), 1);
    EXPECT_EQ(res[0], 77);
}

TEST(FindMiddleTest, OddNumberOfElements) {
    LinkedList<int> list;
    for (int x : {1, 2, 3, 4, 5}) list.pushBack(x);

    std::vector<int> res = findMiddle(list.getHead());
    ASSERT_EQ(res.size(), 1);
    EXPECT_EQ(res[0], 3);
}

TEST(FindMiddleTest, EvenNumberOfElements) {
    LinkedList<int> list;
    for (int x : {10, 20, 30, 40}) list.pushBack(x);

    std::vector<int> res = findMiddle(list.getHead());
    ASSERT_EQ(res.size(), 2);
    EXPECT_EQ(res[0], 20);
    EXPECT_EQ(res[1], 30);
}
