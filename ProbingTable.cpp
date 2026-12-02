// ProbingTable.cpp - implementation of the linear-probing table
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request. The group reviews, changes and explains it.
#include "ProbingTable.h"

ProbingTable::ProbingTable(int size)
{
    capacity = size;
    length = 0;
    tombstones = 0;
    probes = 0;
    slots = new Course[capacity];
    state = new SlotState[capacity];
    for (int i = 0; i < capacity; i++)
        state[i] = EMPTY;
}

ProbingTable::~ProbingTable()
{
    delete [] slots;
    delete [] state;
}

int ProbingTable::FindSlot(const string& id)
{
    int index = HashCourseId(id, capacity);
    for (int step = 0; step < capacity; step++){
        probes++;
        if (state[index] == EMPTY)
            return -1;                     // an EMPTY slot ends the run
        if (state[index] == OCCUPIED && slots[index].GetId() == id)
            return index;
        index = (index + 1) % capacity;    // DELETED: keep going
    }
    return -1;                             // checked every slot
}

bool ProbingTable::Insert(const Course& c)
{
    if (FindSlot(c.GetId()) != -1)
        return false;                      // no duplicate IDs
    int index = HashCourseId(c.GetId(), capacity);
    for (int step = 0; step < capacity; step++){
        if (state[index] != OCCUPIED){     // EMPTY or DELETED can be reused
            if (state[index] == DELETED)
                tombstones--;
            slots[index] = c;
            state[index] = OCCUPIED;
            length++;
            return true;
        }
        index = (index + 1) % capacity;
    }
    return false;                          // table is full
}

Course* ProbingTable::Find(const string& id)
{
    int index = FindSlot(id);
    if (index == -1)
        return nullptr;
    return &slots[index];
}

bool ProbingTable::Remove(const string& id)
{
    int index = FindSlot(id);
    if (index == -1)
        return false;
    state[index] = DELETED;                // tombstone, not EMPTY
    length--;
    tombstones++;
    return true;
}

int ProbingTable::GetLength() const
{
    return length;
}

double ProbingTable::LoadFactor() const
{
    return (double)length / capacity;
}

int ProbingTable::GetTombstones() const
{
    return tombstones;
}

long ProbingTable::GetProbes() const
{
    return probes;
}

void ProbingTable::ResetProbes()
{
    probes = 0;
}
