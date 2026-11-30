# Module 5 — String Class in C++

> Official schedule name: **Module 05 — String Class In C++ (Nov 28)**.
> Folder is `Module-5` so the number matches the course outline
> (Module 04 was the Mid-Exam).

`string` is a **class from the standard library** — not a built-in type like
`int`. It behaves like a value: declare it with a name, fill it with text,
print it with `cout`. It knows its own size and grows by itself — no `\0`
bookkeeping in user code.

This module covers: the string type, capacity/modifier methods, iterators,
`getline()` input with spaces, and `stringstream`.

All class demos live in [`main.cpp`](main.cpp) as commented-out
(statement, code) pairs. The advanced "what is inside `std::string`"
reference implementation is split into [`ministring.md`](ministring.md).

---

## 1. String structure

### Definition

A string variable holds text. Create it by writing `string`, a name, and a
quoted value.

### Code

```cpp
string variable_Name = "value_here";
cout << variable_Name << endl;
```

### Output

```text
value_here
```

### Important Note

- `string` needs `#include <bits/stdc++.h>` (or `<string>`) and
  `using namespace std;` — it lives in the `std` namespace.
- Unlike a `char[]`, you never pre-declare a size. `"Arpan"` fits in 5
  characters today; append more tomorrow and the string resizes itself.

---

## 2. String methods — reaching them with the dot

### Definition

A **method** is a function that belongs to a class. String methods are
reached through the variable name, then a dot `.`.

### How it works

Type `name.` after a string variable and VS Code suggests the whole list of
methods. That suggestion box is your reference — no need to memorize.

### Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main()
{
    string name = "Arpan Dey";
    int total = name.size();   // 9 — the LENGTH, not the text
    cout << total << endl;

    return 0;
}
```

### Output

```text
9
```

### Important Note

`name.size()` returns **9** — the number of characters — not `"Arpan Dey"`.
`int total` stores the count.

---

## 3. Most important string methods

### Capacity

| Method | What it does |
|---|---|
| `s.size()` | returns the size of the string (`s.length()` is the same) |
| `s.max_size()` | returns the maximum size that string can hold |
| `s.capacity()` | returns current available capacity of the string |
| `s.clear()` | clear the string |
| `s.empty()` | return true/false if the string is empty |
| `s.resize(n)` | change the size of the string |

### Element access

| Method | What it does |
|---|---|
| `s[i]` | access the i-th index of the string |
| `s.at(i)` | access the i-th index of the string (with bounds checking) |
| `s.back()` | access the last element of the string |
| `s.front()` | access the first element of the string |

### Modifiers

| Method | What it does |
|---|---|
| `s += other` | append another string |
| `s.append(other)` | append another string |
| `s.push_back(c)` | add ONE character to the end |
| `s.pop_back()` | remove the last character |
| `s = other` | assign / overwrite |
| `s.assign(other)` | assign string |
| `s.erase(pos, len)` | erase characters from the string |
| `s.replace(pos, len, text)` | replace a portion of the string |
| `s.insert(pos, text)` | insert a portion at a specific position |

### Iterators

| Method | What it does |
|---|---|
| `s.begin()` | pointer-like to the first element |
| `s.end()` | pointer-like to the position AFTER the last element |

### Hack

```cpp
s.resize(10, 'x');   // grow to 10, filling new spots with 'x'
```

(Original note said `s.resize(10, "x")` — `resize` fills with a **`char`**,
so the correct call uses `'x'` in single quotes. `"x"` is a `const char*`
and does not compile here.)

---

## 4. String modifier — operator `+=`

### Statement

Strings can be modified like numbers: `+=` appends the right side to the
left side.

### Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s1 = "Hi";
    string s2 = "Arpan";
    s1 += s2;
    cout << s1 << "\n";

    return 0;
}
```

### Output

```text
HiArpan
```

### Important Note

`+=` compares nothing — it just concatenates. For comparing text use `==`,
which compares the **characters**, not the addresses.

---

## 5. String iterator

### Statement

Walk a string character by character with an iterator — the same job as an
index loop, written two ways.

### Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main()
{
    string name = "Arpan Dey";

    // first way
    for (string::iterator it = name.begin(); it < name.end(); it++)
    {
        cout << *it << endl;
    }

    // second way — auto detects the type (C++11)
    for (auto it = name.begin(); it < name.end(); it++)
    {
        cout << *it << endl;
    }

    return 0;
}
```

### Output (both loops run → the whole sequence twice)

```text
A
r
p
a
n
(space)
D
e
y
A
r
p
a
n
(space)
D
e
y
```

### Important Note

- `begin()` points at the **first** character, `end()` one **past** the last
  (so `it < end()` covers every character), `*it` reads the character under
  the iterator.
- `auto` (C++11) lets the compiler deduce the iterator type — same
  behaviour, much shorter.
- **Why iterators at all:** in DSA some containers give no index to use; the
  iterator interface is the common way to walk them.

---

## 6. Take string input with spaces

### Statement

`cin >>` stops at the first space. For a whole line use `getline()`.

### Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s;
    getline(cin, s);
    cout << s << endl;

    return 0;
}
```

### Input

```text
Data Structure Lab
```

### Output

```text
Data Structure Lab
```

---

## 7. Ignore the leftover newline — `cin.ignore()`

### Statement

After a `cin >>` of something else, the newline it leaves behind must be
dropped before `getline()`, or `getline()` reads nothing.

### Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n;
    string s;

    cin >> n;
    cin.ignore();
    getline(cin, s);

    cout << n << endl;
    cout << s << endl;

    return 0;
}
```

### Input

```text
5
Data Structure Lab
```

### Output

```text
5
Data Structure Lab
```

### Important Note — the order (same rule as Module 1)

```text
cin >> n         reads 5, leaves '\n' in the buffer
cin.ignore()     throws that '\n' away
getline(cin, s)  now reads the real line, spaces kept
```

Skipping `ignore()` would make `getline()` return an **empty string** — the
`\n` alone terminates the first line.

---

## 8. String stream

### Definition

A `stringstream` is a string you can **read from and write to** like
`cin`/`cout` — but the "input" is just a string in memory. `>>` pulls one
whitespace-separated word at a time.

### Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s;
    getline(cin, s);            // "I Am Arpan Dey"

    stringstream ss(s);
    string word;

    ss >> word;
    cout << word << endl;       // I
    ss >> word;
    cout << word << endl;       // Am
    ss >> word;
    cout << word << endl;       // Arpan
    ss >> word;
    cout << word << endl;       // Dey

    return 0;
}
```

### Input

```text
I Am Arpan Dey
```

### Output

```text
I
Am
Arpan
Dey
```

### Important Note

Four fixed reads work only because the example has exactly four words. With
**fewer** words the failed read leaves `word` unchanged and the old value
prints again — that is why the next section exists.

---

## 9. Best way to use a string stream

### Statement

Read words until the stream runs dry:

```cpp
while (ss >> word)
```

### Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s;
    getline(cin, s);

    stringstream ss(s);
    string word;

    while (ss >> word)
    {
        cout << word << endl;
    }

    return 0;
}
```

### Input

```text
I Am Arpan Dey
```

### Output

```text
I
Am
Arpan
Dey
```

### Important Note — why this is the right shape

`ss >> word` converts to **false** exactly when nothing is left, so the loop
stops by itself — works for 0, 1 or 100 words, with any spacing (`>>` skips
runs of spaces).

### Direction cheat-sheet

```text
>>  sends a value INTO a variable   (cin >> x,  ss >> word)
<<  sends a value OUT for printing  (cout << x, ss << word)
```

---

# Quick Revision

- `string` is a library **class**, not a built-in type; it self-sizes.
- Reach methods with a dot: `s.size()`, `s.empty()`, `s.push_back(c)`.
- `+=` concatenates; `==` compares text; `[]` / `at(i)` access characters.
- Iterators (`begin()`/`end()`, `auto`) walk the string — needed later for
  DSA containers without indices.
- `getline(cin, s)` reads a whole line with spaces; put `cin.ignore()`
  between `cin >>` and `getline()` to drop the leftover newline.
- `stringstream ss(s); while (ss >> word)` is the standard word-splitting
  loop; `>>` reads in, `<<` writes out.
- `resize(n, 'x')` fills with a **char**, not a string.

# Important Corrections

- `int total = name.size();` prints the **length** (`9`), not the text —
  the original comment said "string value will print", which is wrong.
- `s.resize(10, "x")` does not compile — the fill argument must be a char:
  `s.resize(10, 'x')`.

# What to Learn Next

- `string` comparison operators (`<`, `>`) and lexicographic order
- Converting between `string` and numbers (`stoi`, `to_string`)
- `substr()`, `find()` — searching inside strings
- Array of objects (official Module 07) — strings as members of a class
