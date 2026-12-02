// Student.cpp - implementation of class Student
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request. The group reviews, changes and explains it.
#include "Student.h"

Student::Student(int id, string name)
{
    this->id = id;
    this->name = name;
    numCourses = 0;
}

int Student::GetId() const
{
    return id;
}

int Student::GetNumCourses() const
{
    return numCourses;
}

string Student::GetCourse(int i) const
{
    return courses[i];
}

bool Student::IsRegistered(const string& courseId) const
{
    for (int i = 0; i < numCourses; i++)
        if (courses[i] == courseId)
            return true;
    return false;
}

bool Student::AddCourse(const string& courseId)
{
    if (numCourses == MAX_COURSES || IsRegistered(courseId))
        return false;
    courses[numCourses] = courseId;
    numCourses++;
    return true;
}

bool Student::DropCourse(const string& courseId)
{
    for (int i = 0; i < numCourses; i++){
        if (courses[i] == courseId){
            for (int j = i; j < numCourses - 1; j++)   // shift left
                courses[j] = courses[j + 1];
            numCourses--;
            return true;
        }
    }
    return false;
}

ostream& operator<<(ostream& out, const Student& s)
{
    out << "Student " << s.id << " (" << s.name << "): ";
    if (s.numCourses == 0)
        out << "no courses";
    for (int i = 0; i < s.numCourses; i++)
        out << s.courses[i] << (i < s.numCourses - 1 ? ", " : "");
    return out;
}
