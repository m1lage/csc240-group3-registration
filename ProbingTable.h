// ProbingTable.h - hash table of Courses using linear probing
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request. The group reviews, changes and explains it.
//
// INVARIANT: every Course in the table is stored in an OCCUPIED slot that
//   can be reached from its home slot HashCourseId(id, capacity) by moving
//   forward (wrapping around) without passing an EMPTY slot. No course ID
//   appears twice.
// Why DELETED (a "tombstone") instead of EMPTY on removal: an EMPTY slot
//   stops every search. If a removed slot became EMPTY, a course stored
//   after it in the same run could no longer be found.
#ifndef PROBINGTABLE_H
#define PROBINGTABLE_H

#include "Course.h"
#include "HashFunction.h"

enum SlotState {EMPTY, OCCUPIED, DELETED};

class ProbingTable{
public:
    ProbingTable(int size);
    // Pre:  size > 0.
    // Post: Empty table with size slots, all EMPTY.

    ~ProbingTable();
    // Post: The slot arrays have been deleted.

    ProbingTable(const ProbingTable&) = delete;
    ProbingTable& operator=(const ProbingTable&) = delete;

    bool Insert(const Course& c);
    // Post: If c's ID is not in the table and a free slot exists, c is
    //       stored in the first EMPTY or DELETED slot of its probe run and
    //       true is returned; otherwise false.

    Course* Find(const string& id);
    // Post: Returns a pointer to the course with this ID, or nullptr.
    //       The pointer stays valid until that course is removed.
    //       Adds the number of slots examined to the probe counter.

    bool Remove(const string& id);
    // Post: If the course was in the table, its slot becomes DELETED and
    //       true is returned; otherwise false.

    int GetLength() const;
    // Post: Returns the number of courses stored.

    double LoadFactor() const;
    // Post: Returns length / number of slots.

    int GetTombstones() const;
    // Post: Returns the number of DELETED slots.

    long GetProbes() const;
    // Post: Returns the total slots examined by Find since the last reset.

    void ResetProbes();
    // Post: The probe counter is 0.
private:
    int FindSlot(const string& id);
    // Post: Returns the index of the OCCUPIED slot holding id, or -1.

    Course* slots;
    SlotState* state;
    int capacity;
    int length;
    int tombstones;
    long probes;
};

#endif
