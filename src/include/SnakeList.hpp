#pragma once
#include "Point.hpp"
#include <iterator>

// node class
class Node
{
public:
    Node() : data(0, 0), next(nullptr) {} // to do: figure out solution for empty point

    Node(const Point &point) : data(point), next(nullptr) {}

    void set_next(Node *_next)
    {
        next = _next;
    }

    Node *get_next()
    {
        return next;
    }

    Point &get_element()
    {
        return data;
    }

private:
    Node *next;
    Point data;
};

// forward iterator
class ForwardIterator
{
public:
    using difference_type = std::ptrdiff_t; // result of pointer subtraction
    using value_type = Point;
    using pointer = Point *;
    using reference = Point &;
    using iterator_category = std::forward_iterator_tag;

    ForwardIterator(Node *n) : itr(n) {}

    ForwardIterator &operator++()
    {
        itr = itr->get_next();
        return *this;
    }

    ForwardIterator &operator++(int)
    {
        ForwardIterator tmp(*this);
        itr = itr->get_next();
        return tmp;
    }

    bool operator==(const ForwardIterator &other) const
    {
        return itr == other.itr;
    }

    bool operator!=(const ForwardIterator &other) const
    {
        return itr != other.itr;
    }

    Point &operator*() const
    {
        return itr->get_element();
    }

private:
    Node *itr;
};

// linked list container for node elements containing the points
class SnakeList
{
public:
    // to do: pass allocator / memory resource
    SnakeList() : first(new Node()), last(new Node()), count(0)
    {
        first->set_next(last);
    }

    // copy constructor + copy assignment (delete) - snake list can only have one owner
    // Think about this; if we go back to copy - use copy'n'swap for copy assignment
    SnakeList(const SnakeList &other) = delete;
    SnakeList &operator=(const SnakeList &other) = delete;

    // move constructor + move assignment
    SnakeList(SnakeList &&other) : first(other.first), last(other.last), count(other.count)
    {
        other.first = nullptr;
        other.last = nullptr;
        other.count = 0;
    }

    SnakeList &operator=(SnakeList &&other)
    {
        if (this == &other)
        {
            return *this;
        }
        clear();
        first = other.first;
        other.first = nullptr;
        last = other.last;
        other.last = nullptr;
        count = other.count;
        other.count = 0;
        return *this;
    }

    // deleter
    ~SnakeList()
    {
        clear();
    }

    // COMMON CONTAINER INTERFACE

    // REQUIRED:

    ForwardIterator begin()
    {
        return ForwardIterator(first->get_next());
    }

    ForwardIterator end()
    {
        return ForwardIterator(last);
    }

    int size()
    {
        return count;
    }

    bool empty()
    {
        return first->get_next() == last;
    }

    void swap(SnakeList &other) noexcept
    {
        std::swap(first, other.first);
        std::swap(last, other.last);
        std::swap(count, other.count);
    }

    // SEQUENCE CONTAINER OPERATIONS:

    //  REQUIRED:

    // insert(); // returns iterator to insertion point - can be used by push_back()
    // erase(); // returns iterator to next valid element or end - can be used by pop_front()
    // assign();
    // emplace();

    void clear()
    {
        Node *curr = first;
        while (curr != nullptr)
        {
            Node *next = curr->get_next();
            delete curr;
            curr = next;
        }
        first = nullptr;
        last = nullptr;
        count = 0;
    }

    // OPTIONAL:

    Node *at(int position)
    {
        Node *curr = first;
        for (int i = 0; i < position; ++i)
        {
            curr = curr->get_next();
        }
        return curr;
    }

    void push_front(const Point &p)
    {
        // use allocator to allocate memory
        Node *second = first->get_next();
        Node *to_be_inserted = new Node(p);
        to_be_inserted->set_next(second);
        first->set_next(to_be_inserted);
        ++count;
    }

    void pop_back()
    {
        // use allocator to de-allocate memory and print stats
        Node *previous = at(count - 1);
        Node *to_be_deleted = at(count);
        previous->set_next(last);
        delete to_be_deleted;
        --count;
    }

private:
    Node *first;
    Node *last;
    int count;
    // to do: add allocator
};