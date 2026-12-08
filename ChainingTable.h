// ChainingTable.h - hash table of Courses using separate chaining
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request; resize added 12/1/2026. The group reviews,
// changes and explains it.
//
// INVARIANT: every Course in the table is in the linked list (chain) at
//   buckets[HashCourseId(course.GetId(), capacity)], no course ID appears
//   twice, and length equals the total number of nodes in all chains.
//   With autoResize on, length / capacity stays at or below MAX_LOAD.
// OWNERSHIP: the table owns every node. Copying is disabled (Rule of
//   Three) so two tables can never delete the same nodes.
// POINTER STABILITY: Resize re-links the existing nodes into a new bucket
//   array instead of copying them, so a Course* returned by Find stays
//   valid until that course is removed, even across a resize.
#ifndef CHAININGTABLE_H
#define CHAININGTABLE_H

#include "Course.h"
#include "HashFunction.h"

const double MAX_LOAD = 1.0;   // resize when length / capacity goes above this

struct CourseNode{
    Course info;
    CourseNode* next;
};

class ChainingTable{
public:
    ChainingTable(int size, bool autoResize = true);
    // Pre:  size > 0 (a prime number spreads keys best).
    // Post: Empty table with size buckets. If autoResize is true, the
    //       table doubles (to the next prime) when the load factor would
    //       go above MAX_LOAD.

    ~ChainingTable();
    // Post: All nodes have been deleted.

    ChainingTable(const ChainingTable&) = delete;
    ChainingTable& operator=(const ChainingTable&) = delete;

    bool Insert(const Course& c);
    // Pre:  c.GetId() is not empty.
    // Post: If no course with c's ID is in the table, c is added at the
    //       front of its chain (after a resize if one was needed) and true
    //       is returned; otherwise nothing changes and false is returned.

    Course* Find(const string& id);
    // Post: Returns a pointer to the course with this ID, or nullptr.
    //       The pointer stays valid until that course is removed.
    //       Adds the number of nodes examined to the probe counter.

    bool Remove(const string& id);
    // Post: If the course was in the table, its node is deleted and true
    //       is returned; otherwise false.

    int GetLength() const;
    // Post: Returns the number of courses stored.

    int GetCapacity() const;
    // Post: Returns the number of buckets.

    double LoadFactor() const;
    // Post: Returns length / number of buckets.

    int LongestChain() const;
    // Post: Returns the length of the longest chain.

    int GetResizeCount() const;
    // Post: Returns how many times the table has resized.

    long GetProbes() const;
    // Post: Returns the total nodes examined by Find since the last reset.

    void ResetProbes();
    // Post: The probe counter is 0.
private:
    void Resize(int newSize);
    // Pre:  newSize > 0.
    // Post: Every node has been re-linked into a new array of newSize
    //       buckets; no node was copied or moved in memory.

    CourseNode** buckets;
    int capacity;
    int length;
    long probes;
    bool autoResize;
    int resizeCount;
};

#endif
