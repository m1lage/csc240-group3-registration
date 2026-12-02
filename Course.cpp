// Course.cpp - implementation of class Course
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request. The group reviews, changes and explains it.
#include "Course.h"

Course::Course()
{
    id = "";
    title = "";
    capacity = 0;
    enrolled = 0;
}

Course::Course(string id, string title, int capacity)
{
    this->id = id;
    this->title = title;
    this->capacity = capacity;
    enrolled = 0;
}

string Course::GetId() const
{
    return id;
}

string Course::GetTitle() const
{
    return title;
}

int Course::GetEnrolled() const
{
    return enrolled;
}

bool Course::IsFull() const
{
    return enrolled >= capacity;
}

bool Course::AddSeat()
{
    if (IsFull())
        return false;
    enrolled++;
    return true;
}

void Course::RemoveSeat()
{
    if (enrolled > 0)
        enrolled--;
}

ostream& operator<<(ostream& out, const Course& c)
{
    out << c.id << " " << c.title << " (" << c.enrolled << "/" << c.capacity << ")";
    return out;
}
