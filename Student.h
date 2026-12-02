// Student.h - a student and the course IDs they are registered for
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request. The group reviews, changes and explains it.
//
// OWNERSHIP: a Student stores course IDs (strings), not Course pointers.
// The hash table owns every Course object. Because a student never holds
// a pointer into the table, removing or moving a course can never leave a
// student with a dangling pointer. The cost: every lookup from a student
// to a course goes through the hash table (expected O(1)).
#ifndef STUDENT_H
#define STUDENT_H

#include <iostream>
#include <string>
using namespace std;

const int MAX_COURSES = 6;     // most courses one student may take

class Student{
public:
    Student(int id, string name);
    // Pre:  id > 0.
    // Post: Student with no registered courses.

    int GetId() const;
    // Post: Returns the student ID.

    int GetNumCourses() const;
    // Post: Returns how many courses the student is registered for.

    string GetCourse(int i) const;
    // Pre:  0 <= i < GetNumCourses().
    // Post: Returns the i-th registered course ID.

    bool IsRegistered(const string& courseId) const;
    // Post: Returns true if courseId is in the student's list.

    bool AddCourse(const string& courseId);
    // Post: If the student is not already registered and has fewer than
    //       MAX_COURSES courses, courseId is added and true is returned;
    //       otherwise nothing changes and false is returned.

    bool DropCourse(const string& courseId);
    // Post: If courseId was in the list, it is removed (the remaining IDs
    //       keep their order) and true is returned; otherwise false.

    friend ostream& operator<<(ostream& out, const Student& s);
    // Post: Writes the student's ID, name and course IDs to out.
private:
    int id;
    string name;
    string courses[MAX_COURSES];
    int numCourses;
};

#endif
