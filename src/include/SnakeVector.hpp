#pragma once
#include <vector>
#include <cstddef>
#include "Point.hpp"
#include "StatsResource.hpp"

// bidirectional iterator - required for reverse iterator
class SnakeVectorIterator
{
public:
    typedef std::ptrdiff_t difference_type;
    typedef Point value_type;
    typedef Point *pointer;
    typedef Point &reference;
    typedef std::bidirectional_iterator_tag iterator_category;

    SnakeVectorIterator(Point *buffer, int position, int capacity) : buffer_(buffer), position_(position), capacity_(capacity) {}

    SnakeVectorIterator &operator++()
    {
        position_ = (position_ + 1) % capacity_;
        return *this;
    }

    SnakeVectorIterator operator++(int)
    {
        SnakeVectorIterator tmp(*this);
        ++(*this);
        return tmp;
    }

    bool operator==(const SnakeVectorIterator &other) const
    {
        return position_ == other.position_;
    }

    bool operator!=(const SnakeVectorIterator &other) const
    {
        return !(*this == other);
    }

    SnakeVectorIterator &operator--()
    {
        position_ = (position_ == 0) ? capacity_ - 1 : position_ - 1;
        return *this;
    }

    SnakeVectorIterator operator--(int)
    {
        SnakeVectorIterator tmp(*this);
        --(*this);
        return tmp;
    }

    Point &operator*() const
    {
        return *(buffer_ + position_);
    }

private:
    Point *buffer_;
    int position_;
    int capacity_;
};
class SnakeVector
{
public:
    SnakeVector(StatsResource &sr, int n) : buffer(n, &sr), capacity(n), back(0), front(0) {}

    // copy constructor is required to pass on allocator
    SnakeVector(const SnakeVector &other) : buffer(other.buffer, other.buffer.get_allocator()), capacity(other.capacity), back(other.back), front(other.front) {}
    SnakeVector &operator=(const SnakeVector &other) = default;

    // move constructor to avoid unnecessary copies
    SnakeVector(SnakeVector &&other) = default;
    SnakeVector &operator=(SnakeVector &&other) = default;

    SnakeVectorIterator begin()
    {
        Point *begin = &buffer[0];
        return SnakeVectorIterator(begin, front, capacity);
    }

    SnakeVectorIterator end()
    {
        Point *begin = &buffer[0];
        return SnakeVectorIterator(begin, back, capacity);
    }

    // iterator adapters - to be able to iterate from head to tail
    auto rbegin()
    {
        return std::reverse_iterator(end());
    }

    auto rend()
    {
        return std::reverse_iterator(begin());
    }

    int size() const
    {
        if (back >= front)
        {
            return back - front;
        }
        return capacity - (front - back);
    }

    bool empty() const
    {
        return front == back;
    }

    bool full() const
    {
        return (back + 1) % capacity == front;
    }

    // would normally return iterator to insertion point which could be used by push_back()
    // here it is used as a shared interface with SnakeList
    void insert(const Point &p)
    {
        push_back(p);
    }

    // would normally return iterator to next valid element or end which could be used by pop_front()
    // here it is used as a shared interface with SnakeList
    void erase()
    {
        pop_front();
    }

    void push_back(const Point &p)
    {
        if (full())
        {
            // resize vector - show allocation in pmr log file
            grow();
        }
        buffer[back] = p;
        back = (back + 1) % capacity;
    }

    void grow()
    {
        const int size = this->size();

        std::pmr::vector<Point> tmp(capacity * 2, buffer.get_allocator());

        std::copy(begin(), end(), tmp.begin());

        buffer = std::move(tmp); // so that allocator is kept

        front = 0;
        back = size;
        capacity *= 2;
    }

    void pop_front()
    {
        if (empty())
        {
            // throw error - but how should this be handled?
        }
        front = (front + 1) % capacity;
    }

    // The following methods are very similar for SnakeList and SnakeVector as the iterators cannot be used
    // with std::visit (requires same return type for all variants)
    bool contains_point(const Point &fruit_point)
    {
        if (std::any_of(rbegin(), rend(), [fruit_point](Point p)
                        { return p.x == fruit_point.x && p.y == fruit_point.y; }))
        {
            return true;
        }
        return false;
    }

    // to do: simplify
    bool contains_except_tail(const Point &point)
    {
        bool contained = contains_point(point);
        int last_item = (back == 0) ? capacity - 1 : back - 1;
        Point tail = buffer[last_item];
        bool is_tail = (tail.x == point.x && tail.y == point.y);
        return (contained && !is_tail);
    }

    std::vector<Point> get_snake_points()
    {
        std::vector<Point> snake_points;
        std::copy(rbegin(), rend(), std::back_inserter(snake_points)); // calls push_back(), head needs to come first
        return snake_points;
    }

private:
    std::pmr::vector<Point> buffer; // does it loose the statsResource when it is copied to member variable?
    int capacity;
    int back;
    int front;
};