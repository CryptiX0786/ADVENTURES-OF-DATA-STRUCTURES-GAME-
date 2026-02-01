#ifndef TIMESTACK_H
#define TIMESTACK_H

#include <vector>
#include <deque>
#include "GameState.h"

// A wrapper around a container to provide Stack functionality
// with specific features for our Time-Loop mechanism.
class TimeStack {
public:
    void Push(const GameState& state) {
        m_stack.push_back(state);
    }

    GameState Pop() {
        if (IsEmpty()) return GameState(); // Should check Empty first
        GameState top = m_stack.back();
        m_stack.pop_back();
        return top;
    }

    GameState Peek() const {
        if (IsEmpty()) return GameState();
        return m_stack.back();
    }

    bool IsEmpty() const {
        return m_stack.empty();
    }

    size_t Size() const {
        return m_stack.size();
    }

    // Special feature: Get the entire history for debug or advanced mechanics
    const std::vector<GameState>& GetHistory() const {
        return m_stack;
    }

private:
    // Using vector as underlying container for cache locality and random access if needed later
    std::vector<GameState> m_stack;
};

#endif // TIMESTACK_H
