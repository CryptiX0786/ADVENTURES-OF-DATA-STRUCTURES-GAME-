#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include "ChainBlock.h"
#include <vector>

// Doubly Linked List implementation for chain blocks
// Demonstrates linked list operations: insert, remove, traverse
class BlockChain
{
public:
    BlockChain() : m_head(nullptr), m_tail(nullptr), m_size(0) {}

    // Deep Copy Constructor
    BlockChain(const BlockChain &other) : m_head(nullptr), m_tail(nullptr), m_size(0)
    {
        ChainBlock *current = other.m_head;
        while (current)
        {
            Append(new ChainBlock(*current));
            current = current->next;
        }
    }

    // Assignment Operator
    BlockChain &operator=(const BlockChain &other)
    {
        if (this != &other)
        {
            Clear();
            ChainBlock *current = other.m_head;
            while (current)
            {
                Append(new ChainBlock(*current));
                current = current->next;
            }
        }
        return *this;
    }

    ~BlockChain()
    {
        Clear();
    }

    // Insert block at the end of the chain
    void Append(ChainBlock *block)
    {
        if (!block)
            return;

        if (!m_head)
        {
            // First block in chain
            m_head = block;
            m_tail = block;
            block->next = nullptr;
            block->prev = nullptr;
        }
        else
        {
            // Add to end
            m_tail->next = block;
            block->prev = m_tail;
            block->next = nullptr;
            m_tail = block;
        }
        m_size++;
    }

    // Insert block at the beginning of the chain
    void Prepend(ChainBlock *block)
    {
        if (!block)
            return;

        if (!m_head)
        {
            m_head = block;
            m_tail = block;
            block->next = nullptr;
            block->prev = nullptr;
        }
        else
        {
            block->next = m_head;
            block->prev = nullptr;
            m_head->prev = block;
            m_head = block;
        }
        m_size++;
    }

    // Insert block after a specific block
    void InsertAfter(ChainBlock *existing, ChainBlock *newBlock)
    {
        if (!existing || !newBlock)
            return;

        newBlock->next = existing->next;
        newBlock->prev = existing;

        if (existing->next)
        {
            existing->next->prev = newBlock;
        }
        else
        {
            // Inserting at tail
            m_tail = newBlock;
        }

        existing->next = newBlock;
        m_size++;
    }

    // Remove a specific block from the chain
    void Remove(ChainBlock *block)
    {
        if (!block)
            return;

        if (block->prev)
        {
            block->prev->next = block->next;
        }
        else
        {
            // Removing head
            m_head = block->next;
        }

        if (block->next)
        {
            block->next->prev = block->prev;
        }
        else
        {
            // Removing tail
            m_tail = block->prev;
        }

        delete block;
        m_size--;
    }

    // Get the head (first block)
    ChainBlock *GetHead() const
    {
        return m_head;
    }

    // Get the tail (last block)
    ChainBlock *GetTail() const
    {
        return m_tail;
    }

    // Get block by ID
    ChainBlock *FindById(int id) const
    {
        ChainBlock *current = m_head;
        while (current)
        {
            if (current->id == id)
                return current;
            current = current->next;
        }
        return nullptr;
    }

    // Activate all blocks in sequence (chain reaction)
    void ActivateChain()
    {
        ChainBlock *current = m_head;
        while (current)
        {
            current->activated = true;
            current = current->next;
        }
    }

    // Check if all blocks are activated
    bool IsFullyActivated() const
    {
        ChainBlock *current = m_head;
        while (current)
        {
            if (!current->activated)
                return false;
            current = current->next;
        }
        return true;
    }

    // Deactivate all blocks
    void DeactivateChain()
    {
        ChainBlock *current = m_head;
        while (current)
        {
            current->activated = false;
            current = current->next;
        }
    }

    // Get all blocks as a vector (for rendering)
    std::vector<ChainBlock *> GetAllBlocks() const
    {
        std::vector<ChainBlock *> blocks;
        ChainBlock *current = m_head;
        while (current)
        {
            blocks.push_back(current);
            current = current->next;
        }
        return blocks;
    }

    // Check if chain is empty
    bool IsEmpty() const
    {
        return m_head == nullptr;
    }

    // Get size of chain
    size_t Size() const
    {
        return m_size;
    }

    // Clear all blocks
    void Clear()
    {
        ChainBlock *current = m_head;
        while (current)
        {
            ChainBlock *next = current->next;
            delete current;
            current = next;
        }
        m_head = nullptr;
        m_tail = nullptr;
        m_size = 0;
    }

    // Traverse forward and return positions
    std::vector<Point> TraverseForward() const
    {
        std::vector<Point> positions;
        ChainBlock *current = m_head;
        while (current)
        {
            positions.push_back(current->position);
            current = current->next;
        }
        return positions;
    }

    // Traverse backward and return positions
    std::vector<Point> TraverseBackward() const
    {
        std::vector<Point> positions;
        ChainBlock *current = m_tail;
        while (current)
        {
            positions.push_back(current->position);
            current = current->prev;
        }
        return positions;
    }

private:
    ChainBlock *m_head;
    ChainBlock *m_tail;
    size_t m_size;
};

#endif // BLOCKCHAIN_H
