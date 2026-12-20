#pragma once

// Nonempty playlists form a ring. Traverse exactly size nodes for a single pass.
struct PlaylistNode
{
    int id;
    PlaylistNode* prev;
    PlaylistNode* next;
};

class DoublyLinkedList
{
public:
    PlaylistNode* head = nullptr;
    PlaylistNode* tail = nullptr;
    int size = 0;

    DoublyLinkedList() = default;
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    void Append(int id)
    {
        PlaylistNode* node = new PlaylistNode{id, tail, head};
        if (tail)
        {
            tail->next = node;
            head->prev = node;
        }
        else
        {
            head = node;
            node->next = node->prev = node;
        }
        tail = node;
        ++size;
    }

    PlaylistNode* At(int position) const
    {
        if (position < 1 || position > size)
            return nullptr;
        PlaylistNode* node = head;
        for (int i = 1; i < position; ++i)
            node = node->next;
        return node;
    }

    void Remove(PlaylistNode* node)
    {
        if (!node)
            return;
        if (size == 1)
            head = tail = nullptr;
        else
        {
            node->prev->next = node->next;
            node->next->prev = node->prev;
            if (head == node)
                head = node->next;
            if (tail == node)
                tail = node->prev;
        }
        delete node;
        --size;
    }

    // Shift the intervening IDs by one place, keeping the links intact.
    bool Move(int from, int to)
    {
        PlaylistNode* node = At(from);
        if (!node || to < 1 || to > size)
            return false;
        int saved = node->id;
        while (from != to)
        {
            PlaylistNode* neighbour = from < to ? node->next : node->prev;
            node->id = neighbour->id;
            node = neighbour;
            from += from < to ? 1 : -1;
        }
        node->id = saved;
        return true;
    }

    void Clear()
    {
        while (head)
            Remove(head);
    }

    ~DoublyLinkedList() { Clear(); }
};
