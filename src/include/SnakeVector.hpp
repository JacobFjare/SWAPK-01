#pragma once
#include <vector>
#include "Point.hpp"

// to do: add random access (?) iterator, use std::ptrdiff_t to calculate in/decrement change
// to do: add methods so that reverse iterator of random access iterator can be used
class SnakeVector
{
public:
    // default constructor (constructing n copies of T vs. by an iterator-interval)
    SnakeVector(int n) : buffer(n + 1), capacity(n), back(0), front(0) {};

    // copy constructor
    SnakeVector(const SnakeVector &other) : buffer(other.buffer), capacity(other.capacity), back(other.back), front(other.front) {};

    // move constructor
    // copy assignemnt operator
    // move assignment operator
    // destructor

    // COMMON CONTAINER INTERFACE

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

    // SEQUENCE CONTAINER OPERATIONS

    void push_back(Point value)
    {
        if (full())
        {
            // throw error
        }
        buffer[back] = value;
        back = (back + 1) % capacity;
    }

    Point pop_front()
    {
        if (empty())
        {
            // throw error
        }
        Point last_tail = buffer[front];
        front = (front + 1) % capacity;
        return last_tail;
    }

    Point get_back() const
    {
        if (empty())
        {
            // throw error
        }
        return (back == 0) ? buffer[capacity - 1] : buffer[back - 1];
    }

    // can be used by draw - to do: use iterator instead
    std::vector<Point> get_elements() const
    {
        const auto element_count = size();
        std::vector<Point> elements;
        int buffer_index = (back + capacity - 1) % capacity;
        for (int i = 0; i < element_count; ++i)
        {
            elements.push_back(buffer[buffer_index]);
            buffer_index = (buffer_index + capacity - 1) % capacity;
        }
        return elements;
    }

private:
    std::vector<Point> buffer;
    int capacity;
    int back;
    int front;
};