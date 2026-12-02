// Course.h - one course section that students can register for
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// Members: Wangcheng Xu, Vic Finley, Chenyang (Young) Nian
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request. The group reviews, changes and explains it.
#ifndef COURSE_H
#define COURSE_H

#include <iostream>
#include <string>
using namespace std;

class Course{
public:
    Course();
    // Post: Empty course with id "", capacity 0, nobody enrolled.

    Course(string id, string title, int capacity);
    // Pre:  id is not empty; capacity > 0.
    // Post: Course with the given values and 0 students enrolled.

    string GetId() const;
    // Post: Returns the course ID (the hash table key), e.g. "CSC240".

    string GetTitle() const;
    // Post: Returns the course title.

    int GetEnrolled() const;
    // Post: Returns the number of students enrolled.

    bool IsFull() const;
    // Post: Returns true if enrolled == capacity.

    bool AddSeat();
    // Post: If the course is not full, enrolled is one larger and true is
    //       returned; otherwise nothing changes and false is returned.

    void RemoveSeat();
    // Post: If enrolled > 0, enrolled is one smaller.

    friend ostream& operator<<(ostream& out, const Course& c);
    // Post: Writes "CSC240 C++ Data Structures (3/30)" to out.
private:
    string id;
    string title;
    int capacity;
    int enrolled;
};

#endif
