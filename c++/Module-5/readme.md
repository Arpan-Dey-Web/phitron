# Module 5 — String Class in C++

Today I learned how C++ handles text with the **`std::string` class** — creating strings,
measuring them, accessing and modifying characters, comparing them, walking them with
iterators, reading lines with spaces, and splitting text with `stringstream`. I also learned
the connection between a C-style character array and a C++ string.

Main topics:

* What a `string` is — a class, not a built-in type
* How `std::string` comes from a character array (`'\0'`, `sizeof` vs `size()`, `c_str()`)
* Size, length, capacity, maximum size
* `empty()`, `clear()`, `resize()`
* Element access — `[]`, `at()`, `front()`, `back()`
* Modifiers — `+=`, `append()`, `push_back()`, `pop_back()`, `=`, `assign()`, `insert()`, `erase()`, `replace()`
* Comparison — `==` and lexicographic `<`
* Iterators — `begin()`, `end()`, `auto`
* Input — `cin >>` vs `getline()` and `cin.ignore()`
* `stringstream` — reading words from a string

The 16 demos in `main.cpp` cover every method in this note, each kept as a
commented-out program. This note is the theory; `main.cpp` is the code. The examples use
standard headers (`<iostream>`, `<string>`, `<sstream>`) rather than the compiler-specific
`<bits/stdc++.h>`.

Files:

| File | Purpose |
| ---- | ------- |
| `main.cpp` | 16 demos covering this note (kept as block comments) |
| `ministring.md` | Extra: a teaching `std::string` implementation (SSO, copy/move) |
| `quiz.md` | 10-question practice quiz |
| `extrapractice.cpp` | (empty — extra practice placeholder) |
| `input.txt` | empty — Demo 1 needs no input |
| `output.txt` | output of Demo 1 |

How to run a demo — the file is all comments, so first uncomment exactly one demo
(remove its `/*` `*/` markers and wrap the others the same way), then:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o main
./main < input.txt
```

The prebuilt `main` binary in this folder is Demo 1, which is what `input.txt` /
`output.txt` record.

---

# 1. What is a string?

A **string** is a sequence of characters used to represent text:

```text
"Arpan"
"Hello World"
"Data Structure Lab"
```

C++ provides the `std::string` class in the standard library. It is **not** a built-in
fundamental type like `int`, `char`, or `double` — it is a class somebody wrote (and the
standard library ships with it), exactly like the `Student` class from Module 3, but far
more finished.

```cpp
#include <iostream>
#include <string>

int main()
{
    std::string name = "Arpan";
    std::cout << name << '\n';

    return 0;
}
```

Output:

```text
Arpan
```

### Why use `std::string` instead of a char array?

Before `std::string`, C programmers stored text in a character array:

```cpp
char name[] = "Arpan";
```

A character array has a **fixed** number of elements. If we need more room, we must make
sure the array has enough space, or create another one. `std::string` manages its own
storage: it grows when we append more characters, and we do not have to manually add or
manage the final null character in normal string operations.

```cpp
std::string name = "Arpan";
name += " Dey";

std::cout << name << '\n';
```

Output:

```text
Arpan Dey
```

### Header and namespace

The standard header for `std::string` is:

```cpp
#include <string>
```

The class belongs to the `std` namespace, so its full name is `std::string`. In small
beginner examples I can write `using namespace std;` and then just write `string`. In
larger projects, writing `std::string` explicitly makes it clearer where a name comes
from — this note uses the explicit form.

---

# 2. How does `std::string` come from a character array?

This is the important connection between C and C++.

## 2.1 A C-style string is a character array ending with `'\0'`

Consider:

```cpp
char name[] = "Arpan";
```

The compiler creates an array containing these characters:

```text
Index:   0    1    2    3    4    5
Value:  'A'  'r'  'p'  'a'  'n'  '\0'
```

The last character, `'\0'`, is the **null terminator**. It marks the end of a C-style
string. There are five visible characters, but the array needs six elements because it
also stores the terminator:

```cpp
sizeof(name) // 6, including '\0'
```

### Important Note

A C-style string is not just any `char` array. To be treated as a null-terminated C
string, it must actually contain a `'\0'` somewhere inside the accessible array — that
terminator is what gives it "string" behaviour in C functions like `strlen()`.

## 2.2 Initialize a C++ string from a character array

```cpp
char nameArray[] = "Arpan";
std::string name = nameArray;
```

What happens conceptually:

```text
C-style character array
['A', 'r', 'p', 'a', 'n', '\0']
             |
             | std::string reads characters up to '\0'
             v
std::string object
contains the text "Arpan"
```

The `std::string` constructor receives the null-terminated character sequence and copies
its text into storage managed by the string object. The resulting string has a **size of
5**; the C-style array had **6** elements because its final `'\0'` was included.

You can also initialize directly from a string literal:

```cpp
std::string name = "Arpan";
```

A string literal such as `"Arpan"` is itself a null-terminated character sequence, so the
same copy-up-to-`'\0'` process happens.

### Code — the whole conversion (Demo 2)

```cpp
#include <iostream>
#include <string>

int main()
{
    char nameArray[] = "Arpan";
    std::string name = nameArray;

    std::cout << "sizeof(nameArray) = " << sizeof(nameArray) << '\n';
    std::cout << "name.size() = " << name.size() << '\n';
    std::cout << name << '\n';

    const char* text = name.c_str();
    std::cout << text << '\n';

    name += " Dey";
    std::cout << name << '\n';

    return 0;
}
```

Output:

```text
sizeof(nameArray) = 6
name.size() = 5
Arpan
Arpan
Arpan Dey
```

`sizeof` counts the array **including** `'\0'` (6). `name.size()` counts only the text (5).

## 2.3 The two representations are not the same thing

| C-style string | C++ `std::string` |
|---|---|
| Usually stored in a `char` array | Stored and managed by a class object |
| Uses `'\0'` to mark the end | Tracks its length internally; also offers a null-terminated `c_str()` view |
| Array size is fixed after creation | Can grow and shrink through string operations |
| Programmer must avoid writing past the array | The class manages its own storage |
| Commonly handled with C functions such as `strlen()` | Has member functions such as `.size()`, `.append()`, `.erase()` |

### Important Note

`std::string` is **not** a `char[]`, and it is not created by "turning the array itself
into a class". It is a separate class object, initialized by **copying** the characters
from a C-style string or string literal.

## 2.4 Getting a C-style view with `c_str()`

Sometimes a C library function expects a null-terminated `const char*`. `std::string`
provides `.c_str()` for exactly that purpose:

```cpp
std::string name = "Arpan";
const char* text = name.c_str();
```

`text` points to a null-terminated character sequence managed by the string.

### Important Note

- Do not modify the characters through this pointer — `c_str()` gives a `const char*`.
- Do not keep the pointer after an operation that may change the string's storage
  (any modifying call can reallocate). Get a fresh `c_str()` when needed.

---

# 3. Size, length, capacity, and maximum size

These terms are related, but they do not mean the same thing.

```cpp
std::string name = "Arpan Dey";
```

### `size()` — number of characters

```cpp
std::cout << name.size() << '\n';
```

Output:

```text
9
```

The space between `Arpan` and `Dey` is also a character, so the size is 9.

### `length()` — same thing

```cpp
std::cout << name.length() << '\n';
```

For `std::string`, `size()` and `length()` return exactly the same value. (`length()`
exists because of history — some older containers used `size()` for byte counts.)

### `capacity()` — space currently allocated

```cpp
std::string text = "Hello";

std::cout << "Size: " << text.size() << '\n';
std::cout << "Capacity: " << text.capacity() << '\n';
```

Output on my machine (libstdc++):

```text
Size: 5
Capacity: 15
```

**Capacity is implementation-dependent.** It is always at least the current size, but do
not expect every compiler or standard-library implementation to report the same number.
Think of it this way:

```text
size      = characters currently used
capacity  = characters the current allocation can hold
```

### `max_size()` — the theoretical ceiling

```cpp
std::string text = "Hello";
std::cout << text.max_size() << '\n';
```

Returns the maximum number of characters this string could theoretically hold according
to the implementation and allocator (on my machine: `4611686018427387903`).

### Important Note

`max_size()` does **not** mean this much memory is currently allocated, nor that the
computer really has enough memory to create such a string. It is a limit the
implementation reports, not a promise.

### `empty()` — is it zero characters?

```cpp
std::string text = "";

if (text.empty())
{
    std::cout << "The string is empty\n";
}
```

Returns `true` when the size is 0; otherwise `false`.

### `clear()` — remove everything

```cpp
std::string text = "Hello World";
text.clear();

std::cout << text.size() << '\n';    // 0
std::cout << text.empty() << '\n';   // 1 (true — cout prints bool as 0/1)
```

After `clear()` the string is empty. Its capacity is **not** required to become zero —
clearing text does not mean the allocated storage is released.

### `resize(n)` — change the length

- If `n` is **smaller** than the current size, characters are removed from the end.
- If `n` is **larger**, new characters are appended. Without a fill character, they are
  `char{}` — the null character `'\0'`.

```cpp
std::string text = "Hello";
text.resize(3);
std::cout << text << '\n';   // Hel
```

Growing with a fill character:

```cpp
std::string text = "Hi";
text.resize(5, '!');
std::cout << text << '\n';   // Hi!!!
```

### Important Note — single quotes for a character

```cpp
text.resize(10, 'x');   // correct: 'x' is a char
text.resize(10, "x");   // WRONG: "x" is a string literal, not a char
```

### Size vs. capacity: a small mental model

```text
String:     H  e  l  l  o
            <--- size = 5 --->

Capacity:   storage currently available for at least 5 characters
```

The exact internal layout and the growth strategy are implementation details.

---

# 4. Accessing characters in a string

C++ strings use zero-based indexing, just like arrays.

```cpp
std::string name = "Arpan";
```

| Index | 0 | 1 | 2 | 3 | 4 |
|---|---|---|---|---|---|
| Character | A | r | p | a | n |

For a string of length `n`, valid indexes are `0` through `n - 1`.

### `s[index]` — access by index (no bounds check)

```cpp
std::string name = "Arpan";
std::cout << name[0] << '\n';   // A
std::cout << name[2] << '\n';   // p
```

You can also modify a character, because `s[i]` returns a **reference**:

```cpp
name[0] = 'a';
std::cout << name << '\n';      // arpan
```

### Important Note

`operator[]` does **not** perform normal bounds checking. Reading or writing an index
outside the valid range is undefined behaviour — no error, whatever memory it hits gets
used. Make sure the index is valid before using it.

### `s.at(index)` — access with bounds checking

```cpp
std::string name = "Arpan";
std::cout << name.at(2) << '\n';   // p
```

Like `[]`, `at()` can read or modify a character:

```cpp
name.at(0) = 'A';
```

The difference: `at()` **checks** the index. If it is outside the valid range, it throws
a `std::out_of_range` exception and the program stops with an error instead of touching
random memory.

### `s.front()` — first character

```cpp
std::string name = "Arpan";
std::cout << name.front() << '\n';   // A
```

The string must **not** be empty when you call `front()`.

### `s.back()` — last character

```cpp
std::string name = "Arpan";
std::cout << name.back() << '\n';    // n
```

The string must **not** be empty when you call `back()`.

### Summary table

| Access method | Purpose | Bounds behavior |
|---|---|---|
| `s[i]` | Access character at index `i` | No normal range check |
| `s.at(i)` | Access character at index `i` | Throws `std::out_of_range` for an invalid index |
| `s.front()` | First character | Requires a non-empty string |
| `s.back()` | Last character | Requires a non-empty string |

---

# 5. Modifying strings

All the methods and operators below **change** the text stored in the string.

## 5.1 `s += other` — append with `+=`

Adds the right-hand text to the end of the left-hand string.

```cpp
std::string first = "Hi";
std::string second = "Arpan";

first += second;
std::cout << first << '\n';
```

Output:

```text
HiArpan
```

It also works with a string literal: `first += " Dey";`.

`+=` concatenates; it does **not** compare the strings.

## 5.2 `s.append(other)` — append with a member function

```cpp
std::string name = "Arpan";
name.append(" Dey");

std::cout << name << '\n';
```

Output:

```text
Arpan Dey
```

For this common use, `append()` and `+=` have the same result:

```cpp
s += " text";
s.append(" text");
```

## 5.3 `s.push_back(c)` — add one character

```cpp
std::string name = "Arpan";
name.push_back('!');

std::cout << name << '\n';
```

Output:

```text
Arpan!
```

`push_back()` accepts a single `char`, so use single quotes: `'!'`.

## 5.4 `s.pop_back()` — remove the last character

```cpp
std::string name = "Arpan!";
name.pop_back();

std::cout << name << '\n';   // Arpan
```

Check first that the string is not empty — calling `pop_back()` on an empty string is
undefined behaviour:

```cpp
if (!name.empty())
{
    name.pop_back();
}
```

## 5.5 `s = other` — assignment operator

Replaces the complete old value with a new value.

```cpp
std::string name = "Arpan";
name = "Arpan Dey";

std::cout << name << '\n';
```

Output:

```text
Arpan Dey
```

## 5.6 `s.assign(other)` — assign with a member function

```cpp
std::string name = "Old value";
name.assign("New value");

std::cout << name << '\n';
```

Output:

```text
New value
```

For this common use, these have the same purpose:

```cpp
s = "New value";
s.assign("New value");
```

`assign()` has additional overloads. This one creates five `x` characters:

```cpp
s.assign(5, 'x');   // xxxxx
```

## 5.7 `s.insert(pos, text)` — insert text at a position

Inserts text **before** the character currently at index `pos`. Using `pos == s.size()`
inserts at the end.

```cpp
std::string text = "Hello World";
text.insert(5, ",");

std::cout << text << '\n';
```

Output:

```text
Hello, World
```

The original characters from position 5 onward move to make room for the inserted text.

## 5.8 `s.erase(pos, len)` — remove part of a string

Removes `len` characters starting at index `pos`.

```cpp
std::string text = "Hello, World";
text.erase(5, 1);

std::cout << text << '\n';
```

Output:

```text
Hello World
```

Here `pos = 5` is the comma's index and `len = 1` means remove one character.

### Important Note

If `len` is larger than the number of remaining characters, `erase()` removes from `pos`
to the end. The starting position must not be greater than the string's size
(`pos == size()` is legal — it simply removes nothing).

## 5.9 `s.replace(pos, len, text)` — replace part of a string

Removes `len` characters starting at `pos`, then inserts the replacement text at that
position.

```cpp
std::string text = "Hello, World";
text.replace(7, 5, "C++");

std::cout << text << '\n';
```

Output:

```text
Hello, C++
```

Here `pos = 7` is the starting index of `World`, `len = 5` removes five characters
(`World`), and `"C++"` is the replacement text.

## 5.10 Modifier summary

| Method / operator | What it does | Example |
|---|---|---|
| `s += other` | Appends text to the end | `s += "Dey";` |
| `s.append(other)` | Appends text to the end | `s.append(" Dey");` |
| `s.push_back(c)` | Adds one character | `s.push_back('!');` |
| `s.pop_back()` | Removes the last character | `s.pop_back();` |
| `s = other` | Replaces the whole string | `s = "Hello";` |
| `s.assign(other)` | Replaces the whole string | `s.assign("Hello");` |
| `s.insert(pos, text)` | Inserts text at a position | `s.insert(0, "Hi ");` |
| `s.erase(pos, len)` | Removes characters | `s.erase(0, 2);` |
| `s.replace(pos, len, text)` | Replaces a portion | `s.replace(0, 2, "Hi");` |

---

# 6. Comparing strings

The equality operator `==` compares the text stored in two strings:

```cpp
std::string first = "Arpan";
std::string second = "Arpan";

if (first == second)
{
    std::cout << "The strings are equal\n";
}
```

It compares **character contents**, not whether the two objects sit at the same memory
address.

Other comparison operators such as `<` and `>` compare strings in **lexicographical
order** — dictionary-like order, based on character codes:

```cpp
std::string word1 = "apple";
std::string word2 = "banana";

std::cout << (word1 < word2) << '\n';   // 1 — 'a' comes before 'b'
std::cout << (word1 < "Zebra") << '\n'; // 0 — 'a'(97) is NOT below 'Z'(90)
```

Output:

```text
1
0
```

### Important Note — two traps

1. **Keep at least one side a `std::string`.** Writing `"apple" < "banana"` with two raw
   literals makes the compiler compare the array **pointers** (where the text happens to
   live), not the characters — wrong answer, plus a `-Warray-compare` warning. One side
   being a `std::string` is enough to select the real string comparison.
2. **Uppercase codes are smaller than lowercase** (`'Z' = 90`, `'a' = 97`), so
   `"Zebra" < "apple"` is `true`. Lexicographic order is not dictionary order for mixed
   case — this matters in problem solving and in `sort()`.

These comparisons are what power `sort()` on containers of strings.

---

# 7. String iterators — `begin()` and `end()`

An **iterator** is an object that lets us move through the elements of a container. A
`std::string` is a container of characters, so we can use iterators to visit its
characters one by one.

```cpp
std::string name = "Arpan";
```

- `name.begin()` refers to the first character.
- `name.end()` refers to the position **one past the last character**.
- `*it` accesses the character at the iterator's current position.

```cpp
#include <iostream>
#include <string>

int main()
{
    std::string name = "Arpan";

    for (std::string::iterator it = name.begin(); it != name.end(); ++it)
    {
        std::cout << *it << '\n';
    }

    return 0;
}
```

Output:

```text
A
r
p
a
n
```

### Using `auto`

C++11 introduced `auto`, which asks the compiler to deduce the variable's type:

```cpp
for (auto it = name.begin(); it != name.end(); ++it)
{
    std::cout << *it << '\n';
}
```

This does the same thing with much less typing — the compiler works out that
`name.begin()` is a `std::string::iterator`.

### Why `!=` instead of `<`?

A string iterator supports random-access operations, so `<` can work here. But
`it != name.end()` is the more general iterator-loop pattern and also works with
containers whose iterators do not support ordering comparisons — learn it once, use it
everywhere in DSA.

### Important iterator rules

- `begin()` points to the first character when the string is not empty.
- `end()` is a boundary marker; it is **not** the last character.
- **Never dereference `end()`** with `*it` — there is no character there.
- Structural modifications (insert, erase, replace, `+=`, ...) can invalidate old
  iterators. After changing a string, do not assume an old iterator is still valid.

---

# 8. Taking input: `cin >>` vs `getline()`

### `cin >>` reads one whitespace-separated token

```cpp
std::string name;
std::cin >> name;
```

If the input is:

```text
Arpan Dey
```

then `name` receives only:

```text
Arpan
```

The extraction operator `>>` stops when it reaches whitespace (space, tab, newline).

### `getline()` reads a complete line

To read spaces as part of the text, use `std::getline()`:

```cpp
std::string fullName;
std::getline(std::cin, fullName);
```

Input:

```text
Data Structure Lab
```

The entire line is stored in `fullName`.

### Using `cin >>` before `getline()`

Consider this program:

```cpp
int n;
std::string line;

std::cin >> n;
std::getline(std::cin, line);
```

When the user enters `5` and presses Enter, `cin >> n` reads the number but **leaves the
newline character `'\n'` in the input stream**. The next `getline()` sees that newline
immediately and reads an empty line.

Fix: remove the rest of that input line before calling `getline()`.

```cpp
#include <iostream>
#include <limits>
#include <string>

int main()
{
    int n;
    std::string line;

    std::cin >> n;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, line);

    std::cout << n << '\n';
    std::cout << line << '\n';

    return 0;
}
```

Input:

```text
5
Data Structure Lab
```

Output:

```text
5
Data Structure Lab
```

### Important Note — why `numeric_limits`?

- Plain `cin.ignore()` with no arguments discards exactly **one** character. It works
  only when you know exactly one character is left (the `'\n'`).
- The `numeric_limits` form discards **everything up to and including the newline** —
  the rest of the line, whatever is there. That is the safe general pattern; it needs
  `#include <limits>`.

Same rule as Module 1 — this is just the `std::string` version of it.

---

# 9. `stringstream` — reading words from a string

A `std::stringstream` lets us use stream-style input operations on text stored in a
string. It is declared in `<sstream>`.

```text
cin          → reads from the keyboard/input stream
stringstream → reads from a string stored in memory
```

### Create a string stream

```cpp
std::string sentence = "I Am Arpan Dey";
std::stringstream ss(sentence);
```

Now `ss` can read the words from `sentence` using `>>`.

### Read words one by one (fixed count)

```cpp
std::string word;

ss >> word;
std::cout << word << '\n';

ss >> word;
std::cout << word << '\n';
```

Each extraction reads the next whitespace-separated word. This fixed number of reads is
suitable **only** when we already know how many words are present — with fewer words, a
failed read leaves `word` unchanged and the old value prints again.

### The better pattern: `while (ss >> word)`

```cpp
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    std::string sentence = "I Am Arpan Dey";
    std::stringstream ss(sentence);
    std::string word;

    while (ss >> word)
    {
        std::cout << word << '\n';
    }

    return 0;
}
```

Output:

```text
I
Am
Arpan
Dey
```

The condition `ss >> word` attempts to read the next word. It behaves as `true` when
extraction succeeds and `false` when no more word can be read, so the loop stops
automatically. This works for zero, one, four, or many words, and multiple spaces between
words are skipped — formatted extraction skips leading whitespace.

### Direction of stream operators

```cpp
ss >> word;         // extract/read from the stream INTO word
std::cout << word;  // insert/send word TO the output stream
```

Memory aid:

- `>>` extracts data **from** an input stream.
- `<<` inserts data **into** an output stream.

---

# 10. All methods from this module — reference table

| Category | Method | Meaning |
|---|---|---|
| Size/capacity | `s.size()` | Number of characters |
| Size/capacity | `s.length()` | Same result as `size()` |
| Size/capacity | `s.max_size()` | Implementation's theoretical maximum size |
| Size/capacity | `s.capacity()` | Current allocated character capacity |
| Size/capacity | `s.clear()` | Remove all characters |
| Size/capacity | `s.empty()` | Check whether the string has zero characters |
| Size/capacity | `s.resize(n)` | Change the string's size |
| Element access | `s[i]` | Access character by index, without normal bounds checking |
| Element access | `s.at(i)` | Access character by index, with bounds checking |
| Element access | `s.front()` | Access first character |
| Element access | `s.back()` | Access last character |
| Modifier | `s += other` | Append text |
| Modifier | `s.append(other)` | Append text |
| Modifier | `s.push_back(c)` | Add one character at the end |
| Modifier | `s.pop_back()` | Remove the last character |
| Modifier | `s = other` | Assign/replace the complete string |
| Modifier | `s.assign(other)` | Assign/replace the complete string |
| Modifier | `s.erase(pos, len)` | Remove a section |
| Modifier | `s.replace(pos, len, text)` | Replace a section |
| Modifier | `s.insert(pos, text)` | Insert text at a position |
| Comparison | `s == other`, `s < other` | Compare text (lexicographic for `<`) |
| Iterator | `s.begin()` | Iterator to the first character |
| Iterator | `s.end()` | Iterator one past the last character |

Each row has a runnable demo in `main.cpp` — the demo number is listed in that file's
header comment.

---

# 11. How `std::string` manages memory — connection to `ministring.md`

The attached [ministring.md](ministring.md) file contains a teaching implementation
called `MiniString`. It is **extra reading** — not required to use `std::string` in
normal programs. It connects this module to the earlier topic of dynamic memory and the
heap (Module 2).

### The basic problem

A string needs memory to store its characters. A simple implementation could allocate a
character buffer dynamically:

```cpp
char* data = new char[capacity + 1];   // +1 for the null terminator
// ... later ...
delete[] data;
```

Managing allocation, copying, and cleanup manually is error-prone. The standard
`std::string` handles those responsibilities for us.

### Short String Optimization (SSO)

`MiniString` demonstrates **Small String Optimization**:

- Short text is stored directly inside the string object in a small inline buffer.
- Longer text uses a dynamically allocated buffer on the heap.
- The implementation tracks which storage mode is active.

In that teaching implementation the inline buffer has 16 bytes — 15 ordinary characters
plus the final `'\0'`.

### Important Note

SSO is an **implementation optimization**, not a guarantee that every `std::string`
stores exactly 15 characters inline. Real standard-library implementations can use
different object layouts and thresholds. The C++ standard specifies the observable
behaviour of `std::string`, not its internal design.

### Copying and moving

`MiniString` also demonstrates two ownership ideas:

- **Deep copy** — the new object gets its own copy of the character data; changing or
  destroying one object must not corrupt the other.
- **Move** — resources are transferred from one object to another instead of copying
  every character.

A class that owns dynamic memory must manage destruction and copying correctly (the Rule
of Three/Five). For now the rule is:

> Use `std::string` for everyday C++ text. Read `ministring.md` to understand one
> possible way a string-like class stores things internally — do not assume its exact
> layout is what your compiler's `std::string` uses.

---

# 12. Common mistakes to avoid

1. **Confusing `size()` with the string itself.** `name.size()` returns a number, not
   the text.
2. **Forgetting the null terminator in C-style strings.** `char name[] = "Arpan"` has
   six array elements: five letters plus `'\0'`.
3. **Assuming `std::string` is a raw character array.** It is a class that manages its
   own storage.
4. **Using `cin >>` when the input contains spaces.** Use `getline()` for a whole line.
5. **Calling `getline()` right after formatted input without handling the leftover
   newline.** Discard the rest of the previous line first (`cin.ignore(...)`).
6. **Using double quotes for a single character.** `'x'` is a `char`, `"x"` is a string
   literal — `resize(10, "x")` does not compile.
7. **Comparing two raw string literals with `<`.** At least one side must be a
   `std::string`, or you compare pointers instead of text.
8. **Accessing invalid indexes.** Use `at()` when bounds checking is useful; otherwise
   check the index yourself.
9. **Calling `front()`, `back()`, or `pop_back()` on an empty string.** Check
   `empty()` first.
10. **Dereferencing `end()`.** It points one position after the last character.
11. **Assuming capacity is the same everywhere.** `capacity()` and `max_size()` values
    depend on the implementation.

---

# Quick Revision

- `std::string` is a standard-library class for text — include `<string>`, use
  `std::string` (or `using namespace std;` in small examples).
- A C-style string is a null-terminated `char` array. `std::string` can be initialized
  from it by **copying characters up to `'\0'`**: `sizeof` counts the terminator (6 for
  `"Arpan"`), `size()` does not (5).
- `c_str()` returns a read-only null-terminated `const char*` view for C functions.
- `size()` / `length()` = characters used; `capacity()` = currently allocated room
  (implementation-dependent); `max_size()` = reported ceiling.
- `empty()` checks for zero characters; `clear()` empties; `resize(n)` cuts or pads
  (fill char must be a `char`: `'x'` not `"x"`).
- Access with `[]` (no check), `at()` (throws `std::out_of_range`), `front()`, `back()`.
- Modify with `+=`, `append()`, `push_back()`, `pop_back()`, `=`, `assign()`,
  `insert()`, `erase()`, `replace()`.
- `==` compares text; `<` compares lexicographically — keep one side a `std::string`,
  and remember `'Z' < 'a'`.
- Iterators: `begin()` → first character, `end()` → one past the last (never dereference
  it). `auto` shortens the loop; `!=` is the general pattern.
- `cin >>` stops at whitespace; `getline()` reads the whole line; after `cin >>`, use
  `cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n')` before `getline()`.
- `stringstream ss(s); while (ss >> word)` splits text into words — `>>` reads in,
  `<<` writes out.
- `ministring.md` is optional: memory management, SSO, copying, and moving.

---

# Important Corrections from My Original Notes

### 1. `s.resize(10, "x")` does not compile

The fill argument must be a `char` — `s.resize(10, 'x')`. A string literal `"x"` is a
`const char[]`, not a `char`.

### 2. "`name.size()` — string value will print" is wrong

`name.size()` prints the **length** (a number), not the text. `std::cout << name`
prints the text.

### 3. Two raw literals compared with `<` compare pointers

`"apple" < "banana"` does not compare the characters — it compares where the compiler
put the two arrays. Keep at least one side a `std::string`. (Found while writing
Demo 11.)

### 4. A `std::string` is not a `char[]` "with class features"

It is a separate class object that **copies** characters from a C-style string or
literal. The array stays an array; the string is a new thing built from its text.

---

# What to Learn Next

Directly connected to this session:

- **`substr()` and `find()`** — extracting and searching inside strings
- **Converting between strings and numbers** — `stoi()`, `stoll()`, `to_string()`
- **Character utilities** — `isalpha()`, `isdigit()`, `tolower()`, `toupper()`
- **Array of objects** — official Module 07, where strings become class members
