/*
  Module 5 — String Class in C++ (official Module 05)

  Every demo from the class is written as:
    1. a block comment  -> what it shows (statement, example, expected output, note)
    2. a block comment  -> the demo program, kept commented out

  All demos are kept commented out.
  To run one, remove the block-comment markers around its code
  and wrap the others the same way, then compile:

      g++ -std=c++17 -Wall -Wextra -pedantic -o main main.cpp
      ./main < input.txt

  Demos (standard headers only — no <bits/stdc++.h>):
     1. what is a string        — declare, print, grow with +=
     2. string from char array  — sizeof vs size(), c_str()
     3. size() / length()
     4. capacity() / max_size() — implementation-dependent values
     5. empty() / clear()
     6. resize()                — shrink and grow with fill
     7. element access          — [], at(), front(), back()
     8. append modifiers        — +=, append(), push_back(), pop_back()
     9. assign                  — =, assign(), assign(n, c)
    10. insert / erase / replace
    11. comparison              — == and lexicographic <
    12. iterators               — string::iterator and auto
    13. cin >> vs getline()     — >> stops at the space
    14. cin >> + ignore + getline()  — the full input pattern
    15. stringstream            — fixed number of reads
    16. stringstream            — while (ss >> word)

  input.txt / output.txt record Demo 1 (no input needed).
  The class's MiniString reference implementation lives in
  ministring.md.
*/


/*
=====================================================================
  Demo 1 : what is a string
=====================================================================

  Statement
    string is a CLASS from the standard library — not a built-in
    type like int. It behaves like a value: declare it with a
    name, fill it with text, print it with cout. It can grow
    with += without any size bookkeeping.

  Input
    none

  Expected output
    Arpan
    Arpan Dey

  Note
        std::string variable_Name = "value_here";
        std::cout << variable_Name << '\n';

    Needs #include <string> (and <iostream> for cout).
    Unlike a char[], the string knows its own size and grows
    by itself — no \\0 bookkeeping in user code.
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string name = "Arpan";
    std::cout << name << '\n';

    name += " Dey";
    std::cout << name << '\n';

    return 0;
}
*/


/*
=====================================================================
  Demo 2 : how a string comes from a character array
=====================================================================

  Statement
    A C-style string is a char array ending with '\0'. The
    std::string constructor copies characters up to that '\0',
    so the array keeps its terminator but the string counts
    only the real characters.

  Input
    none

  Expected output
    sizeof(nameArray) = 6
    name.size() = 5
    Arpan
    Arpan
    Arpan Dey

  Note — the two representations
        char nameArray[] = "Arpan";   // 6 elements: 5 chars + '\0'
        std::string name = nameArray; // size() 5 — copies up to '\0'

    sizeof counts the array INCLUDING the '\0' (6).
    name.size() counts only the text (5).

    name.c_str() hands back a null-terminated const char* view
    for C functions such as strlen(). Do not modify through it,
    and do not keep it across operations that may reallocate
    the string.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 3 : size() and length()
=====================================================================

  Statement
    Ask a string how long it is. size() and length() return the
    same number of characters.

  Input
    none

  Expected output
    9
    9

  Note
        name.size()    number of characters (9 for "Arpan Dey")
        name.length()  exactly the same value

    The space between "Arpan" and "Dey" counts as one character.
    The method is reached with a DOT after the variable —
    VS Code suggests the whole list after the dot.
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string name = "Arpan Dey";

    std::cout << name.size() << '\n';     // 9 — the LENGTH, not the text
    std::cout << name.length() << '\n';   // 9 — same thing

    return 0;
}
*/


/*
=====================================================================
  Demo 4 : capacity() and max_size()
=====================================================================

  Statement
    size is what the string uses; capacity is what the current
    allocation can hold; max_size is the implementation's
    theoretical ceiling.

  Input
    none

  Expected output (this machine, libstdc++ — IMPLEMENTATION-DEPENDENT)
    Size: 5
    Capacity: 15
    Max size: 4611686018427387903

  Note — do not memorize these numbers
        s.size()       characters currently used (5)
        s.capacity()   characters the current storage can hold
        s.max_size()   the most characters this implementation allows

    capacity() >= size() always, but the exact value depends on
    the standard library — another compiler may print something
    else. max_size() does NOT mean this much memory is already
    allocated or that the machine can really hold it.
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string text = "Hello";

    std::cout << "Size: " << text.size() << '\n';
    std::cout << "Capacity: " << text.capacity() << '\n';
    std::cout << "Max size: " << text.max_size() << '\n';

    return 0;
}
*/


/*
=====================================================================
  Demo 5 : empty() and clear()
=====================================================================

  Statement
    empty() answers "are there zero characters?" with a bool.
    clear() removes every character.

  Input
    none

  Expected output
    0
    0
    1

  Note
        text.empty()  true when the string holds0 characters
        text.clear()  remove all characters (capacity may stay)

    cout prints bool as 0/1 unless std::boolalpha is set.
    After clear() the string is empty but its storage is NOT
    required to be released — clearing is not the same as
    freeing memory.
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string text = "Hello World";

    std::cout << text.empty() << '\n';   // 0 — not empty yet

    text.clear();

    std::cout << text.size() << '\n';    // 0 — no characters left
    std::cout << text.empty() << '\n';   // 1 — true, now it IS empty

    return 0;
}
*/


/*
=====================================================================
  Demo 6 : resize()
=====================================================================

  Statement
    resize(n) forces a new length: shorter cuts characters off
    the end, longer appends fill characters (\\0 by default).

  Input
    none

  Expected output
    Hel
    Hi!!!

  Note — the two directions
        text.resize(3);        "Hello" -> "Hel"   (cut)
        text.resize(5, '!');   "Hi"    -> "Hi!!!" (grow + fill)

    The fill argument is a CHAR: resize(10, 'x') is correct.
    resize(10, "x") does not compile — "x" is a string literal.
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string text = "Hello";
    text.resize(3);
    std::cout << text << '\n';        // Hel

    std::string s2 = "Hi";
    s2.resize(5, '!');
    std::cout << s2 << '\n';          // Hi!!!

    return 0;
}
*/


/*
=====================================================================
  Demo 7 : element access — [], at(), front(), back()
=====================================================================

  Statement
    Read (and change) single characters four ways. Indexes start
    at 0; valid indexes are 0 .. size()-1.

  Input
    none

  Expected output
    A
    p
    A
    n
    arpan

  Note — the four accessors
        s[i]        fast, NO bounds check
        s.at(i)     same result, CHECKS the index
        s.front()   first character (string must not be empty)
        s.back()    last character  (string must not be empty)

    at() throws std::out_of_range for an invalid index — the
    program stops with an error instead of reading garbage.
    [] on an invalid index is undefined behaviour: no check,
    whatever memory it hits gets used.

    s[0] = 'a' also shows that both s[i] and s.at(i) return a
    REFERENCE — assignment through them modifies the string.
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string name = "Arpan";

    std::cout << name[0] << '\n';       // A
    std::cout << name.at(2) << '\n';    // p  (checked access)
    std::cout << name.front() << '\n';  // A  (first character)
    std::cout << name.back() << '\n';   // n  (last character)

    name[0] = 'a';
    std::cout << name << '\n';          // arpan — modified in place

    return 0;
}
*/


/*
=====================================================================
  Demo 8 : append modifiers — +=, append(), push_back(), pop_back()
=====================================================================

  Statement
    Grow and shrink a string one piece at a time: += and
    append() add text, push_back() adds exactly one character,
    pop_back() removes the last one.

  Input
    none

  Expected output
    HiArpan
    HiArpan Dey
    Arpan Dey
    Arpan Dey!
    Arpan Dey

  Note
        s1 += s2          append a string (same as s1.append(s2))
        s.append(" Dey")  append a string
        s.push_back('!')  add ONE char  — single quotes!
        s.pop_back()      remove the last char

    push_back() takes a char ('!'), append() takes a string
    (" Dey"). Check !s.empty() before pop_back() — calling it
    on an empty string is undefined behaviour.
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string first = "Hi";
    std::string second = "Arpan";

    first += second;
    std::cout << first << '\n';         // HiArpan

    first += " Dey";
    std::cout << first << '\n';         // HiArpan Dey

    std::string name = "Arpan";
    name.append(" Dey");
    std::cout << name << '\n';          // Arpan Dey

    name.push_back('!');
    std::cout << name << '\n';          // Arpan Dey!

    if (!name.empty())
    {
        name.pop_back();
    }
    std::cout << name << '\n';          // Arpan Dey

    return 0;
}
*/


/*
=====================================================================
  Demo 9 : assign — operator= and assign()
=====================================================================

  Statement
    Replace the WHOLE content of a string. = is the operator
    form; assign() is the member-function form (and has an
    extra overload that fills with one character).

  Input
    none

  Expected output
    Arpan Dey
    New value
    xxxxx

  Note
        s = "New value";        replace everything
        s.assign("New value");  same result
        s.assign(5, 'x');       replace with five 'x' characters

    Both = and assign() work for the common case — pick one
    style and stay consistent. assign(5, 'x') is the char-fill
    overload: count first, fill character second.
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string name = "Arpan";

    name = "Arpan Dey";
    std::cout << name << '\n';          // Arpan Dey

    name.assign("New value");
    std::cout << name << '\n';          // New value

    name.assign(5, 'x');
    std::cout << name << '\n';          // xxxxx

    return 0;
}
*/


/*
=====================================================================
  Demo 10 : insert(), erase(), replace()
=====================================================================

  Statement
    Edit a string in the middle: insert() puts text BEFORE a
    position, erase() removes a run of characters, replace()
    swaps a run of characters for new text.

  Input
    none

  Expected output
    Hello, World
    Hello World
    Hello, C++

  Note — one index each time
        text.insert(5, ",");           before index 5
        text.erase(5, 1);              from index 5, remove 1 char
        text.replace(7, 5, "C++");     from index 7, remove 5 chars,
                                        put "C++" there

    All original characters from the position onward shift to
    make room. erase() with len past the end just removes to
    the end. The starting position must not be greater than
    size() — pos == size() is legal (insert appends, erase
    removes nothing).
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string text = "Hello World";

    text.insert(5, ",");
    std::cout << text << '\n';          // Hello, World

    text.erase(5, 1);
    std::cout << text << '\n';          // Hello World

    std::string text2 = "Hello, World";
    text2.replace(7, 5, "C++");
    std::cout << text2 << '\n';         // Hello, C++

    return 0;
}
*/


/*
=====================================================================
  Demo 11 : comparison — == and lexicographic <
=====================================================================

  Statement
    == compares the TEXT character by character, not the
    addresses. < orders strings like a dictionary: by character
    code, one position at a time.

  Input
    none

  Expected output
    1
    0
    1
    0

  Note
        first == second     true when every character matches
        word1 < word2       true — 'a' comes before 'b'
        word1 < "Zebra"     false — 'a'(97) is NOT below 'Z'(90)

    cout prints bool as 0/1.

    Two important traps:
    1. "apple" < "banana" written with two RAW literals compares
       array POINTERS (where the compiler put them), not the
       text — wrong answer, plus a -Warray-compare warning.
       Keep at least one side a std::string so the string
       comparison runs.
    2. Uppercase letters have SMALLER codes than lowercase
       (Z=90, a=97), so "Zebra" sorts BEFORE "apple" —
       lexicographic order is not dictionary order for mixed
       case.

    These comparisons power sort() on containers of strings.
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string first = "Arpan";
    std::string second = "Arpan";

    std::cout << (first == second) << '\n';      // 1 — same text
    std::cout << (first == "Dey") << '\n';       // 0 — different

    // both sides should be std::string (or one side) — with two
    // raw literals the compiler compares array POINTERS, not text
    std::string word1 = "apple";
    std::string word2 = "banana";

    std::cout << (word1 < word2) << '\n';        // 1 — a before b
    std::cout << (word1 < "Zebra") << '\n';      // 0 — 'a'(97) > 'Z'(90)

    return 0;
}
*/


/*
=====================================================================
  Demo 12 : string iterators
=====================================================================

  Statement
    Walk a string character by character with an iterator — the
    same job as an index loop, written two ways.

  Input
    none

  Expected output (BOTH loops run, so the whole sequence twice)
    A
    r
    p
    a
    n
    A
    r
    p
    a
    n

  Note — the two spellings
        for (std::string::iterator it = s.begin(); it != s.end(); ++it)
        for (auto it = s.begin(); it != s.end(); ++it)

    begin() points at the FIRST character, end() one PAST the
    last (a boundary marker — never dereference it), *it reads
    the character under the iterator.

    auto (C++11) lets the compiler deduce the iterator type —
    same behaviour, much shorter.

    Why iterators at all: in DSA some containers give no index
    to use; the iterator interface is the common way to walk
    them. Use != in the condition — it is the general pattern
    that works for every container.
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string name = "Arpan";

    // first way — the explicit iterator type
    for (std::string::iterator it = name.begin(); it != name.end(); ++it)
    {
        std::cout << *it << '\n';
    }

    // second way — auto detects the type (C++11)
    for (auto it = name.begin(); it != name.end(); ++it)
    {
        std::cout << *it << '\n';
    }

    return 0;
}
*/


/*
=====================================================================
  Demo 13 : cin >> vs getline()
=====================================================================

  Statement
    cin >> reads one whitespace-separated token and stops at
    the space. getline() reads the rest of the line — leading
    space included.

  Input (example)
    Arpan Dey

  Expected output
    Arpan
    [ Dey]

  Note — watch the space inside the brackets
        std::cin >> word;             "Arpan" — stops at the space
        std::getline(std::cin, line); " Dey"  — from there to '\n'

    getline() does NOT skip leading whitespace, so line starts
    with the space that >> left behind. The brackets in the
    output just make that space visible.

    Rule of thumb: >> for single words, getline() for whole
    lines with spaces.
=====================================================================
*/

/*
#include <iostream>
#include <string>

int main()
{
    std::string word;
    std::string line;

    std::cin >> word;               // stops at the first space
    std::getline(std::cin, line);   // reads the rest of the line

    std::cout << word << '\n';
    std::cout << '[' << line << "]\n";

    return 0;
}
*/


/*
=====================================================================
  Demo 14 : cin >> + ignore + getline() — the full input pattern
=====================================================================

  Statement
    After cin >> reads a number, the newline it leaves in the
    buffer must be discarded — otherwise getline() reads an
    empty line. Discard the WHOLE rest of the line, not just
    one character.

  Input (example)
    5
    Data Structure Lab

  Expected output
    5
    Data Structure Lab

  Note — the order (same rule as Module 1)
        std::cin >> n;        reads 5, leaves '\n' in the buffer
        std::cin.ignore(      throw away everything up to and
            std::numeric_limits<std::streamsize>::max(), '\n');
                              including that '\n'
        std::getline(...)      now reads the real line, spaces kept

    Needs #include <limits> for numeric_limits.

    Plain cin.ignore() (no arguments) throws away exactly ONE
    character — it works only when you know exactly one char
    is left. The numeric_limits form is the safe general
    pattern: it cleans the rest of the line whatever is there.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 15 : stringstream — fixed number of reads
=====================================================================

  Statement
    A stringstream is a string you can READ FROM like cin —
    but the "input" is just text in memory. >> pulls one
    whitespace-separated word at a time.

  Input
    none (the sentence is inside the program)

  Expected output
    I
    Am
    Arpan
    Dey

  Note — where the words go
        std::stringstream ss(sentence);  ss streams over the text
        ss >> word;                      sends the NEXT word into word
        std::cout << word << '\n';       print it

    Needs #include <sstream>.

    Four fixed reads work only because the sentence has exactly
    four words. With fewer words the failed read leaves word
    unchanged and the old value prints again — that is why
    Demo 16 exists.
=====================================================================
*/

/*
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    std::string sentence = "I Am Arpan Dey";
    std::stringstream ss(sentence);
    std::string word;

    ss >> word;
    std::cout << word << '\n';       // I
    ss >> word;
    std::cout << word << '\n';       // Am
    ss >> word;
    std::cout << word << '\n';       // Arpan
    ss >> word;
    std::cout << word << '\n';       // Dey

    return 0;
}
*/


/*
=====================================================================
  Demo 16 : the best way to use a stringstream
=====================================================================

  Statement
    Read words until the stream runs dry:

        while (ss >> word)

  Input
    none (the sentence is inside the program — note the extra
    spaces, to show that >> skips them)

  Expected output
    I
    Am
    Arpan
    Dey

  Note — why this is the right shape
    ss >> word converts to FALSE exactly when nothing is left,
    so the loop stops by itself — works for 0, 1 or 100 words,
    with any spacing (>> skips runs of spaces).

    Direction cheat-sheet:
        >>  sends a value INTO a variable   (cin >> x,  ss >> word)
        <<  sends a value OUT for printing  (cout << x, ss << word)
=====================================================================
*/

/*
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    std::string sentence = "I   Am  Arpan Dey";
    std::stringstream ss(sentence);
    std::string word;

    while (ss >> word)
    {
        std::cout << word << '\n';
    }

    return 0;
}
*/
