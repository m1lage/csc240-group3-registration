// RegistrationDriver.cpp - course registration lookup system
// Group 3 Lab: Course Registration Lookup (CSC 240-0C3)
// Members: Wangcheng Xu, Vic Finley, Chenyang (Young) Nian
// AI disclosure: Claude (Anthropic) drafted this driver on 11/29/2026 and
// extended it on 12/1/2026 at Chenyang's request. The group reviews,
// changes and explains it.
//
// Compile: g++ -std=c++17 RegistrationDriver.cpp Course.cpp Student.cpp
//              ChainingTable.cpp ProbingTable.cpp -o registration
// Run:     ./registration            (reads courses.txt)
//          ./registration file.txt   (reads another course list)
//
// Part 1: load courses from a file, then register and drop courses for
//         students, including the edge cases from our specifications.
// Part 2: compare separate chaining and linear probing at fixed table size
//         (no resizing) and different load factors.
// Part 3: Creative Final Feature - self-maintaining tables: chaining
//         resizes by re-linking (pointers stay valid), linear probing
//         rebuilds at effective occupancy 0.6 (pointers become invalid),
//         and a churn test shows why tombstones need cleaning up.

#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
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
// Pre:  k >= 0.
// Post: Returns a generated course ID, e.g. "CSC101", "MAT101", ...;
//       k >= 100 gives IDs with a section suffix, e.g. "CSC101-2".

int LoadCourses(const string& fileName, ChainingTable& table);
// Post: Each valid line "ID capacity title" has been inserted into table.
//       Comment lines (#) and blank lines are ignored. Bad lines and
//       duplicate IDs are reported and skipped. Returns the number of
//       courses added, or -1 if the file could not be opened.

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
// Pre:  table is empty.
// Post: table holds the first n generated course IDs.

template <class Table>
void MeasureLookups(Table& table, int n, double& hitAvg, double& missAvg);
// Post: hitAvg = average probes to find each of the n stored courses;
//       missAvg = average probes for 100 IDs that are not in the table.

void ShowResult(const string& label, bool result);
// Post: Prints "label: yes" or "label: no".

void PartOneDemo(const string& fileName);
void PartTwoComparison();
void PartThreeFeature();
// Post: Each prints its part of the program's output.

int main(int argc, char* argv[])
{
    string fileName = "courses.txt";
    if (argc > 1)
        fileName = argv[1];
    PartOneDemo(fileName);
    PartTwoComparison();
    PartThreeFeature();
    return 0;
}

string MakeCourseId(int k)
{
    string id = DEPTS[k % NUM_DEPTS] + to_string(NUMBERS[(k / NUM_DEPTS) % NUM_NUMBERS]);
    if (k >= NUM_DEPTS * NUM_NUMBERS)
        id += "-" + to_string(k / (NUM_DEPTS * NUM_NUMBERS) + 1);
    return id;
}

int LoadCourses(const string& fileName, ChainingTable& table)
{
    ifstream inFile(fileName);
    if (!inFile.is_open())
        return -1;
    string line;
    int lineNumber = 0;
    int added = 0;
    while (getline(inFile, line)){
        lineNumber++;
        if (line.empty() || line[0] == '#')
            continue;
        istringstream in(line);
        string id, title, word;
        int capacity;
        if (!(in >> id >> capacity) || capacity <= 0){
            cout << "  line " << lineNumber << " skipped (bad format): "
                 << line << endl;
            continue;
        }
        while (in >> word)
            title += (title.empty() ? "" : " ") + word;
        if (table.Insert(Course(id, title, capacity)))
            added++;
        else
            cout << "  line " << lineNumber << " skipped (duplicate ID "
                 << id << ")" << endl;
    }
    return added;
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

void ShowResult(const string& label, bool result)
{
    cout << "  " << label << ": " << (result ? "yes" : "no") << endl;
}

void PartOneDemo(const string& fileName)
{
    cout << "===== Part 1: Registration (separate chaining) =====" << endl;
    ChainingTable table(TABLE_SIZE);
    cout << "Loading " << fileName << " ..." << endl;
    int added = LoadCourses(fileName, table);
    if (added < 0){
        cout << "  Could not open " << fileName
             << ". Part 1 skipped." << endl << endl;
        return;
    }
    cout << "  " << added << " courses loaded. Load factor "
         << fixed << setprecision(2) << table.LoadFactor() << endl;

    Student young(1001, "Young");
    Student wang(1002, "Wangcheng");
    Student vic(1003, "Vic");

    cout << "Registering:" << endl;
    ShowResult("Young -> CSC240", Register(young, table, "CSC240"));
    ShowResult("Young -> MAT220", Register(young, table, "MAT220"));
    ShowResult("Young -> CSC240 again (duplicate)", Register(young, table, "CSC240"));
    ShowResult("Wangcheng -> CSC240", Register(wang, table, "CSC240"));
    ShowResult("Vic -> CSC240 (capacity 2, now full)", Register(vic, table, "CSC240"));
    ShowResult("Vic -> BIO999 (no such course)", Register(vic, table, "BIO999"));

    const string six[] = {"ENG101", "ECO201", "PSY101", "HIS111", "BIO121", "ART110"};
    for (const string& id : six)
        Register(vic, table, id);
    ShowResult("Vic -> STA207 (already has 6 courses, the maximum)",
               Register(vic, table, "STA207"));
    cout << "  " << *table.Find("CSC240") << endl;

    cout << "Dropping:" << endl;
    ShowResult("Young drops MAT220", Drop(young, table, "MAT220"));
    ShowResult("Young drops PHY221 (not registered)", Drop(young, table, "PHY221"));
    cout << "  " << young << endl;

    // Ownership check: the table removes a course a student is still in.
    table.Remove("CSC240");
    cout << "Cancelling CSC240 while Young is still registered:" << endl;
    cout << "  Find(\"CSC240\") is "
         << (table.Find("CSC240") == nullptr ? "nullptr" : "found") << endl;
    cout << "  " << young << "  (an ID, not a dangling pointer)" << endl;
    ShowResult("Young drops CSC240", Drop(young, table, "CSC240"));
    cout << endl;
}

void PartTwoComparison()
{
    cout << "===== Part 2: Chaining vs linear probing (table size "
         << TABLE_SIZE << ", no resizing) =====" << endl;
    cout << "Load   Courses  | Chaining: hit  miss  longest | "
            "Probing: hit  miss" << endl;

    const int counts[] = {25, 50, 75, 90, 100};
    for (int n : counts){
        ChainingTable chain(TABLE_SIZE, false);
        ProbingTable probe(TABLE_SIZE, false);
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
            "miss = average probes for a missing ID)" << endl << endl;
}

void PartThreeFeature()
{
    cout << "===== Part 3 (Creative Final Feature): self-maintaining tables "
            "=====" << endl;

    // (a) Growth and pointer stability.
    const int GROW_TO = 300;
    ChainingTable chain(7);
    ProbingTable probe(7);
    chain.Insert(Course("CSC240", "C++ Data Structures", 30));
    probe.Insert(Course("CSC240", "C++ Data Structures", 30));
    Course* chainPtr = chain.Find("CSC240");
    Course* probePtr = probe.Find("CSC240");
    for (int k = 0; k < GROW_TO; k++){
        chain.Insert(Course(MakeCourseId(k), "Section", 30));
        probe.Insert(Course(MakeCourseId(k), "Section", 30));
    }
    cout << "(a) Start with 7 slots, insert " << GROW_TO + 1 << " courses:" << endl;
    cout << fixed << setprecision(2);
    cout << "  Chaining: " << chain.GetResizeCount() << " resizes, now "
         << chain.GetCapacity() << " buckets, load " << chain.LoadFactor()
         << ", longest chain " << chain.LongestChain() << endl;
    cout << "  Probing:  " << probe.GetRebuildCount() << " rebuilds, now "
         << probe.GetCapacity() << " slots, load " << probe.LoadFactor() << endl;
    cout << "  Course* saved before growing still points to CSC240?" << endl;
    cout << "    Chaining: " << (chain.Find("CSC240") == chainPtr
                                 ? "yes (nodes were re-linked, not copied)"
                                 : "no") << endl;
    cout << "    Probing:  " << (probe.Find("CSC240") == probePtr
                                 ? "yes"
                                 : "no  (rebuild copied every course; old "
                                   "pointer is invalid, so call Find again)")
         << endl;

    // (b) Churn: many cancellations and new sections over a "term".
    const int LIVE = 60;
    const int CHURN = 3000;
    ProbingTable noRebuild(TABLE_SIZE, false);
    ProbingTable withRebuild(TABLE_SIZE, true);
    Fill(noRebuild, LIVE);
    Fill(withRebuild, LIVE);
    for (int k = 0; k < CHURN; k++){
        string oldId = MakeCourseId(k);                // oldest live course
        string newId = MakeCourseId(k + LIVE);         // a new section
        noRebuild.Remove(oldId);
        noRebuild.Insert(Course(newId, "Section", 30));
        withRebuild.Remove(oldId);
        withRebuild.Insert(Course(newId, "Section", 30));
    }
    noRebuild.ResetProbes();
    withRebuild.ResetProbes();
    for (int k = 0; k < 100; k++){
        noRebuild.Find("XYZ" + to_string(500 + k));
        withRebuild.Find("XYZ" + to_string(500 + k));
    }
    cout << "(b) Probing table, " << LIVE << " live courses, " << CHURN
         << " cancel + add cycles:" << endl;
    cout << "  Without rebuild: " << noRebuild.GetTombstones()
         << " tombstones, effective load " << noRebuild.EffectiveLoad()
         << ", missing-ID lookup " << noRebuild.GetProbes() / 100.0
         << " probes" << endl;
    cout << "  With rebuild:    " << withRebuild.GetTombstones()
         << " tombstones, effective load " << withRebuild.EffectiveLoad()
         << ", missing-ID lookup " << withRebuild.GetProbes() / 100.0
         << " probes (" << withRebuild.GetRebuildCount() << " rebuilds)" << endl;
}
