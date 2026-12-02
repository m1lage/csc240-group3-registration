// RegistrationDriver.cpp - course registration lookup system
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// Members: Wangcheng Xu, Vic Finley, Chenyang (Young) Nian
// AI disclosure: Claude (Anthropic) drafted this starter driver on
// 11/29/2026 at Chenyang's request. The group reviews, changes and
// explains it.
//
// Compile: g++ -std=c++17 RegistrationDriver.cpp Course.cpp Student.cpp
//              ChainingTable.cpp ProbingTable.cpp -o registration
//
// Part 1: register and drop courses for a student (both tables work the
//         same way from the driver's point of view).
// Part 2: compare separate chaining and linear probing: average slots or
//         nodes examined per lookup at different load factors.

#include <iostream>
#include <iomanip>
#include <string>
#include "Course.h"
#include "Student.h"
#include "ChainingTable.h"
#include "ProbingTable.h"
using namespace std;

const int TABLE_SIZE = 101;            // prime
const int NUM_DEPTS = 10;
const int NUM_NUMBERS = 10;
const string DEPTS[NUM_DEPTS] = {"CSC", "MAT", "PHY", "CHM", "ENG",
                                 "BIO", "HIS", "ECO", "PSY", "ART"};
const int NUMBERS[NUM_NUMBERS] = {101, 102, 121, 122, 201,
                                  202, 240, 250, 301, 310};

string MakeCourseId(int k);
// Pre:  0 <= k < NUM_DEPTS * NUM_NUMBERS.
// Post: Returns the k-th course ID, e.g. "CSC101", "MAT101", ...

template <class Table>
bool Register(Student& s, Table& table, const string& courseId);
// Post: If the course exists, is not full, and s can add it, s is
//       registered, the course gains one seat, and true is returned.
//       Otherwise nothing changes and false is returned.

template <class Table>
bool Drop(Student& s, Table& table, const string& courseId);
// Post: If s was registered, s is dropped and true is returned. If the
//       course still exists, it loses one seat.

template <class Table>
void Fill(Table& table, int n);
// Pre:  table is empty; n <= NUM_DEPTS * NUM_NUMBERS.
// Post: table holds the first n course IDs.

template <class Table>
void MeasureLookups(Table& table, int n, double& hitAvg, double& missAvg);
// Post: hitAvg = average probes to find each of the n stored courses;
//       missAvg = average probes for 100 IDs that are not in the table.

void PartOneDemo();
// Post: Prints a short registration demo.

void PartTwoComparison();
// Post: Prints the chaining vs linear probing comparison table.

int main()
{
    PartOneDemo();
    PartTwoComparison();
    return 0;
}

string MakeCourseId(int k)
{
    return DEPTS[k % NUM_DEPTS] + to_string(NUMBERS[k / NUM_DEPTS]);
}

template <class Table>
bool Register(Student& s, Table& table, const string& courseId)
{
    Course* c = table.Find(courseId);
    if (c == nullptr || c->IsFull() || s.IsRegistered(courseId))
        return false;
    if (!s.AddCourse(courseId))
        return false;                     // student already has MAX_COURSES
    c->AddSeat();
    return true;
}

template <class Table>
bool Drop(Student& s, Table& table, const string& courseId)
{
    if (!s.DropCourse(courseId))
        return false;
    Course* c = table.Find(courseId);
    if (c != nullptr)                     // course may have been removed
        c->RemoveSeat();
    return true;
}

template <class Table>
void Fill(Table& table, int n)
{
    for (int k = 0; k < n; k++)
        table.Insert(Course(MakeCourseId(k), "Section " + to_string(k), 30));
}

template <class Table>
void MeasureLookups(Table& table, int n, double& hitAvg, double& missAvg)
{
    table.ResetProbes();
    for (int k = 0; k < n; k++)
        table.Find(MakeCourseId(k));
    hitAvg = (double)table.GetProbes() / n;

    table.ResetProbes();
    for (int k = 0; k < 100; k++)
        table.Find("XYZ" + to_string(500 + k));   // never inserted
    missAvg = (double)table.GetProbes() / 100;
}

void PartOneDemo()
{
    cout << "===== Part 1: Registration demo (separate chaining) =====" << endl;
    ChainingTable table(TABLE_SIZE);
    table.Insert(Course("CSC240", "C++ Data Structures", 2));
    table.Insert(Course("MAT220", "Calculus I", 30));
    table.Insert(Course("STA207", "Statistics", 30));

    Student young(1001, "Young");
    Student wang(1002, "Wangcheng");
    Student vic(1003, "Vic");

    cout << boolalpha;
    cout << "Young registers CSC240: " << Register(young, table, "CSC240") << endl;
    cout << "Young registers MAT220: " << Register(young, table, "MAT220") << endl;
    cout << "Young registers CSC240 again: " << Register(young, table, "CSC240") << endl;
    cout << "Wangcheng registers CSC240: " << Register(wang, table, "CSC240") << endl;
    cout << "Vic registers CSC240 (capacity 2, full): "
         << Register(vic, table, "CSC240") << endl;
    cout << "Vic registers BIO999 (no such course): "
         << Register(vic, table, "BIO999") << endl;
    cout << *table.Find("CSC240") << endl;

    cout << "Young drops MAT220: " << Drop(young, table, "MAT220") << endl;
    cout << young << endl;

    // Ownership check: the table removes a course a student is still in.
    table.Remove("CSC240");
    cout << "After removing CSC240 from the table, Find(\"CSC240\") is "
         << (table.Find("CSC240") == nullptr ? "nullptr" : "found") << endl;
    cout << "Young still lists it (an ID, not a dangling pointer): " << young << endl;
    cout << "Young drops CSC240: " << Drop(young, table, "CSC240") << endl;
    cout << endl;
}

void PartTwoComparison()
{
    cout << "===== Part 2: Chaining vs linear probing (table size "
         << TABLE_SIZE << ") =====" << endl;
    cout << "Load   Courses  | Chaining: hit  miss  longest | "
            "Probing: hit  miss" << endl;

    const int counts[] = {25, 50, 75, 90, 100};
    for (int n : counts){
        ChainingTable chain(TABLE_SIZE);
        ProbingTable probe(TABLE_SIZE);
        Fill(chain, n);
        Fill(probe, n);

        double chainHit, chainMiss, probeHit, probeMiss;
        MeasureLookups(chain, n, chainHit, chainMiss);
        MeasureLookups(probe, n, probeHit, probeMiss);

        cout << fixed << setprecision(2)
             << setw(4) << chain.LoadFactor() << setw(9) << n << "  |"
             << setw(15) << chainHit << setw(6) << chainMiss
             << setw(9) << chain.LongestChain() << " |"
             << setw(14) << probeHit << setw(6) << probeMiss << endl;
    }
    cout << "(hit = average probes to find a stored course; "
            "miss = average probes for a missing ID)" << endl;
}
