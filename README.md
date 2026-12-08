# Course Registration Lookup — CSC 240 Group 3

Group Lab for Oakton College CSC 240-0C3 (C++ Data Structures), Fall 2026.
Topic 2: Hashing Techniques.

**Members:** Wangcheng Xu, Vic Finley, Chenyang (Young) Nian

## What it does

A small course registration system. Courses are stored in a hash table by
course ID; students keep a list of the course IDs they are registered for.
The program:

1. loads a course list from a text file, then registers and drops courses
   for students, handling the edge cases (full course, unknown course,
   duplicate registration, course limit, cancelled course);
2. compares **separate chaining** and **linear probing** by counting the
   slots or nodes each lookup examines at different load factors; and
3. **Creative Final Feature — self-maintaining tables:** chaining resizes
   by re-linking nodes (so `Course*` pointers stay valid), linear probing
   rebuilds itself when effective occupancy (live + tombstones) passes 0.6,
   and a churn test shows what happens without that rebuild.

## Build and run

```
g++ -std=c++17 RegistrationDriver.cpp Course.cpp Student.cpp ChainingTable.cpp ProbingTable.cpp -o registration
./registration              # reads courses.txt
./registration other.txt    # reads another course list
```

On macOS, if the compiler can't find standard headers, run
`export SDKROOT=$(xcrun --show-sdk-path)` first.

## Input format (`courses.txt`)

One course per line: `ID capacity title`, e.g. `CSC240 30 C++ Data Structures`.
Lines starting with `#` and blank lines are ignored. Lines with a missing or
non-numeric capacity, and duplicate IDs, are reported and skipped.

## Files

| File | What it is |
|---|---|
| `Course.h/.cpp` | One course: ID, title, capacity, seats taken |
| `Student.h/.cpp` | One student and the course IDs they're registered for |
| `HashFunction.h` | Polynomial string hash and `NextPrime` for resizing |
| `ChainingTable.h/.cpp` | Separate chaining; owns the nodes; resizes by re-linking |
| `ProbingTable.h/.cpp` | Linear probing with tombstones; rebuilds itself (CFF) |
| `RegistrationDriver.cpp` | Parts 1–3 described above |
| `courses.txt` | Sample input, including bad lines on purpose |

## How we work (from the Group Lab spec)

- **No direct commits to `main`.** Every change goes on a feature branch,
  e.g. `feature-chaining-resize`.
- Open a **pull request** on GitHub and get **one teammate's review** before
  merging. The reviewer asks a "walk me through this" or "why this
  approach?" question in the PR comments.
- Commit under **your own** GitHub account.
- Pull before you start: `git checkout main && git pull`.

## AI disclosure

The source files were drafted by Claude (Anthropic) at Chenyang's request
(starter version 11/29/2026; resize, self-rebuilding feature and file input
12/1/2026). Each file says so in a header comment. See
`GroupLab_AIDisclosure.pdf`. Every member is responsible for being able to
explain all of the code.
