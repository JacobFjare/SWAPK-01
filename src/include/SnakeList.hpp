#pragma once
#include "Point.hpp"
#include <iterator>
#include <algorithm>

// node class - to do: find a solution for empty nodes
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
class SnakeListIterator
{
public:
    using difference_type = std::ptrdiff_t; // result of pointer subtraction
    using value_type = Point;
    using pointer = Point *;   // should this be node?
    using reference = Point &; // should this be node?
    using iterator_category = std::forward_iterator_tag;

    SnakeListIterator(Node *n) : itr(n) {}

    // should also be copy constructible and copy assignable

    SnakeListIterator &operator++()
    {
        itr = itr->get_next();
        return *this;
    }

    SnakeListIterator &operator++(int)
    {
        SnakeListIterator tmp(*this);
        itr = itr->get_next();
        return tmp;
    }

    bool operator==(const SnakeListIterator &other) const
    {
        return itr == other.itr; // check if thats correct
    }

    bool operator!=(const SnakeListIterator &other) const
    {
        return itr != other.itr; // check if thats correct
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
    // work with empty nodes?
    SnakeList() : first(new Node()), last(new Node()), count(0)
    {
        first->set_next(last);
    }

    // copy constructor + copy assignment (delete) - snake list can only have one owner
    SnakeList(const SnakeList &other) = delete;
    SnakeList &operator=(const SnakeList &other) = delete;

    // move constructor + move assignment
    SnakeList(SnakeList &&other) noexcept : first(other.first), last(other.last), count(other.count)
    {
        other.first = nullptr;
        other.last = nullptr;
        other.count = 0;
    }

    SnakeList &operator=(SnakeList &&other) noexcept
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

    SnakeListIterator begin()
    {
        return SnakeListIterator(first->get_next());
    }

    SnakeListIterator end()
    {
        return SnakeListIterator(last);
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

    // would normally return iterator to insertion point which could be used by push_front()
    // here it is used as a shared interface with SnakeVector
    void insert(const Point &p)
    {
        push_front(p);
    }

    // would normally return iterator to next valid element or end which could be used by pop_back()
    // here it is used as a shared interface with SnakeVector
    void erase()
    {
        pop_back();
    }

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
        Node *second = first->get_next();
        Node *to_be_inserted = new Node(p);
        to_be_inserted->set_next(second);
        first->set_next(to_be_inserted);
        ++count;
    }

    void pop_back()
    {
        Node *previous = at(count - 1);
        Node *to_be_deleted = at(count);
        previous->set_next(last);
        delete to_be_deleted;
        --count;
    }

    // The following methods are very similar for SnakeList and SnakeVector as the iterators cannot be used
    // with std::visit (requires same return type for all variants)
    bool contains_point(const Point &fruit_point)
    {
        if (std::any_of(begin(), end(), [fruit_point](Point p)
                        { return p.x == fruit_point.x && p.y == fruit_point.y; }))
        {
            return true;
        }
        return false;
    }

    std::vector<Point> get_snake_points()
    {
        std::vector<Point> snake_points;
        std::copy(begin(), end(), std::back_inserter(snake_points));
        return snake_points;
    }

private:
    Node *first; // raw pointer - SnakeList manages lifecycle of nodes
    Node *last;
    int count;
};