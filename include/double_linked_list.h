#ifndef DOUBLY_LIST_SIMPLE_H
#define DOUBLY_LIST_SIMPLE_H

#include <memory_resource>
#include <iterator>
#include <cstddef>
#include <memory>
#include <stdexcept>

template<typename T>
class DoublyListSimple {
private:
    struct Node {
        T value;
        Node* prev;
        Node* next;
    };

    std::pmr::polymorphic_allocator<Node> alloc;
    Node* head;
    Node* tail;
    size_t size;

public:

    class Iterator {
    private:
        Node* current;

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator(Node* node) : current(node) {}

        reference operator*() const { return current->value; }
        pointer operator->() const { return &(current->value); }

        Iterator& operator++() { current = current->next; return *this; }
        Iterator operator++(int) { Iterator temp = *this; current = current->next; return temp; }

        Iterator& operator--() { current = current->prev; return *this; }
        Iterator operator--(int) { Iterator temp = *this; current = current->prev; return temp; }

        bool operator==(const Iterator& other) const { return current == other.current; }
        bool operator!=(const Iterator& other) const { return current != other.current; }
    };

    DoublyListSimple(std::pmr::memory_resource* mr = std::pmr::get_default_resource())
        : alloc(mr), head(nullptr), tail(nullptr), size(0) {}

    ~DoublyListSimple() {
        rm_list();
    }

    void push_back(const T& val) {
        Node* n = std::allocator_traits<decltype(alloc)>::allocate(alloc, 1);
        std::allocator_traits<decltype(alloc)>::construct(alloc, n, Node{val, tail, nullptr});
        if (tail) {
            tail->next = n;
        }
        else {
            head = n;
        }
        tail = n;
        size++;
    }

    void push_front(const T& val) {
        Node* n = std::allocator_traits<decltype(alloc)>::allocate(alloc, 1);
        std::allocator_traits<decltype(alloc)>::construct(alloc, n, Node{val, nullptr, head});
        if (head) {
            head->prev = n;
        }
        else {
            tail = n;
        }
        head = n;
        size++;
    }

    void push_at(size_t index, const T& val) {
        if (index > size) { 
            throw std::out_of_range("Индекс вне диапазона"); 
        }
        if (index == 0) { 
            push_front(val); return; 
        }
        if (index == size) { 
            push_back(val); return; 
        }

        Node* current = head;
        for (size_t i = 0; i < index; ++i) {
            current = current->next;
        }

        Node* n = std::allocator_traits<decltype(alloc)>::allocate(alloc, 1);
        std::allocator_traits<decltype(alloc)>::construct(alloc, n, Node{val, current->prev, current});
        current->prev->next = n;
        current->prev = n;
        size++;
    }

    T pop_back() {
        if (is_empty()) {
            throw std::runtime_error("Попытка удалить элемент из пустого списка");
        }
        T val = tail->value;
        Node* prev = tail->prev;
        std::allocator_traits<decltype(alloc)>::destroy(alloc, tail);
        std::allocator_traits<decltype(alloc)>::deallocate(alloc, tail, 1);
        tail = prev;
        if (tail) {
            tail->next = nullptr;
        }
        else{
            head = nullptr;
        } 
        size--;
        return val;
    }

    T pop_front() {
        if (is_empty()) {
            throw std::runtime_error("Попытка удалить элемент из пустого списка");
        }
        T val = head->value;
        Node* next = head->next;
        std::allocator_traits<decltype(alloc)>::destroy(alloc, head);
        std::allocator_traits<decltype(alloc)>::deallocate(alloc, head, 1);
        head = next;
        if (head) {
            head->prev = nullptr;
        }
        else {
            tail = nullptr;
        }
        size--;
        return val;
    }

    void rm_list() {
        Node* current = head;
        while (current) {
            Node* next = current->next;
            std::allocator_traits<decltype(alloc)>::destroy(alloc, current);
            std::allocator_traits<decltype(alloc)>::deallocate(alloc, current, 1);
            current = next;
        }
        head = tail = nullptr;
        size = 0;
    }

    bool is_empty() const { return size == 0; }
    size_t get_size() const { return size; }

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }
};

#endif
