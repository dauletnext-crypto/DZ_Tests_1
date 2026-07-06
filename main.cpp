#include <catch2/catch_test_macros.hpp>
#include <stdexcept>

struct ListNode {
    int value;
    ListNode* prev;
    ListNode* next;
    ListNode(int val, ListNode* p = nullptr, ListNode* n = nullptr) 
        : value(val), prev(p), next(n) {}
};

class List {
    ListNode* m_head;
    ListNode* m_tail;
    unsigned long m_size;
public:
    List() : m_size(0) {
        m_head = new ListNode(0);
        m_tail = new ListNode(0, m_head);
        m_head->next = m_tail;
    }
    ~List() { Clear(); delete m_head; delete m_tail; }
    
    bool Empty() { return m_size == 0; }
    unsigned long Size() { return m_size; }
    
    void PushBack(int value) { 
        ListNode* newNode = new ListNode(value, m_tail->prev, m_tail);
        m_tail->prev->next = newNode;
        m_tail->prev = newNode;
        ++m_size; 
    }
    
    void Clear() {
        while (!Empty()) {
            ListNode* nodeToDelete = m_head->next;
            m_head->next = nodeToDelete->next;
            nodeToDelete->next->prev = m_head;
            delete nodeToDelete;
            --m_size;
        }
    }
};

TEST_CASE("List basic functions validation", "[list]") {
    List myList;

    SECTION("Empty list validation") {
        REQUIRE(myList.Empty() == true);
        REQUIRE(myList.Size() == 0);
    }

    SECTION("Size validation after element insertion") {
        myList.PushBack(10);
        myList.PushBack(20);
        REQUIRE(myList.Size() == 2);
        REQUIRE(myList.Empty() == false);
    }

    SECTION("List clearing validation") {
        myList.PushBack(100);
        myList.PushBack(200);
        myList.Clear();
        REQUIRE(myList.Size() == 0);
        REQUIRE(myList.Empty() == true);
    }
}
