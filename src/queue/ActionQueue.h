#ifndef ACTIONQUEUE_H
#define ACTIONQUEUE_H

#include <deque>
#include <vector>

// A Queue implementation demonstrating FIFO (First In, First Out) principle
// Used for key collection and usage in order
template<typename T>
class ActionQueue {
public:
    // Add element to the back of the queue (Last In)
    void Enqueue(const T& item) {
        m_queue.push_back(item);
    }

    // Remove and return element from the front of the queue (First Out)
    T Dequeue() {
        if (IsEmpty()) return T(); // Should check Empty first
        T front = m_queue.front();
        m_queue.pop_front();
        return front;
    }

    // View the front element without removing it
    T Front() const {
        if (IsEmpty()) return T();
        return m_queue.front();
    }

    // View the back element without removing it
    T Back() const {
        if (IsEmpty()) return T();
        return m_queue.back();
    }

    // Check if queue is empty
    bool IsEmpty() const {
        return m_queue.empty();
    }

    // Get number of elements in queue
    size_t Size() const {
        return m_queue.size();
    }

    // Clear all elements
    void Clear() {
        m_queue.clear();
    }

    // Get element at index (for visualization)
    T At(size_t index) const {
        if (index >= m_queue.size()) return T();
        return m_queue[index];
    }

    // Get all elements as vector (for visualization)
    std::vector<T> GetAll() const {
        return std::vector<T>(m_queue.begin(), m_queue.end());
    }

private:
    // Using deque for efficient front and back operations
    std::deque<T> m_queue;
};

#endif // ACTIONQUEUE_H
