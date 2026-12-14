#pragma once
#include <vector>
#include "Draw.hpp"

// type check for elements that are stored in SnakeBody?
class SnakeBody
{
public:
    // default constructor (constructing n copies of T vs. by an iterator-interval)
    SnakeBody(int n) : buffer(n + 1), capacity(n), back(0), front(0) {};

    // copy constructor
    SnakeBody(const SnakeBody &other) : buffer(other.buffer), capacity(other.capacity), back(other.back), front(other.front) {};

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
    };

    bool empty() const
    {
        return front == back;
    };

    bool full() const
    {
        return (back + 1) % capacity == front;
    };

    // begin();
    // end();
    // operator==;
    // void swap(vector &other);

    // SEQUENCE CONTAINER OPERATIONS

    void push_back(Draw::Point value)
    {
        if (full())
        {
            // throw error
        }
        buffer[back] = value;
        back = (back + 1) % capacity;
    };

    Draw::Point pop_front()
    {
        if (empty())
        {
            // throw error
        }
        Draw::Point last_tail = buffer[front];
        front = (front + 1) % capacity;
        return last_tail;
    };

    Draw::Point get_back() const
    {
        if (empty())
        {
            // throw error
        }
        return (back == 0) ? buffer[capacity - 1] : buffer[back - 1];
    }

    // IMPLEMENTATION HINTS (SEQUENCE CONTAINERS)

    // insert(); // returns iterator to insertion point - can be used by push_back()
    // erase(); // returns iterator to next valid element or end - can be used by pop_front()

    // can be used by draw - to do: use iterator instead
    std::vector<Draw::Point> get_elements() const
    {
        const auto element_count = size();
        std::vector<Draw::Point> elements;
        int buffer_index = (back + capacity - 1) % capacity;
        for (int i = 0; i < element_count; ++i)
        {
            elements.push_back(buffer[buffer_index]);
            buffer_index = (buffer_index + capacity - 1) % capacity;
        }
        return elements;
    }

private:
    std::vector<Draw::Point> buffer;
    int capacity;
    int back;
    int front;
};