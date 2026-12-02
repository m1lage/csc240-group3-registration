// ChainingTable.h - hash table of Courses using separate chaining
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request. The group reviews, changes and explains it.
//
// INVARIANT: every Course in the table is in the linked list (chain) at
//   buckets[HashCourseId(course.GetId(), capacity)], no course ID appears
//   twice, and length equals the total number of nodes in all chains.
// OWNERSHIP: the table owns every node. Copying is disabled (Rule of
//   Three) so two tables can never delete the same nodes.
#ifndef CHAININGTABLE_H
#define CHAININGTABLE_H

#include "Course.h"
#include "HashFunction.h"

struct CourseNode{
    Course info;
    CourseNode* next;
};

class ChainingTable{
public:
    ChainingTable(int size);
    // Pre:  size > 0 (a prime number spreads keys best).
    // Post: Empty table with size buckets.

    ~ChainingTable();
    // Post: All nodes have been deleted.

    ChainingTable(const ChainingTable&) = delete;
    ChainingTable& operator=(const ChainingTable&) = delete;

    bool Insert(const Course& c);
    // Post: If no course with c's ID is in the table, c is added at the
    //       front of its chain and true is returned; otherwise false.

    Course* Find(const string& id);
    // Post: Returns a pointer to the course with this ID, or nullptr.
    //       The pointer stays valid until that course is removed.
    //       Adds the number of nodes examined to the probe counter.

    bool Remove(const string& id);
    // Post: If the course was in the table, its node is deleted and true
    //       is returned; otherwise false.

    int GetLength() const;
    // Post: Returns the number of courses stored.

    double LoadFactor() const;
    // Post: Returns length / number of buckets.

    int LongestChain() const;
    // Post: Returns the length of the longest chain.

    long GetProbes() const;
    // Post: Returns the total nodes examined by Find since the last reset.

    void ResetProbes();
    // Post: The probe counter is 0.
private:
    CourseNode** buckets;
    int capacity;
    int length;
    long probes;
};

#endif
