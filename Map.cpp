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

    /*
    if (pos == m_size  ||  m_data[pos].m_key != key)  // not found
        return false;

      // Shift pairs left to replace the one erased

    for ( ; pos+1 < m_size; pos++)
        m_data[pos] = m_data[pos+1];
    m_size--;
    return true;
    */
}

bool Map::get(const KeyType& key, ValueType& value) const
{
    int pos = findFirstAtLeast(key);
    if (pos == m_size  ||  m_data[pos].m_key != key)  // not found
        return false;
    value = m_data[pos].m_value;
    return true;
}

bool Map::get(int i, KeyType& key, ValueType& value) const
{
    if (i < 0  ||  i >= m_size)
        return false;
    key = m_data[i].m_key;
    value = m_data[i].m_value;
    return true;
}

void Map::swap(Map& other)
{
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
}

int Map::findFirstAtLeast(const KeyType& key) const
{
      // Do a binary search through the array.

    int begin = 0;
    int end = m_size;
    while (begin < end)
    {
        int mid = (begin + end) / 2;
        /* You want to get to the linked list index here
        
         Pair* curr = head;
         int i = 0;
         while (curr->next != nullptr && i < mid)
         {
            curr = curr->next;
            i++;
         }
         
         And then edit the below according to a linked list
         
         if (key < curr->m_key)
            end = mid;
         else if (curr->m_key < key)
            begin = mid + 1;
         else
            return mid;
         */
        if (key < m_data[mid].m_key)
            end = mid;
        else if (m_data[mid].m_key < key)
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
    if (pos < m_size  &&  m_data[pos].m_key == key)  // found
    {
        if (mayUpdate)
            m_data[pos].m_value = value;
        return mayUpdate;
    }
    if (!mayInsert)  // not found, and not allowed to insert
        return false;
    if (m_size == DEFAULT_MAX_ITEMS)  // no room to insert
        return false;

      // Shift pairs right to make room for the one to be inserted

    for (int i = m_size; i > pos; i--)
        m_data[i] = m_data[i-1];
    m_data[pos].m_key = key;
    m_data[pos].m_value = value;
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

Pair* Map::nodeAtPos(int pos) 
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
