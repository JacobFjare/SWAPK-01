#pragma once
#include "Point.hpp"
#include <iterator>
#include <type_traits>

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
class ForwardIterator : public std::iterator<std::forward_iterator_tag, std::ptrdiff_t>
{
public:
    // to do: use typedefs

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
    SnakeList() : first(new Node()), last(new Node()), count(0)
    {
        first->set_next(last);
    }

    // copy constructor + copy assignment (delete) - snake list can only have one owner
    SnakeList(const SnakeList &other) = delete;
    SnakeList &operator=(const SnakeList &other) = delete;

    // move constructor + move assignment
    SnakeList(SnakeList &&other) : first(other.first), last(other.last), count(other.count)
    {
        other.first = nullptr;
        other.last = nullptr;
        other.count = 0;
    }

    // use swap() instead?
    SnakeList &operator=(SnakeList &&other)
    {
        if (this == &other)
        {
            return *this;
        }
        clear_all();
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
        clear_all();
    }

    void clear_all()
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

    // returns iterator that points to the element behind first
    ForwardIterator begin()
    {
        return ForwardIterator(first->get_next());
    }

    // return iterator that points to last
    ForwardIterator end()
    {
        return ForwardIterator(last);
    }

    Node *get_node_at(int position)
    {
        Node *curr = first;
        for (int i = 0; i < position; ++i)
        {
            curr = curr->get_next();
        }
        return curr;
    }

    void insert_front(const Point &p)
    {
        Node *second = first->get_next();
        Node *to_be_inserted = new Node(p);
        first->set_next(to_be_inserted);
        to_be_inserted->set_next(second);
        ++count;
    }

    void pop_back()
    {
        Node *previous = get_node_at(count - 1);
        Node *to_be_deleted = get_node_at(count);
        previous->set_next(last);
        delete to_be_deleted;
        --count;
    }

private:
    Node *first;
    Node *last;
    int count;
};