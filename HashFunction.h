// HashFunction.h - string hash shared by both hash tables
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// AI disclosure: Claude (Anthropic) drafted this starter file on 11/29/2026
// at Chenyang's request. The group reviews, changes and explains it.
#ifndef HASHFUNCTION_H
#define HASHFUNCTION_H

#include <string>
using namespace std;

inline int HashCourseId(const string& key, int capacity)
// Pre:  capacity > 0.
// Post: Returns a bucket index in [0, capacity).
//       Polynomial hash: h = h * 31 + c for each character, so "CSC240"
//       and "CSC204" (same letters, different order) get different values.
{
    unsigned long h = 0;
    for (size_t i = 0; i < key.length(); i++)
        h = h * 31 + (unsigned char)key[i];
    return (int)(h % capacity);
}

#endif
