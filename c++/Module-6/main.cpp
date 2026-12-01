/*
  Module 6 — More about class and string (official Module 06)

  Every demo from the class is written as:
    1. a block comment  -> what it shows (statement, example, expected output, note)
    2. a block comment  -> the demo program, kept commented out

  All demos are kept commented out.
  To run one, remove the block-comment markers around its code
  and wrap the others the same way, then compile:

      g++ -std=c++17 -Wall -Wextra -pedantic -o main main.cpp
      ./main < input.txt

  Demos (standard headers only — no <bits/stdc++.h>):
     1. string constructors   — five ways to build a string
     2. sort() a string       — characters in ASCII order
     3. range-based for loop  — for (char c : s)
     4. reverse() an array    — with new[] / delete[] (Module 2)
     5. reverse() a string    — reverse(begin, end)
     6. reverse words         — the Codeforces-style problem
     7. function inside class — Student constructor + total()
     8. copy dynamic objects  — *kohli = *dhoni (value copy)

  input.txt / output.txt record Demo 8 (no input needed).
  The class's MiniString reference implementation is not part
  of this module — see Module 5's ministring.md.
*/


/*
=====================================================================
  Demo 1 : string constructors — five ways to build a string
=====================================================================

  Statement
    A class can have several constructors — the compiler picks
    one by the ARGUMENTS you pass. string ships with these
    common forms:

      string s = "text";        copy from a string literal
      string s("text");         same thing, constructor form
      string s("text", n);      first n characters of "text"
      string s(other, pos);     substring of other from index pos
      string s(n, 'c');         n copies of the character 'c'

  Input
    none

  Expected output
    Hello
    Hello World
    Hello
    o World
    AAAAA

  Note — line by line
        string s1 = "Hello";           s1 = "Hello"
        string s2("Hello World");      s2 = "Hello World"
        string s3("Hello World", 5);   first 5 chars -> "Hello"
        string s4(s2, 4);              s2 from index 4 -> "o World"
        string s5(5, 'A');             5 copies of 'A' -> "AAAAA"

    Watch the difference between s3 and s4:
      s3 counts characters FROM THE START (take 5),
      s4 starts AT AN INDEX in another string (from 4 on).

    s5 is the "fill" constructor — handy for padding.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 2 : sort() a string
=====================================================================

  Statement
    A string is a sequence of characters, so sort() from
    <algorithm> can reorder it — same call as for an array,
    using begin() and end() as the range.

  Input (example)
    cbda

  Expected output
    abcd

  Note
        sort(name.begin(), name.end());

    Characters sort by their ASCII/Unicode code, NOT by
    dictionary rules: uppercase letters (A=65..Z=90) come
    BEFORE lowercase (a=97..z=122), so "Banana" sorts as
    "Baaann" (the capital B first, then the three a's, then
    the two n's).

    Wrong: sort(s.begin(), s.end()-1) — that drops the last
    character from the range. end() points ONE PAST the last,
    which is exactly what sort() wants.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 3 : range-based for loop
=====================================================================

  Statement
    C++11 lets you walk every element without indexes or
    iterators:

        for (type element : container)

    The loop visits each character of the string in order.

  Input (example)
    Hi

  Expected output
    H
    i

  Note — the type is the element type
        for (char c : s)        c is ONE character (char)
        for (auto c : s)        let the compiler decide
        for (char& c : s)       c is a REFERENCE — writing to
                                it changes the string

    Compare with the classic loop: no i, no s[i], no bounds to
    get wrong. It reads every element — it cannot skip or
    overrun.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 4 : reverse() an array
=====================================================================

  Statement
    reverse(first, last) from <algorithm> reverses the range
    [first, last) IN PLACE — it works on arrays, strings, and
    any other iterator pair.

  Input (example)
    5
    1 2 3 4 5

  Expected output
    5 4 3 2 1
    (numbers separated by a space, including after the last one)

  Note — memory (Module 2 rules)
        int* arr = new int[n];   standard C++: size known at run time
        ...
        delete[] arr;            every new[] needs a delete[]

    The class wrote `int arr[n]` — a variable-length array.
    That is a C99/GCC extension; strict ISO C++ forbids it
    (g++ -pedantic warns: "ISO C++ forbids variable length
    array"). new[]/delete[] is the portable Module 2 way, and
    std::vector is the modern wrapper (next module covers
    vectors with arrays of objects).

    reverse(arr, arr + n) itself is identical either way —
    it only needs two positions.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 5 : reverse() a string
=====================================================================

  Statement
    The same reverse() call works on a string — begin() and
    end() are the two positions, and the characters between
    them get flipped.

  Input (example)
    Arpan

  Expected output
    naprA

  Note
        reverse(name.begin(), name.end());

    The change is PERMANENT — name itself now holds "naprA".
    To print the reversed text without changing the original,
    copy first: std::string temp = name; then reverse temp.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 6 : reverse words — the Codeforces-style problem
=====================================================================

  Statement
    Read a whole line, then reverse EVERY WORD separately,
    keeping the words in their original order:

        "hello world"  ->  "olleh dlrow"

    Combines Module 5's stringstream word-splitting with
    reverse().

  Input (example)
    hello world

  Expected output
    olleh dlrow

  Note — how the pieces fit
        getline(cin, s)        read the whole line
        stringstream ss(s)     stream over it
        ss >> word             pull ONE word
        reverse(word...)       flip that word
        cout << word           print it
        while (ss >> word)     same for every remaining word

    >> skips extra spaces, so the output always has single
    spaces between words even if the input had several.

    Edge case: an empty line produces empty output — the
    first ss >> word fails and nothing is printed.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 7 : function inside a class
=====================================================================

  Statement
    A class can hold FUNCTIONS, not just data. Here total()
    reads the object's own members (name, math, english) —
    every object gets its own copy of the data and its own
    call to the same function.

  Input
    none

  Expected output
    Total marks of Sakib ahmed = 171
    Total marks of Rakib ahmed = 197

  Note — constructor + this-> (Module 3 revision)
        Student(string name, ...)   parameter SHADOWS the member
        this->name = name;          this-> picks the MEMBER,
                                     the right side is the parameter

    total() needs no argument: it reads the members of the
    object it is called on — sakib.total() prints sakib's
    marks, rakib.total() prints rakib's.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 8 : copy dynamic objects — *kohli = *dhoni
=====================================================================

  Statement
    Two heap objects. Two ways to "copy" — only one copies the
    DATA:

        kohli = dhoni;    copies the POINTER (both point at
                          dhoni's object — after delete dhoni,
                          kohli dangles, its data is gone)
        *kohli = *dhoni;  copies the OBJECT's members into
                          kohli's own object (value copy)

  Input
    none

  Expected output
    India 100
    (no trailing newline — that is what output.txt holds)

  Note — what happens step by step
        new Cricketer("India", 100)   dhoni's object on the heap
        new Cricketer("India", 18)    kohli's object on the heap
        *kohli = *dhoni;              copy country + jersey INTO
                                      kohli (kohli now: India 100)
        delete dhoni;                 dhoni's object freed —
                                      kohli is independent, safe

    Why the copy is safe here: the members are an int and a
    std::string, and std::string makes a proper copy of its
    text. If a class owned a RAW pointer (new char[]), the
    default member-by-member copy would share that pointer —
    the deep-copy problem shown in Module 5's ministring.md.

    Housekeeping: delete dhoni AND delete kohli — every new
    needs its own delete, or the memory leaks.
=====================================================================
*/

/*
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
*/
