// ChainingTable.cpp - implementation of the separate-chaining table
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request. The group reviews, changes and explains it.
#include "ChainingTable.h"

ChainingTable::ChainingTable(int size)
{
    capacity = size;
    length = 0;
    probes = 0;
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
    if (Find(c.GetId()) != nullptr)
        return false;                      // no duplicate IDs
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

int ChainingTable::GetLength() const
{
    return length;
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

long ChainingTable::GetProbes() const
{
    return probes;
}

void ChainingTable::ResetProbes()
{
    probes = 0;
}
