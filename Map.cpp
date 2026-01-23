// Map.cpp

#include "Map.h"

Map::Map()
 : m_size(0)
{}

Map::Map(const Map& other)
{
    m_size = other.m_size;
}

Map::~Map()
{
    // delete all the nodes in the linked list
}

bool Map::erase(const KeyType& key)
{
    int pos = findFirstAtLeast(key);
    
    if (pos == m_size || nodeAtPos(pos)->m_key != key)
        return false;
    
      // Shift pairs left to replace the one erased
    
    Pair* toBeErased = nodeAtPos(pos);
    if (m_head == m_tail) {           // one node
        m_head = m_tail = nullptr;
    } else if (toBeErased == m_head) {
        toBeErased->next->prev = nullptr;
        m_head = toBeErased->next;
    } else if (toBeErased == m_tail) {
        toBeErased->prev->next = nullptr;
        m_tail = toBeErased->prev;
    } else {
        toBeErased->prev->next = toBeErased->next;
        toBeErased->next->prev = toBeErased->prev;
    }
    delete toBeErased;
    m_size--;

    return true;
}

bool Map::get(const KeyType& key, ValueType& value) const
{
    int pos = findFirstAtLeast(key);
    /*
    if (pos == m_size  ||  m_data[pos].m_key != key)  // not found
        return false;
    value = m_data[pos].m_value;
    */
    return true;
}

bool Map::get(int i, KeyType& key, ValueType& value) const
{
    if (i < 0  ||  i >= m_size)
        return false;
    /*
    key = m_data[i].m_key;
    value = m_data[i].m_value;
    */
    return true;
}

void Map::swap(Map& other)
{
    /*
      // Swap elements.  Since the only elements that matter are those up to
      // m_size and other.m_size, only they have to be moved.

    int minSize = (m_size < other.m_size ? m_size : other.m_size);
    for (int k = 0; k < minSize; k++)
    {
        Pair tempPair = m_data[k];
        m_data[k] = other.m_data[k];
        other.m_data[k] = tempPair;
    }

      // If the sizes are different, assign the remaining elements from
      // the longer one to the shorter.

    if (m_size > minSize)
        for (int k = minSize; k < m_size; k++)
            other.m_data[k] = m_data[k];
    else if (other.m_size > minSize)
        for (int k = minSize; k < other.m_size; k++)
            m_data[k] = other.m_data[k];

      // Swap sizes

    int t = m_size;
    m_size = other.m_size;
    other.m_size = t;
    */
}

int Map::findFirstAtLeast(const KeyType& key) const
{
      // Do a binary search through the array.

    int begin = 0;
    int end = m_size;
    while (begin < end)
    {
        int mid = (begin + end) / 2;
        
        Pair* curr = m_head;
        int i = 0;
        while (curr->next != nullptr && i < mid)
        {
           curr = curr->next;
           i++;
        }
                
        if (key < curr->m_key)
           end = mid;
        else if (curr->m_key < key)
           begin = mid + 1;
        else
           return mid;
    }

    return begin;
}

bool Map::doInsertOrUpdate(const KeyType& key, const ValueType& value,
                           bool mayInsert, bool mayUpdate)
{
    int pos = findFirstAtLeast(key);
    if (pos < m_size && nodeAtPos(pos)->m_key == key)
    {
        if (mayUpdate)
            nodeAtPos(pos)->m_value = value;
        return mayUpdate;
    }
    
      // Shift pairs right to make room for the one to be inserted
    
    Pair* newPair = new Pair{key, value, nullptr, nullptr};
    if (m_size == 0) {
        m_head = newPair;
        m_tail = newPair;
    } else {
        Pair* curr = nodeAtPos(pos);
        
        if (pos == 0) {
            curr->prev = newPair;
            newPair->prev = nullptr;
            newPair->next = curr;
            m_head = newPair;
        } else if (pos == m_size) {
            newPair->next = nullptr;
            newPair->prev = curr;
            curr->next = newPair;
            m_tail = newPair;
        } else {
            newPair->next = curr;
            newPair->prev = curr->prev;
            curr->prev->next = newPair;
            curr->prev = newPair;
        }
        
    }
    m_size++;
    return true;
 
    /*
    code for doubly linked list insert:

    Pair* p = new Pair{key, value};
    p->next = nullptr;

    if (m_head == nullptr)
    {
        // if empty list
        p->prev = nullptr;
        m_head = p;
    } else
    {
        // change this because you need to insert it to maintain a least->greatest order
        Pair* curr = m_head;
        while (curr->next!=nullptr) {
            curr=curr->next;
        }
        
        p->prev = curr;
        curr->next = p;
    }
    
     */
}

Map::Pair* Map::nodeAtPos(int pos)
{
    Pair* curr = m_head;
    int i = 0;

    while (curr->next != nullptr && i < pos)
     {
        curr = curr->next;
        i++;
     }

    return curr;
}
