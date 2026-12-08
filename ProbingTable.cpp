// ProbingTable.cpp - implementation of the linear-probing table
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request; self-rebuilding (Creative Final Feature) added
// 12/1/2026. The group reviews, changes and explains it.
#include "ProbingTable.h"

ProbingTable::ProbingTable(int size, bool autoRebuild)
{
    capacity = size;
    length = 0;
    tombstones = 0;
    probes = 0;
    rebuildCount = 0;
    this->autoRebuild = autoRebuild;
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

void ProbingTable::Place(const Course& c)
{
    int index = HashCourseId(c.GetId(), capacity);
    while (state[index] == OCCUPIED)
        index = (index + 1) % capacity;
    if (state[index] == DELETED)
        tombstones--;                      // reusing a tombstone
    slots[index] = c;
    state[index] = OCCUPIED;
    length++;
}

bool ProbingTable::Insert(const Course& c)
{
    if (c.GetId() == "" || FindSlot(c.GetId()) != -1)
        return false;                      // no empty or duplicate IDs

    // Effective occupancy if this insert used an EMPTY slot.
    double effective = (double)(length + tombstones + 1) / capacity;
    if (autoRebuild && effective > MAX_EFFECTIVE){
        if ((double)(length + 1) / capacity > MAX_EFFECTIVE / 2)
            Rebuild(NextPrime(capacity * 2));   // live courses need room
        else
            Rebuild(capacity);                  // mostly tombstones: clean up
    }
    if (length + tombstones == capacity && tombstones == 0)
        return false;                      // completely full, no rebuild
    Place(c);
    return true;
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
    if (autoRebuild && tombstones > length)
        Rebuild(capacity);                 // table is mostly garbage
    return true;
}

void ProbingTable::Rebuild(int newSize)
{
    Course* oldSlots = slots;
    SlotState* oldState = state;
    int oldCapacity = capacity;

    slots = new Course[newSize];
    state = new SlotState[newSize];
    for (int i = 0; i < newSize; i++)
        state[i] = EMPTY;
    capacity = newSize;
    length = 0;
    tombstones = 0;

    for (int i = 0; i < oldCapacity; i++)
        if (oldState[i] == OCCUPIED)
            Place(oldSlots[i]);            // copies each live course

    delete [] oldSlots;                    // every old Course* now dangles
    delete [] oldState;
    rebuildCount++;
}

int ProbingTable::GetLength() const
{
    return length;
}

int ProbingTable::GetCapacity() const
{
    return capacity;
}

double ProbingTable::LoadFactor() const
{
    return (double)length / capacity;
}

double ProbingTable::EffectiveLoad() const
{
    return (double)(length + tombstones) / capacity;
}

int ProbingTable::GetTombstones() const
{
    return tombstones;
}

int ProbingTable::GetRebuildCount() const
{
    return rebuildCount;
}

long ProbingTable::GetProbes() const
{
    return probes;
}

void ProbingTable::ResetProbes()
{
    probes = 0;
}
