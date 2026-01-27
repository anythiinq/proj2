// Map.cpp

#include "Map.h"

Map::Map()
 : m_size(0)
{
    m_head = nullptr;
    m_tail = nullptr;
}

Map::Map(const Map& other)          // copy constructor
{
    m_head = nullptr;
    m_tail = nullptr;
    m_size = 0;

    Pair* o_curr = other.m_head;  // this variable iterates through the values in the original list
    Pair* curr;
    
    while (o_curr != nullptr)
    {
        Pair* n = new Pair(o_curr->m_key, o_curr->m_value, nullptr, nullptr);
        m_size++;
        
        if (m_size == 1) {
            n->prev = nullptr;
            m_head = n;
            m_tail = n;
        } else {
            n->prev = curr;
            n->prev->next = n;
            n->next = nullptr;
            m_tail = n;
        }
        
        curr = n;
        o_curr = o_curr->next;
    }
}

Map::~Map()
{
    Pair* curr = m_head;
    while (curr != nullptr)
    {
        Pair* next = curr->next;
        delete curr;
        curr = next;
    }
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
    
    if (pos == m_size || nodeAtPos(pos)->m_key != key) // not found
        return false;
    
    value = nodeAtPos(pos)->m_value;
    return true;
}

bool Map::get(int i, KeyType& key, ValueType& value) const
{
    if (i < 0  ||  i >= m_size)
        return false;
    
    key = nodeAtPos(i)->m_key;
    value = nodeAtPos(i)->m_value;

    return true;
}

void Map::swap(Map& other)
{
    int tempSize = m_size;
    m_size = other.m_size;
    other.m_size = tempSize;
    
    Pair* tempHead = m_head;
    m_head = other.m_head;
    other.m_head = tempHead;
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
    
    if (!mayInsert)
        return false;
    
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
}

Map::Pair* Map::nodeAtPos(int pos) const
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

// non-member functions reassign and merge

bool merg(const Map& m1, const Map&m2, Map& result)
{
    Map temp;        // build into temp to avoid aliasing bugs
    bool ok = true;

    KeyType k1, k2;
    ValueType v1, v2;

    // process all pairs in m1
    for (int i = 0; i < m1.size(); i++)
    {
        m1.get(i, k1, v1);

        bool foundInM2 = false;
        bool conflict = false;

        // see if k1 exists in m2
        for (int j = 0; j < m2.size(); j++)
        {
            m2.get(j, k2, v2);
            if (k1 == k2)
            {
                foundInM2 = true;
                if (v1 != v2)
                {
                    conflict = true;   // omit this key
                    ok = false;        // but keep going
                }
                break;
            }
        }

        // include if unique to m1 OR same value in both
        if (!conflict)
            temp.insert(k1, v1);
    }

    // add keys that are only in m2
    for (int j = 0; j < m2.size(); j++)
    {
        m2.get(j, k2, v2);

        // if m2 key not already in temp, it must be unique to m2
        if (!temp.contains(k2) && !m1.contains(k2))
            temp.insert(k2, v2);
    }

    // now overwrite result (clears whatever was in result before)
    result.swap(temp);
    return ok;
}

void reassign(const Map& m, Map& result)
{
    Map temp;
    
    if (m.size() == 0) {
        result.swap(temp);
        return;
    }
    
    KeyType k;
    ValueType v;
    int i;
    
    m.get(0, k, v);
    KeyType firstkey = k;
    ValueType lastvalue = v;
    
    for (i = 1; i < m.size(); i++) {
        m.get(i, k, v);
        temp.insert(k, lastvalue);
        lastvalue = v;
    }
    
    temp.insert(firstkey, lastvalue);
    result.swap(temp);                  // ensures that result and temp are different and don't refer to the same object
}
