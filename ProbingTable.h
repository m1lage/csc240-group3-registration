// ProbingTable.h - hash table of Courses using linear probing
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request; self-rebuilding (Creative Final Feature) added
// 12/1/2026. The group reviews, changes and explains it.
//
// INVARIANT: every Course in the table is stored in an OCCUPIED slot that
//   can be reached from its home slot HashCourseId(id, capacity) by moving
//   forward (wrapping around) without passing an EMPTY slot. No course ID
//   appears twice.
// Why DELETED (a "tombstone") instead of EMPTY on removal: an EMPTY slot
//   stops every search. If a removed slot became EMPTY, a course stored
//   after it in the same run could no longer be found.
//
// CREATIVE FINAL FEATURE - self-rebuilding table (from our AI conversation):
//   Search cost depends on EFFECTIVE occupancy = (length + tombstones) /
//   capacity, not on length / capacity, because searches walk through
//   DELETED slots too. Only an Insert into an EMPTY slot can raise it
//   (Remove turns OCCUPIED into DELETED, so the sum stays the same).
//   - Insert: if effective occupancy would go above MAX_EFFECTIVE (0.6),
//     rebuild first: double the size if the live courses need it,
//     otherwise rebuild at the same size just to clear tombstones.
//   - Remove: if tombstones outnumber live courses, rebuild at the same
//     size to clean up.
//   A rebuild re-inserts every live course into new arrays, so EVERY
//   Course* returned by Find before it becomes invalid. Callers must not
//   keep those pointers across an Insert or Remove.
#ifndef PROBINGTABLE_H
#define PROBINGTABLE_H

#include "Course.h"
#include "HashFunction.h"

const double MAX_EFFECTIVE = 0.6;   // rebuild above this effective occupancy

enum SlotState {EMPTY, OCCUPIED, DELETED};

class ProbingTable{
public:
    ProbingTable(int size, bool autoRebuild = true);
    // Pre:  size > 0.
    // Post: Empty table with size slots, all EMPTY. If autoRebuild is true,
    //       the table rebuilds itself as described above.

    ~ProbingTable();
    // Post: The slot arrays have been deleted.

    ProbingTable(const ProbingTable&) = delete;
    ProbingTable& operator=(const ProbingTable&) = delete;

    bool Insert(const Course& c);
    // Pre:  c.GetId() is not empty.
    // Post: If c's ID is not in the table and a free slot exists, c is
    //       stored in the first EMPTY or DELETED slot of its probe run
    //       (after a rebuild if one was needed) and true is returned;
    //       otherwise false. A rebuild invalidates earlier Course*.

    Course* Find(const string& id);
    // Post: Returns a pointer to the course with this ID, or nullptr.
    //       The pointer stays valid until the next Insert or Remove.
    //       Adds the number of slots examined to the probe counter.

    bool Remove(const string& id);
    // Post: If the course was in the table, its slot becomes DELETED and
    //       true is returned (the table may then rebuild); otherwise false.

    int GetLength() const;
    // Post: Returns the number of courses stored.

    int GetCapacity() const;
    // Post: Returns the number of slots.

    double LoadFactor() const;
    // Post: Returns length / number of slots.

    double EffectiveLoad() const;
    // Post: Returns (length + tombstones) / number of slots.

    int GetTombstones() const;
    // Post: Returns the number of DELETED slots.

    int GetRebuildCount() const;
    // Post: Returns how many times the table has rebuilt itself.

    long GetProbes() const;
    // Post: Returns the total slots examined by Find since the last reset.

    void ResetProbes();
    // Post: The probe counter is 0.
private:
    int FindSlot(const string& id);
    // Post: Returns the index of the OCCUPIED slot holding id, or -1.

    void Place(const Course& c);
    // Pre:  c's ID is not in the table and an EMPTY or DELETED slot exists.
    // Post: c is stored in the first non-OCCUPIED slot of its probe run.

    void Rebuild(int newSize);
    // Pre:  newSize > length.
    // Post: Every live course has been re-inserted into new arrays of
    //       newSize slots; there are no tombstones.

    Course* slots;
    SlotState* state;
    int capacity;
    int length;
    int tombstones;
    long probes;
    bool autoRebuild;
    int rebuildCount;
};

#endif
