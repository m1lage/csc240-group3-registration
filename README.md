# Course Registration Lookup — CSC 240 Group 3

Group Lab for Oakton College CSC 240-0C3 (C++ Data Structures), Fall 2026.
Topic 2: Hashing Techniques.

**Members:** Wangcheng Xu, Vic Finley, Chenyang (Young) Nian

## What it does

A small course registration system. Courses are stored in a hash table by
course ID; students keep a list of the course IDs they are registered for.
The program:

1. registers and drops courses for students, and
2. compares **separate chaining** and **linear probing** by counting the
   slots or nodes each lookup examines at different load factors.

## Build and run

```
g++ -std=c++17 RegistrationDriver.cpp Course.cpp Student.cpp ChainingTable.cpp ProbingTable.cpp -o registration
./registration
```

On macOS, if the compiler can't find standard headers, run
`export SDKROOT=$(xcrun --show-sdk-path)` first.

## Files

| File | What it is |
|---|---|
| `Course.h/.cpp` | One course: ID, title, capacity, seats taken |
| `Student.h/.cpp` | One student and the course IDs they're registered for |
| `HashFunction.h` | Polynomial string hash shared by both tables |
| `ChainingTable.h/.cpp` | Hash table using separate chaining (owns the Course nodes) |
| `ProbingTable.h/.cpp` | Hash table using linear probing with tombstones |
| `RegistrationDriver.cpp` | Registration demo + chaining vs. probing comparison |

## How we work (from the Group Lab spec)

- **No direct commits to `main`.** Every change goes on a feature branch,
  e.g. `feature-chaining-resize`, `fix-probing-loop-limit`.
- Open a **pull request** on GitHub and get **one teammate's review** before
  merging. The reviewer asks a "walk me through this" or "why this
  approach?" question in the PR comments.
- Commit under **your own** GitHub account.
- Pull before you start: `git checkout main && git pull`.

## AI disclosure

The starter version of every source file was drafted by Claude (Anthropic)
on 11/29/2026 at Chenyang's request; each file says so in a header comment.
Every member is responsible for being able to explain all of the code.
