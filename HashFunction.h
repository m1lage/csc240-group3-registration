// HashFunction.h - string hash and table-size helper shared by both tables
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

inline int NextPrime(int n)
// Pre:  n >= 2.
// Post: Returns the smallest prime >= n. Used when a table grows, because
//       a prime size spreads keys more evenly.
{
    if (n <= 2)
        return 2;
    if (n % 2 == 0)
        n++;
    while (true){
        bool prime = true;
        for (int d = 3; d * d <= n; d += 2){
            if (n % d == 0){
                prime = false;
                break;
            }
        }
        if (prime)
            return n;
        n += 2;
    }
}

#endif
