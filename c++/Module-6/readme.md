# Module 6 — More about class and string

Today I learned two things: more ways to build and process a **`string`** (constructors,
`sort()`, the range-based `for`, `reverse()`), and more things a **class** can do (hold
functions, and how to copy objects that live on the heap).

Main topics:

* String constructors — five ways to create a string
* Sorting a string with `sort()`
* Range-based `for` loop — `for (char c : s)`
* `reverse()` for arrays and strings
* Reverse every word of a line (Codeforces-style problem)
* Functions inside a class
* Copying dynamic objects — `*kohli = *dhoni` vs `kohli = dhoni`

The 8 demos from this module live in `main.cpp`, each kept as a commented-out program.
This note is the theory; `main.cpp` is the code. The examples use standard headers
(`<iostream>`, `<string>`, `<algorithm>`, `<sstream>`) rather than the compiler-specific
`<bits/stdc++.h>`.

Files:

| File | Purpose |
| ---- | ------- |
| `main.cpp` | 8 demos covering this note (kept as block comments) |
| `quiz.md` | 10-question practice quiz |
| `extrapractice.cpp` | (empty — extra practice placeholder) |
| `input.txt` | empty — Demo 8 needs no input |
| `output.txt` | output of Demo 8 (`India 100`, no trailing newline) |

How to run a demo — the file is all comments, so first uncomment exactly one demo
(remove its `/*` `*/` markers and wrap the others the same way), then:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o main
./main < input.txt
```

The prebuilt `main` binary in this folder is Demo 8, which is what `input.txt` /
`output.txt` record.

---

# 1. String constructors — five ways to build a string

A **constructor** is a function inside a class that builds an object. A class can have
several constructors; the compiler picks one by the **arguments** you pass. `std::string`
ships with many forms — these five cover everyday use:

```cpp
#include <iostream>
#include <string>

int main()
{
    std::string s1 = "Hello";               // copy from literal
    std::string s2("Hello World");          // constructor form
    std::string s3("Hello World", 5);       // first 5 characters
    std::string s4(s2, 4);                  // s2 from index 4 on
    std::string s5(5, 'A');                 // five copies of 'A'

    std::cout << s1 << '\n';
    std::cout << s2 << '\n';
    std::cout << s3 << '\n';
    std::cout << s4 << '\n';
    std::cout << s5 << '\n';

    return 0;
}
```

Output:

```text
Hello
Hello World
Hello
o World
AAAAA
```

### The five forms

```text
string s = "text";      copy from a string literal
string s("text");       same thing, constructor form
string s("text", n);    first n characters of "text"
string s(other, pos);   substring of other from index pos
string s(n, 'c');       n copies of the character 'c'
```

### Important Note — `s3` counts from the start, `s4` starts at an index

- `string s3("Hello World", 5)` — **take 5 characters**, beginning at index 0 → `"Hello"`.
- `string s4(s2, 4)` — **start at index 4** of another string and keep everything after → `"o World"`.

`s4` cuts the first four characters off (`H`, `e`, `l`, `l` are dropped; `o World`
remains). `s5` is the "fill" constructor — handy for padding, and the quiz has a
question on it.

---

# 2. Sorting a string with `sort()`

A string is a sequence of characters, so `sort()` from `<algorithm>` reorders it — the
same call as for an array, using `begin()` and `end()` as the range:

```cpp
#include <algorithm>
#include <iostream>
#include <string>

int main()
{
    std::string name;
    std::cin >> name;

    std::sort(name.begin(), name.end());
    std::cout << name << '\n';

    return 0;
}
```

Input:

```text
cbda
```

Output:

```text
abcd
```

### Important Note — code order, not dictionary order

Characters sort by their ASCII/Unicode **code**, not by dictionary rules. Uppercase
letters (`A` = 65 … `Z` = 90) come **before** lowercase (`a` = 97 … `z` = 122):

```text
"Banana"  ->  "Baaann"    (B first, then the a's, then the n's)
```

### Common mistake

```cpp
sort(s.begin(), s.end() - 1);   // WRONG — drops the last character
sort(s.begin(), s.end());       // correct
```

`end()` points **one past** the last character, which is exactly the half-open range
`sort()` wants: `[begin, end)`.

---

# 3. Range-based for loop

C++11 lets you walk every element without indexes or iterators:

```cpp
for (type element : container)
```

```cpp
#include <iostream>
#include <string>

int main()
{
    std::string s;
    std::cin >> s;

    for (char c : s)
    {
        std::cout << c << '\n';
    }

    return 0;
}
```

Input:

```text
Hi
```

Output:

```text
H
i
```

### The type is the ELEMENT type

```cpp
for (char c : s)        // c is ONE character (char)
for (auto c : s)        // let the compiler decide the type
for (char& c : s)       // c is a REFERENCE — writing to c
                        // changes the string itself
```

### Important Note

Compare with the classic index loop: no `i`, no `s[i]`, no bounds to get wrong. The loop
visits each character in order — it cannot skip or overrun. When the element itself is
not needed, `for (auto c : s)` still copies; `for (auto& c : s)` avoids the copy.

---

# 4. `reverse()` for an array and for a string

`reverse(first, last)` from `<algorithm>` reverses the range `[first, last)` **in
place** — it works on arrays, strings, and any other pair of positions.

## 4.1 Reverse an array

```cpp
#include <algorithm>
#include <iostream>

int main()
{
    int n;
    std::cin >> n;

    int* arr = new int[n];
    for (int i = 0; i < n; i++)
    {
        std::cin >> arr[i];
    }

    std::reverse(arr, arr + n);

    for (int i = 0; i < n; i++)
    {
        std::cout << arr[i] << " ";
    }
    std::cout << '\n';

    delete[] arr;
    return 0;
}
```

Input:

```text
5
1 2 3 4 5
```

Output:

```text
5 4 3 2 1
```

(numbers separated by a space, including after the last one)

### Important Note — `int arr[n]` is not standard C++

The class wrote:

```cpp
int arr[n];   // variable-length array — size known only at run time
```

That is a **C99/GCC extension**. Strict ISO C++ forbids it — `g++ -pedantic` warns
*"ISO C++ forbids variable length array"*. The portable Module 2 way is
`new int[n]` / `delete[]` (shown above); `std::vector<int> arr(n);` is the modern
wrapper. The `reverse(arr, arr + n)` call itself is identical either way — it only
needs two positions.

## 4.2 Reverse a string

```cpp
#include <algorithm>
#include <iostream>
#include <string>

int main()
{
    std::string name;
    std::cin >> name;

    std::reverse(name.begin(), name.end());
    std::cout << name << '\n';

    return 0;
}
```

Input:

```text
Arpan
```

Output:

```text
naprA
```

### Important Note

The change is **permanent** — `name` itself now holds `"naprA"`. To print the reversed
text without changing the original, copy first:

```cpp
std::string temp = name;
std::reverse(temp.begin(), temp.end());
```

---

# 5. Reverse every word — a Codeforces-style problem

**Problem:** read a whole line, then reverse every word separately, keeping the words in
their original order.

```text
"hello world"  ->  "olleh dlrow"
```

This combines Module 5's `stringstream` word-splitting with `reverse()`:

```cpp
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    std::string s;
    std::getline(std::cin, s);

    std::stringstream ss(s);
    std::string word;

    ss >> word;
    std::reverse(word.begin(), word.end());
    std::cout << word;

    while (ss >> word)
    {
        std::reverse(word.begin(), word.end());
        std::cout << " " << word;
    }
    std::cout << '\n';

    return 0;
}
```

Input:

```text
hello world
```

Output:

```text
olleh dlrow
```

### How the pieces fit

```text
getline(cin, s)        read the whole line
stringstream ss(s)     stream over it
ss >> word             pull ONE word
reverse(word...)       flip that word
cout << word           print it
while (ss >> word)     same for every remaining word
```

### Important Note — edge cases

- `>>` skips extra spaces, so the output always has **single** spaces between words even
  if the input had several (`a   b  c` → `a b c`).
- An empty line produces empty output — the first `ss >> word` fails and nothing is
  printed.

---

# 6. Function inside a class

A class can hold **functions**, not just data. Here `total()` reads the object's own
members — every object gets its own copy of the data and its own call to the same
function.

```cpp
#include <iostream>
#include <string>

class Student
{
public:
    std::string name;
    int roll;
    int math;
    int english;

    Student(std::string name, int roll, int math, int english)
    {
        this->name = name;
        this->roll = roll;
        this->math = math;
        this->english = english;
    }

    void total()
    {
        std::cout << "Total marks of " << name << " = "
                  << math + english << '\n';
    }
};

int main()
{
    Student sakib("Sakib ahmed", 52, 96, 75);
    sakib.total();

    Student rakib("Rakib ahmed", 45, 99, 98);
    rakib.total();

    return 0;
}
```

Output:

```text
Total marks of Sakib ahmed = 171
Total marks of Rakib ahmed = 197
```

### How it works

- The **constructor** fills the members when the object is created (Module 3 revision).
- `this->name = name;` — the parameter `name` **shadows** the member `name`, so
  `this->` picks the member on the left and the parameter comes from the right.
- `total()` needs **no argument**: it reads the members of the object it is called on.
  `sakib.total()` prints sakib's marks, `rakib.total()` prints rakib's — same function,
  different data.

---

# 7. Copying dynamic objects — `*kohli = *dhoni`

Two heap objects, two ways to "copy" — only one copies the **data**:

```cpp
#include <iostream>
#include <string>

class Cricketer
{
public:
    int jersey;
    std::string country;

    Cricketer(std::string country, int jersey)
    {
        this->jersey = jersey;
        this->country = country;
    }
};

int main()
{
    Cricketer* dhoni = new Cricketer("India", 100);
    Cricketer* kohli = new Cricketer("India", 18);

    // kohli = dhoni;      // WRONG here: pointer copy — after
    //                     // delete dhoni, kohli's data is gone

    *kohli = *dhoni;      // value copy: kohli gets India 100

    delete dhoni;

    std::cout << kohli->country << " " << kohli->jersey;

    delete kohli;
    return 0;
}
```

Output (no trailing newline — that is what `output.txt` holds):

```text
India 100
```

## The two copies

| Write | What is copied | After `delete dhoni` |
|---|---|---|
| `kohli = dhoni;` | the **pointer** — both point at dhoni's object | `kohli` **dangles**; its data is gone |
| `*kohli = *dhoni;` | the object's **members**, into kohli's own object | `kohli` still holds `India 100` — safe |

## Step by step

```text
new Cricketer("India", 100)   dhoni's object on the heap
new Cricketer("India", 18)    kohli's object on the heap
*kohli = *dhoni;              copy country + jersey INTO kohli
                              (kohli now: India 100)
delete dhoni;                 dhoni's object freed — kohli is
                              independent, still valid
```

### Important Note — why this copy is safe here

The members are an `int` and a `std::string`, and `std::string` makes a proper copy of
its own text. If a class owned a **raw pointer** (`new char[]`), the default
member-by-member copy would share that pointer — both objects would free the same memory
later. That is the deep-copy problem shown in Module 5's `ministring.md`.

### Important Note — housekeeping

Every `new` needs its own `delete`: the code deletes **both** `dhoni` and `kohli`.
Leaking `kohli` would not change the output, but the memory would never come back.

---

# Quick Revision

- A class can have several constructors; the compiler picks by the arguments:
  `string s("text", n)` = first `n` chars, `string s(other, pos)` = from index `pos`,
  `string s(n, 'c')` = `n` copies of a character.
- `sort(s.begin(), s.end())` sorts characters by code (uppercase before lowercase);
  `end()` is one past the last — never `end() - 1`.
- `for (char c : s)` walks every element with no index; use `char&` to modify, `auto`
  to let the compiler decide.
- `reverse(first, last)` flips a range in place — arrays (`arr, arr + n`) and strings
  (`begin(), end()`) both work; the string's own value changes.
- Word-reversal problem = `getline` + `stringstream` + `reverse` per word; `>>` collapses
  extra spaces.
- A class member function uses `this->` when a parameter shadows a member, and needs no
  argument to read its own object's data.
- `*A = *B` copies object **data**; `A = B` copies the **pointer** — for two heap
  objects the pointer version leaves `A` dangling after `delete B`.
- Every `new` (and `new[]`) needs its own `delete` (`delete[]`).

---

# Important Corrections from My Original Notes

### 1. `int arr[n]` is not standard C++

The array-reverse code used a variable-length array — a C99/GCC extension that strict
ISO C++ rejects (`g++ -pedantic` warns). Use `new int[n]` + `delete[]` (Module 2) or
`std::vector<int>` instead.

### 2. "string variable declare with constructor and resize it" → first 5 characters

`string s("Hello World", 5)` does not *resize* anything — it constructs `s` with the
**first 5 characters** (`"Hello"`). There is no old value to resize.

### 3. "cut the first some character" → start AT an index

`string t(s, 4)` keeps everything **from index 4 onward** (`"o World"` for
`s = "Hello World"`). It drops the first four characters rather than "cutting some
character" — the index is where reading *begins*.

### 4. Quiz code printed two spaces, answer said one

The range-based-for quiz snippet had `cout << ch << "  ";` (two spaces) while the
expected answer is `h e l l o` (one space). Fixed the code to one space.

### 5. The ASCII-art note in the raw file was unreadable

The hand-drawn box in `main.cpp` ("Which type of data type will return that array")
was trying to say: the loop variable's type is the **element type** — `char c : s`
gives one `char` per turn. Rewritten as the type table in section 3.

---

# What to Learn Next

Directly connected to this module:

- **`std::vector`** — the container that replaces `new[]`/`delete[]` for dynamic arrays
- **Array of objects** — official Module 07: `Student arr[100]` with constructors
- **`this` lifetime and dangling pointers** — what really happens after `delete`
