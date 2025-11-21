#include <gtest/gtest.h>
#include "../include/double_linked_list.h"
#include "../include/custom_memory_resource.h"

TEST(CustomMemoryResourceTest, Test1) {
    CustomMemoryResource mem(1024);
    ASSERT_NE(mem.allocate(64), nullptr);
}

TEST(CustomMemoryResourceTest, Test2) {
    CustomMemoryResource mem(1024);

    void* p1 = mem.allocate(128);
    ASSERT_NE(p1, nullptr);

    void* p2 = mem.allocate(256);
    ASSERT_NE(p2, nullptr);

    void* p3 = mem.allocate(64);
    ASSERT_NE(p3, nullptr);

    mem.deallocate(p1, 128);
    mem.deallocate(p2, 256);
    mem.deallocate(p3, 64);
}

TEST(CustomMemoryResourceTest, Test3) {
    CustomMemoryResource mem(512);

    void* p1 = mem.allocate(128);
    void* p2 = mem.allocate(128);

    mem.deallocate(p1, 128);

    void* p3 = mem.allocate(64);
    ASSERT_EQ(p1, p3);

    void* p4 = mem.allocate(64); 
    ASSERT_NE(p4, nullptr);
}

TEST(CustomMemoryResourceTest, Test4) {
    CustomMemoryResource mem(256);

    void* p1 = mem.allocate(128);
    void* p2 = mem.allocate(128);
    ASSERT_NE(p1, nullptr);
    ASSERT_NE(p2, nullptr);
    mem.deallocate(p1, 128);
    void* p3 = mem.allocate(128); 
    ASSERT_EQ(p1, p3);
}

TEST(CustomMemoryResourceTest, Test5) {
    CustomMemoryResource mem1(256);
    CustomMemoryResource mem2(256);

    ASSERT_TRUE(mem1.is_equal(mem1));
    ASSERT_FALSE(mem1.is_equal(mem2));
}


TEST(CustomMemoryResourceTest, Test6) {
    CustomMemoryResource mem(512);

    void* p1 = mem.allocate(64);
    void* p2 = mem.allocate(64);
    void* p3 = mem.allocate(64);
    void* p4 = mem.allocate(64);

    mem.deallocate(p2, 64);
    mem.deallocate(p4, 64);

    void* p5 = mem.allocate(64);
    void* p6 = mem.allocate(64);
    
    ASSERT_NE(p5, nullptr);
    ASSERT_NE(p6, nullptr);

    mem.deallocate(p1, 64);
    mem.deallocate(p3, 64);
    mem.deallocate(p5, 64);
    mem.deallocate(p6, 64);
}

TEST(DoublyListTest, Test1) {
    CustomMemoryResource mem(1024);
    DoublyListSimple<int> list(&mem);
    
    ASSERT_TRUE(list.is_empty());
    ASSERT_EQ(list.get_size(), 0);
    ASSERT_EQ(list.begin(), list.end());
}

TEST(DoublyListTest, Test2) {
    CustomMemoryResource mem(1024);
    DoublyListSimple<int> list(&mem);
    
    list.push_back(42);
    
    ASSERT_FALSE(list.is_empty());
    ASSERT_EQ(list.get_size(), 1);
    ASSERT_EQ(*list.begin(), 42);
}

TEST(DoublyListTest, Test3) {
    CustomMemoryResource mem(1024);
    DoublyListSimple<int> list(&mem);
    
    list.push_front(42);
    
    ASSERT_FALSE(list.is_empty());
    ASSERT_EQ(list.get_size(), 1);
    ASSERT_EQ(*list.begin(), 42);
}

TEST(DoublyListTest, Test4) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);
    
    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }
    
    ASSERT_EQ(list.get_size(), 10);
    
    int expected = 0;
    for (auto it = list.begin(); it != list.end(); ++it) {
        ASSERT_EQ(*it, expected++);
    }
}

TEST(DoublyListTest, Test5) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);
    
    for (int i = 0; i < 10; ++i) {
        list.push_front(i);
    }
    
    ASSERT_EQ(list.get_size(), 10);
    
    int expected = 9;
    for (auto it = list.begin(); it != list.end(); ++it) {
        ASSERT_EQ(*it, expected--);
    }
}

TEST(DoublyListTest, Test6) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);
    
    list.push_back(1);
    list.push_back(3);
    list.push_at(1, 2); // List: 1, 2, 3
    
    ASSERT_EQ(list.get_size(), 3);
    
    auto it = list.begin();
    ASSERT_EQ(*it++, 1);
    ASSERT_EQ(*it++, 2);
    ASSERT_EQ(*it++, 3);
}

TEST(DoublyListTest, Test7) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);
    
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    
    ASSERT_EQ(list.pop_back(), 3);
    ASSERT_EQ(list.pop_back(), 2);
    ASSERT_EQ(list.pop_back(), 1);
    ASSERT_TRUE(list.is_empty());
}

TEST(DoublyListTest, Test8) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);
    
    list.push_back(1);
    list.push_back(2);
    list.push_back(3);
    
    ASSERT_EQ(list.pop_front(), 1);
    ASSERT_EQ(list.pop_front(), 2);
    ASSERT_EQ(list.pop_front(), 3);
    ASSERT_TRUE(list.is_empty());
}

TEST(DoublyListTest, Test9) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);

    list.push_back(10);
    list.push_front(20);
    list.push_at(1, 30); 

    ASSERT_EQ(list.pop_front(), 20);
    ASSERT_EQ(list.pop_back(), 10);
    ASSERT_EQ(list.pop_front(), 30);
    ASSERT_TRUE(list.is_empty());
}

TEST(DoublyListTest, Test10) {
    CustomMemoryResource mem(1024);
    DoublyListSimple<int> list(&mem);

    ASSERT_EQ(list.begin(), list.end());
}

TEST(DoublyListTest, Test11) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);

    for (int i = 0; i < 5; ++i) list.push_back(i);

    int expected = 0;
    for (auto it = list.begin(); it != list.end(); ++it) {
        ASSERT_EQ(*it, expected++);
    }
    ASSERT_EQ(expected, 5);
}

TEST(DoublyListTest, Test12) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);

    for (int i = 0; i < 5; ++i) list.push_back(i);

    int expected = 4;
    
    auto it = list.begin();
    for (size_t i = 0; i < 4; ++i) {
        ++it;
    }
    
    while (it != list.begin()) {
        ASSERT_EQ(*it, expected--);
        --it;
    }
    ASSERT_EQ(*it, 0); 
}

TEST(DoublyListTest, Test13) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.begin();
    ASSERT_EQ(*it, 1);
    
    ++it;
    ASSERT_EQ(*it, 2);
    
    --it;
    ASSERT_EQ(*it, 1);
    
    ++it; ++it;
    ASSERT_EQ(*it, 3);
    
    --it;
    ASSERT_EQ(*it, 2);
}

TEST(DoublyListTest, Test15) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    auto it = list.begin();
    ASSERT_EQ(*(it++), 1);
    ASSERT_EQ(*it, 2);
    ASSERT_EQ(*(it--), 2);
    ASSERT_EQ(*it, 1);
}


TEST(DoublyListTest, Test16) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);

    ASSERT_THROW(list.pop_front(), std::runtime_error);
    ASSERT_THROW(list.pop_back(), std::runtime_error);
}

TEST(DoublyListTest, Test17) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);

    ASSERT_THROW(list.push_at(1, 10), std::out_of_range);
    list.push_back(10);
    ASSERT_THROW(list.push_at(3, 20), std::out_of_range);
}

TEST(DoublyListTest, ExceptionOnNegativeIndex) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);

    ASSERT_THROW(list.push_at(-1, 10), std::out_of_range);
}

TEST(DoublyListTest, Test18) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);

    list.push_back(1);
    list.push_back(2);
    list.push_back(3);

    list.rm_list();
    ASSERT_TRUE(list.is_empty());
    ASSERT_EQ(list.get_size(), 0);
    ASSERT_EQ(list.begin(), list.end());
}

TEST(DoublyListTest, Test19) {
    CustomMemoryResource mem(65536);
    DoublyListSimple<int> list(&mem);
    const int COUNT = 1000;

    for (int i = 0; i < COUNT; ++i) {
        list.push_back(i);
    }

    ASSERT_EQ(list.get_size(), COUNT);

    int expected = 0;
    for (auto it = list.begin(); it != list.end(); ++it) {
        ASSERT_EQ(*it, expected++);
    }
    ASSERT_EQ(expected, COUNT);
}

TEST(DoublyListTest, Test20) {
    CustomMemoryResource mem(4096);
    DoublyListSimple<std::string> list(&mem);

    list.push_back("hello");
    list.push_back("world");
    list.push_front("test");

    ASSERT_EQ(list.pop_front(), "test");
    ASSERT_EQ(list.pop_back(), "world");
    ASSERT_EQ(list.pop_front(), "hello");
}

TEST(DoublyListTest, Test21) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<std::vector<int>> list(&mem);

    std::vector<int> vec1 = {1, 2, 3};
    std::vector<int> vec2 = {4, 5, 6};

    list.push_back(std::move(vec1));
    list.push_front(std::move(vec2));

    ASSERT_EQ(list.pop_front().size(), 3); 
    ASSERT_EQ(list.pop_back().size(), 3);  
}


TEST(IntegrationTest, Test1) {
    CustomMemoryResource mem(4096);
    DoublyListSimple<int> list(&mem);

    for (int i = 0; i < 100; ++i) {
        list.push_back(i);
    }

    int expected = 0;
    for (auto it = list.begin(); it != list.end(); ++it) {
        ASSERT_EQ(*it, expected++);
    }

    // Очищаем список
    list.rm_list();
    ASSERT_TRUE(list.is_empty());
}

TEST(IntegrationTest, Test2) {
    CustomMemoryResource mem(8192);
    
    DoublyListSimple<int> list1(&mem);
    DoublyListSimple<int> list2(&mem);

    for (int i = 0; i < 50; ++i) {
        list1.push_back(i);
        list2.push_front(i);
    }

    ASSERT_EQ(list1.get_size(), 50);
    ASSERT_EQ(list2.get_size(), 50);

    ASSERT_TRUE(list1.begin() != list2.begin());
}

TEST(IntegrationTest, Test3) {
    CustomMemoryResource mem(2048);
    DoublyListSimple<int> list(&mem);

    for (int i = 0; i < 10; ++i) {
        list.push_back(i);
    }

    list.pop_front(); // 0
    list.pop_back();  // 9  
    list.pop_front(); // 1

    list.push_back(100);
    list.push_front(200);
    list.push_at(2, 300);

    ASSERT_EQ(list.get_size(), 10);
}


TEST(Test, Test1) {
    CustomMemoryResource mem(1024);
    DoublyListSimple<int> list(&mem);

    list.push_back(42);
    
    ASSERT_EQ(list.pop_front(), 42);
    ASSERT_TRUE(list.is_empty());
    
    list.push_front(24);
    ASSERT_EQ(list.pop_back(), 24);
    ASSERT_TRUE(list.is_empty());
}

TEST(Test, Test2) {
    CustomMemoryResource mem(1024);
    DoublyListSimple<int> list(&mem);

    list.push_at(0, 1);
    
    list.push_at(1, 3);
    
    list.push_at(1, 2);
    
    auto it = list.begin();
    ASSERT_EQ(*it++, 1);
    ASSERT_EQ(*it++, 2);
    ASSERT_EQ(*it++, 3);
}

TEST(Test, Test3) {
    CustomMemoryResource mem(1024);
    DoublyListSimple<int> list(&mem);

    list.push_back(1);
    list.push_back(2);

    auto it1 = list.begin();
    auto it2 = list.begin();
    
    ASSERT_EQ(it1, it2);
    
    ++it1;
    ASSERT_NE(it1, it2);
    
    ++it2;
    ASSERT_EQ(it1, it2);
}


int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
