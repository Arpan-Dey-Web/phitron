# Module 7 — Array of objects

Today I learned what an **array of objects** is — an array whose elements are complete
objects — and the three things you usually do with one: read and print it, find the
minimum/maximum by some member, and sort it by a member.

Main topics:

* Array of objects — `Student arr[]`, access members with `arr[i].name`
* Minimum / maximum of an array of objects — running best with a sentinel
* Sorting an array of objects — `sort(arr, arr + n, cmp)` with a comparison function

The 4 demos from this module live in `main.cpp`, each kept as a commented-out program.
This note is the theory; `main.cpp` is the code. The examples use standard headers
(`<iostream>`, `<string>`, `<algorithm>`, `<climits>`) rather than the compiler-specific
`<bits/stdc++.h>`.

Files:

| File | Purpose |
| ---- | ------- |
| `main.cpp` | 4 demos covering this note (kept as block comments) |
| `input.txt` | input of Demo 4 (6 students, single-word names) |
| `output.txt` | output of Demo 4 (sorted by marks, ascending) |
| `quiz.md` | (empty — quiz placeholder) |
| `extrapractice.cpp` | (empty — extra practice placeholder) |

How to run a demo — the file is all comments, so first uncomment exactly one demo
(remove its `/*` `*/` markers and wrap the others the same way), then:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o main
./main < input.txt
```

The prebuilt `main` binary in this folder is Demo 4, which is what `input.txt` /
`output.txt` record.

---

# 1. Array of objects — read and print n students

An **array of objects** is an array whose *elements* are objects. Here every slot of
`arr[]` holds one complete `Student`, so `arr[i].name` is the name of the i-th student,
`arr[i].roll` is its roll, and so on:

```cpp
#include <iostream>
#include <string>

class Student
{
public:
    std::string name;
    int roll;
    int marks;
};

int main()
{
    int n;
    std::cin >> n;

    Student* arr = new Student[n];
    for (int i = 0; i < n; i++)
    {
        std::cin >> arr[i].name >> arr[i].roll >> arr[i].marks;
    }

    for (int i = 0; i < n; i++)
    {
        std::cout << arr[i].name << " "
                  << arr[i].roll << " "
                  << arr[i].marks << '\n';
    }

    delete[] arr;
    return 0;
}
```

Input:

```text
3
Arpan 15 68
Rakib 20 48
Sakib 25 60
```

Output:

```text
Arpan 15 68
Rakib 20 48
Sakib 25 60
```

### How it works

```text
new Student[n]           n empty Student objects, side by side
cin >> arr[i].name ...   fill the i-th object directly
arr[i].name              member access through the array element
delete[] arr             free ALL n objects at once
```

### Important Note — no constructor in the loop

The class asked: why not write a constructor and call it inside the loop? Because then
every iteration would need temporary variables (`name`, `roll`, `marks`) just to pass as
arguments — assigning `arr[i].name`, `arr[i].roll`, `arr[i].marks` directly does the same
job with less code. A constructor still earns its place when all fields are known at
creation time (like `Student s("Arpan", 15, 68);`).

### Important Note — `cin >> name` reads one word

`cin >> name` **stops at the first space**, which is why the sample names are single
words. A name like `Arpan Dey` cannot be read this way: `cin` would take `Arpan`, then
try to parse `Dey` as the roll number and fail. Names with spaces need `getline()`,
which reads the whole line — and then the input layout must change (name on its own
line) so `roll` and `marks` are not swallowed as part of the name.

### Important Note — `Student arr[n]` is not standard C++

The class wrote a VLA (`Student arr[n]` — size known only at run time). That is a
C99/GCC extension; strict ISO C++ forbids it and `g++ -pedantic` warns. These demos use
`new Student[n]` / `delete[]` instead (Module 2's way); `std::vector<Student> arr(n);`
is the modern wrapper.

---

# 2. Minimum marks — array of objects

**Problem:** given `n` students, print the student with the smallest marks.

**Idea — running minimum:** keep the best student found so far in `mn`. Start
`mn.marks` at `INT_MAX` (`<climits>`) — larger than any real marks — so the **first**
student always replaces it. Then one loop: whenever `arr[i].marks` is smaller than the
current best, copy the **whole object**:

```cpp
#include <climits>
#include <iostream>
#include <string>

class Student
{
public:
    std::string name;
    int roll;
    int marks;
};

int main()
{
    int n;
    std::cin >> n;

    Student* arr = new Student[n];
    for (int i = 0; i < n; i++)
    {
        std::cin >> arr[i].name >> arr[i].roll >> arr[i].marks;
    }

    Student mn;
    mn.marks = INT_MAX;
    for (int i = 0; i < n; i++)
    {
        if (arr[i].marks < mn.marks)
        {
            mn = arr[i];
        }
    }

    std::cout << mn.name << " " << mn.roll << " " << mn.marks << '\n';

    delete[] arr;
    return 0;
}
```

Input:

```text
3
Arpan 15 68
Rakib 20 48
Sakib 25 60
```

Output:

```text
Rakib 20 48
```

### Step by step

```text
mn.marks = INT_MAX
arr[0] 68 < INT_MAX  -> mn = Arpan 15 68
arr[1] 48 < 68       -> mn = Rakib 20 48
arr[2] 60 < 48? no   -> mn stays Rakib 20 48
print mn
```

### Important Note

- `mn = arr[i]` copies **every member** at once — no need to copy `name`, `roll`,
  `marks` one by one.
- The sentinel guarantees `mn` is fully assigned before it is printed (`n >= 1` in the
  constraints). If `n` could be `0`, printing `mn` would show garbage.

---

# 3. Maximum marks — array of objects

The mirror of section 2: same running-maximum pattern, only the pieces flip — the
sentinel is `INT_MIN` (smaller than any real marks) and the comparison is `>`:

```cpp
#include <climits>
#include <iostream>
#include <string>

class Student
{
public:
    std::string name;
    int roll;
    int marks;
};

int main()
{
    int n;
    std::cin >> n;

    Student* arr = new Student[n];
    for (int i = 0; i < n; i++)
    {
        std::cin >> arr[i].name >> arr[i].roll >> arr[i].marks;
    }

    Student mx;
    mx.marks = INT_MIN;
    for (int i = 0; i < n; i++)
    {
        if (arr[i].marks > mx.marks)
        {
            mx = arr[i];
        }
    }

    std::cout << mx.name << " " << mx.roll << " " << mx.marks << '\n';

    delete[] arr;
    return 0;
}
```

Input:

```text
3
Arpan 15 68
Rakib 20 48
Sakib 25 60
```

Output:

```text
Arpan 15 68
```

### Important Note — swap both pieces together

- `INT_MAX` with `>` would never find a maximum; `INT_MIN` with `<` would never find a
  minimum. The sentinel and the comparison belong together.
- Swap only the operator and you get the other demo — min and max are the same loop
  with two characters changed.

---

# 4. Sort array of objects — `sort(arr, arr + n, cmp)`

**Problem:** print all `n` students sorted by marks, smallest first.

**Idea — a comparison function:** `std::sort` must know *which member* decides the
order. `cmp(l, r)` returns `true` when `l` should come **before** `r`. Here "before"
means smaller marks, so one line does it:

```cpp
#include <algorithm>
#include <iostream>
#include <string>

class Student
{
public:
    std::string name;
    int roll;
    int marks;
};

bool cmp(const Student& l, const Student& r)
{
    return l.marks < r.marks;
}

int main()
{
    int n;
    std::cin >> n;

    Student* arr = new Student[n];
    for (int i = 0; i < n; i++)
    {
        std::cin >> arr[i].name >> arr[i].roll >> arr[i].marks;
    }

    std::sort(arr, arr + n, cmp);

    for (int i = 0; i < n; i++)
    {
        std::cout << arr[i].name << " "
                  << arr[i].roll << " "
                  << arr[i].marks << '\n';
    }

    delete[] arr;
    return 0;
}
```

Input (recorded in `input.txt`):

```text
6
Arpan 15 68
Rakib 20 48
Sakib 25 60
sifat 24 92
rifat 23 95
eifat 17 86
```

Output (recorded in `output.txt`):

```text
Rakib 20 48
Sakib 25 60
Arpan 15 68
eifat 17 86
sifat 24 92
rifat 23 95
```

### How it works

```text
cmp(l, r)        true  -> l should come BEFORE r
return l.marks < r.marks   smaller marks comes first (ascending)
sort(arr, arr+n, cmp)      sorts IN PLACE: [arr, arr+n)
```

### Important Note

- `cmp` takes `const Student&` — passing by value would copy every `Student`
  (string included) on each comparison. The class wrote `cmp(Student l, Student r)`;
  `const&` does the same job without the copies.
- For **descending** order, write `l.marks > r.marks` instead.
- `std::sort` does not promise to keep the original order of students with **equal**
  marks — `std::stable_sort` does.
- The class's original `if (l.marks < r.marks) return true; else return false;` is
  exactly `return l.marks < r.marks;` — the one-liner is the same logic.

---

# Quick Revision

- Array of objects: `arr[i].member` reaches into the i-th object; `new Student[n]` +
  `delete[]` instead of the non-standard VLA `Student arr[n]`.
- Running minimum: sentinel `INT_MAX` + `<`; running maximum: `INT_MIN` + `>` — swap
  both together or the loop finds nothing.
- `mn = arr[i]` copies the whole object (all members) in one statement.
- `cin >> name` reads one word; names with spaces need `getline` and a different input
  layout.
- `sort(arr, arr + n, cmp)` sorts in place; `cmp` returns `true` when the first
  argument should come first — one line: `return l.marks < r.marks;`.
- `const Student&` in `cmp` avoids copying objects during comparisons.

---

# Important Corrections from My Original Notes

### 1. "if name is written without space then it will take the name with space as well"

The original comment mixed up the two cases. Correct behaviour: `cin >> arr[i].name`
takes **only the first word** (stops at the space); `getline(cin, arr[i].name)` takes
the **whole line** — which is only usable as a name if `roll` and `marks` are on the
next line(s), otherwise `getline` swallows them too.

### 2. The `cin.ignore()` + `getline` combination in my raw notes was untested

After `cin >> n` the newline stays in the buffer, and `cin.ignore()` discards it — that
part is right. But with the recorded input format (`Arpan 15 68` on one line) `getline`
would read `Arpan 15 68` as the *name* and everything after breaks. The demos use
`cin >>`, which matches the recorded input.

### 3. VLA `Student arr[n]` is not standard C++

Same correction as Module 6: a variable-length array is a GCC extension; strict ISO C++
rejects it (`g++ -pedantic` warns). Demos use `new Student[n]` / `delete[]`.

### 4. `cmp(Student l, Student r)` copies every student

Passing objects by value copies their `string` members on every comparison. The demos
use `const Student&` — same result, no copies.

### 5. `<bits/stdc++.h>` replaced with standard headers

The raw file used the GCC-only `<bits/stdc++.h>` with `using namespace std;`. Each demo
now includes only what it uses (`<iostream>`, `<string>`, `<algorithm>`, `<climits>`)
and writes `std::` explicitly.

---

# What to Learn Next

Directly connected to this module:

- **Constructors for arrays of objects** — filling `arr[i]` at creation time instead of
  assigning members one by one
- **`std::vector`** — the container that replaces `new[]` / `delete[]`
- **Sorting by several keys** — what to return from `cmp` when marks tie (roll as
  tiebreaker)
- **`std::stable_sort` vs `std::sort`** — keeping equal elements in original order
