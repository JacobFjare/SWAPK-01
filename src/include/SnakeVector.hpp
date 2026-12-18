#pragma once
#include <vector>
#include "Point.hpp"

// iterator
class SnakeVectorIterator
{
public:
private:
};
class SnakeVector
{
public:
    // default constructor (constructing n copies of T vs. by an iterator-interval)
    SnakeVector(int n) : buffer(n), capacity(n), back(0), front(0) {};

    // rule of zero - SnakeVector doesn't manage memory

    // COMMON CONTAINER INTERFACE

    // REQUIRED

    // use reverse iterator to match implementation for SnakeList
    auto begin() {}

    // use reverse iterator to match implementation for SnakeList
    auto end() {}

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

    // OPTIONAL

    bool full() const
    {
        return (back + 1) % capacity == front;
    }

    // SEQUENCE CONTAINER OPERATIONS

    // REQUIRED

    // would normally return iterator to insertion point - can be used by push_back()
    // here it is used as a shared interface with SnakeList
    void insert(const Point &p)
    {
        push_back(p);
    }

    // would normally return iterator to next valid element or end - can be used by pop_front()
    // here it is used as a shared interface with SnakeList
    void erase()
    {
        pop_front();
    }

    // OPTIONAL
    void push_back(const Point &value)
    {
        if (full())
        {
            // throw error
        }
        buffer[back] = value;
        back = (back + 1) % capacity;
    }

    void pop_front()
    {
        if (empty())
        {
            // throw error
        }
        front = (front + 1) % capacity;
    }

    /*bool contains_point(const Point &fruit_point)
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
    }*/

private:
    std::vector<Point> buffer;
    int capacity;
    int back;
    int front;
};