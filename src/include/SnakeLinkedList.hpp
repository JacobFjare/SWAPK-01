#pragma once
#include "Point.hpp"
#include "StatsResource.hpp"
#include <iterator>
#include <algorithm>
#include <memory_resource>

// node class
class Node
{
public:
    Node() : next_(nullptr) {} // first and last node don't hold points

    Node(const Point &point) : data(point), next_(nullptr) {}

    void set_next(Node *next)
    {
        next_ = next;
    }

    Node *get_next()
    {
        return next_;
    }

    Point &get_element()
    {
        return data;
    }

private:
    Node *next_;
    Point data;
};

// forward iterator
class SnakeListIterator
{
public:
    using difference_type = std::ptrdiff_t; // result of pointer subtraction
    using value_type = Point;
    using pointer = Point *;
    using reference = Point &;
    using iterator_category = std::forward_iterator_tag;

    SnakeListIterator(Node *n) : itr(n) {}

    SnakeListIterator &operator++()
    {
        itr = itr->get_next();
        return *this;
    }

    // returns tmp by value to avoid dangling reference
    SnakeListIterator operator++(int)
    {
        SnakeListIterator tmp(*this);
        ++(*this);
        return tmp;
    }

    bool operator==(const SnakeListIterator &other) const
    {
        return itr == other.itr;
    }

    bool operator!=(const SnakeListIterator &other) const
    {
        return !(*this == other);
    }

    Point &operator*() const
    {
        return itr->get_element();
    }

private:
    Node *itr;
};

// linked list container for node elements containing the points
class SnakeLinkedList
{
public:
    using allocator_type = std::pmr::polymorphic_allocator<Node>;

    explicit SnakeLinkedList(allocator_type alloc = {}) : list_alloc(alloc), first(list_alloc.new_object<Node>()), last(list_alloc.new_object<Node>()), count(0)
    {
        first->set_next(last);
    }

    // Rule of five

    // copy constructor + copy assignment (delete) - snake list can only have one owner
    SnakeLinkedList(const SnakeLinkedList &other) = delete;
    SnakeLinkedList &operator=(const SnakeLinkedList &other) = delete;

    // move constructor: alloc is initialized from other.list_alloc
    SnakeLinkedList(SnakeLinkedList &&other) noexcept : list_alloc(other.list_alloc), first(other.first), last(other.last), count(other.count)
    {
        other.first = nullptr;
        other.last = nullptr;
        other.count = 0;
    }

    // move assignment: both lists keep their allocator
    SnakeLinkedList &operator=(SnakeLinkedList &&other)
    {
        if (this == &other)
        {
            return *this;
        }

        if (list_alloc == other.list_alloc)
        {
            // if resource are equal, nodes are taken over
            SnakeLinkedList tmp(std::move(other)); // tmp now owns nodes of other
            swap(tmp);                             // tmp now owns previous nodes of this
        }
        else
        {
            // if the allocators are not equal the node pointers cannot be taken over, points are copied in new nodes
            SnakeLinkedList tmp(list_alloc);
            // generic lambda (a const Point& parameter would work as well)
            auto push = [&tmp](const auto &point)
            { tmp.push_back(point); };
            std::for_each(other.begin(), other.end(), push);
            swap(tmp);
        }

        return *this;
    }

    // deleter
    ~SnakeLinkedList()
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

    void swap(SnakeLinkedList &other) noexcept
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
            list_alloc.delete_object(curr);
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
        Node *to_be_inserted = list_alloc.new_object<Node>(p); // allocates memory, constructs object in-place
        to_be_inserted->set_next(second);
        first->set_next(to_be_inserted);
        ++count;
    }

    void push_back(const Point &p)
    {
        Node *curr = first;
        while (curr != last)
        {
            curr = curr->get_next();
        }
        Node n(p);
        curr->set_next(&n);
        n.set_next(last);
    }

    void pop_back()
    {
        Node *previous = at(count - 1);
        Node *to_be_deleted = at(count);
        previous->set_next(last);
        list_alloc.delete_object(to_be_deleted); // deallocates memory
        --count;
    }

    // The following methods are very similar for SnakeList and SnakeVector as the iterators cannot be used
    // with std::visit (requires same return type for all variants)
    bool contains_point(const Point &fruit_point)
    {
        return std::any_of(begin(), end(), [fruit_point](const Point &p)
                           { return p.x == fruit_point.x && p.y == fruit_point.y; });
    }

    bool contains_except_tail(const Point &point)
    {
        bool contained = contains_point(point);
        Node *curr = first;
        while (curr->get_next() != last)
        {
            curr = curr->get_next();
        }
        Point tail = curr->get_element();
        bool is_tail = (tail.x == point.x && tail.y == point.y);
        return (contained && !is_tail);
    }

    std::vector<Point> get_snake_points()
    {
        std::vector<Point> snake_points;
        std::copy(begin(), end(), std::back_inserter(snake_points)); // writes the points in iteration order
        return snake_points;
    }

private:
    allocator_type list_alloc; // contains a pointer to a memory resource - delegates allocation, deallocation and equality
    Node *first;               // raw pointer - SnakeList manages lifecycle of nodes
    Node *last;
    int count;
};