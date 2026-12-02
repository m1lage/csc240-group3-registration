// ChainingTable.cpp - implementation of the separate-chaining table
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request; resize added 12/1/2026. The group reviews,
// changes and explains it.
#include "ChainingTable.h"

ChainingTable::ChainingTable(int size, bool autoResize)
{
    capacity = size;
    length = 0;
    probes = 0;
    resizeCount = 0;
    this->autoResize = autoResize;
    buckets = new CourseNode*[capacity];
    for (int i = 0; i < capacity; i++)
        buckets[i] = nullptr;
}

ChainingTable::~ChainingTable()
{
    for (int i = 0; i < capacity; i++){
        CourseNode* current = buckets[i];
        while (current != nullptr){
            CourseNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete [] buckets;
}

bool ChainingTable::Insert(const Course& c)
{
    if (c.GetId() == "" || Find(c.GetId()) != nullptr)
        return false;                      // no empty or duplicate IDs
    if (autoResize && (double)(length + 1) / capacity > MAX_LOAD)
        Resize(NextPrime(capacity * 2));   // amortized O(1) per insert
    int index = HashCourseId(c.GetId(), capacity);
    CourseNode* newNode = new CourseNode;
    newNode->info = c;
    newNode->next = buckets[index];        // insert at front: O(1)
    buckets[index] = newNode;
    length++;
    return true;
}

Course* ChainingTable::Find(const string& id)
{
    int index = HashCourseId(id, capacity);
    for (CourseNode* current = buckets[index]; current != nullptr;
         current = current->next){
        probes++;
        if (current->info.GetId() == id)
            return &current->info;
    }
    return nullptr;
}

bool ChainingTable::Remove(const string& id)
{
    int index = HashCourseId(id, capacity);
    CourseNode* current = buckets[index];
    CourseNode* previous = nullptr;
    while (current != nullptr && current->info.GetId() != id){
        previous = current;
        current = current->next;
    }
    if (current == nullptr)
        return false;
    if (previous == nullptr)
        buckets[index] = current->next;    // removing the first node
    else
        previous->next = current->next;
    delete current;
    length--;
    return true;
}

void ChainingTable::Resize(int newSize)
{
    CourseNode** newBuckets = new CourseNode*[newSize];
    for (int i = 0; i < newSize; i++)
        newBuckets[i] = nullptr;

    for (int i = 0; i < capacity; i++){
        CourseNode* current = buckets[i];
        while (current != nullptr){
            CourseNode* nextNode = current->next;      // save before re-linking
            int index = HashCourseId(current->info.GetId(), newSize);
            current->next = newBuckets[index];         // re-link, don't copy
            newBuckets[index] = current;
            current = nextNode;
        }
    }
    delete [] buckets;                     // old bucket array only, not nodes
    buckets = newBuckets;
    capacity = newSize;
    resizeCount++;
}

int ChainingTable::GetLength() const
{
    return length;
}

int ChainingTable::GetCapacity() const
{
    return capacity;
}

double ChainingTable::LoadFactor() const
{
    return (double)length / capacity;
}

int ChainingTable::LongestChain() const
{
    int longest = 0;
    for (int i = 0; i < capacity; i++){
        int count = 0;
        for (CourseNode* p = buckets[i]; p != nullptr; p = p->next)
            count++;
        if (count > longest)
            longest = count;
    }
    return longest;
}

int ChainingTable::GetResizeCount() const
{
    return resizeCount;
}

long ChainingTable::GetProbes() const
{
    return probes;
}

void ChainingTable::ResetProbes()
{
    probes = 0;
}
