/*
  Module 5 — String Class in C++ (official Module 05)

  Every demo from the class is written as:
    1. a block comment  -> what it shows (statement, example, expected output, note)
    2. a block comment  -> the demo program, kept commented out

  All demos are kept commented out.
  To run one, remove the block-comment markers around its code
  and wrap the others the same way, then compile:

      g++ -Wall -Wextra -o main main.cpp
      ./main < input.txt

  Demos:
    1. string data type        — declare and print
    2. size()                  — capacity function
    3. modifier: +=            — concatenating two strings
    4. iterators               — string::iterator and auto
    5. input with spaces       — getline() after cin.ignore()
    6. stringstream            — pull words out one by one
    7. the best stringstream   — while (ss >> word)

  input.txt / output.txt record Demo 1 (no input needed).
  The class's MiniString reference implementation lives in
  ministring.md.
*/


/*
=====================================================================
  Demo 1 : string data type
=====================================================================

  Statement
    string is a CLASS from the standard library — not a built-in
    type like int. It behaves like a value: declare it with a
    name, fill it with text, print it with cout.

  Input
    none

  Expected output
    Arpan

  Note
        string variable_Name = "value_here";
        cout << variable_Name << endl;

    (no trailing newline here — the demo prints exactly the
    five characters; that is what output.txt holds)

    Unlike a char[], the string knows its own size and grows by
    itself — no \\0 bookkeeping in user code.
=====================================================================
*/

/*
#include <bits/stdc++.h>
using namespace std;

int main()
{
    string name = "Arpan";
    cout << name;

    return 0;
}
*/


/*
=====================================================================
  Demo 2 : size() — capacity function
=====================================================================

  Statement
    Ask a string how long it is:

        name.size()     number of characters

  Input
    none

  Expected output
    9

  Note — the important capacity functions
        s.size()        length of the string (s.length() is the same)
        s.max_size()    the most characters it could ever hold
        s.capacity()    space currently allocated
        s.empty()       true when the string is ""
        s.clear()       make it empty
        s.resize(n)     force a new length

    The method is reached with a DOT after the variable:
    name.size() — VS Code suggests the whole list after the dot.
=====================================================================
*/

/*
#include <bits/stdc++.h>
using namespace std;

int main()
{
    string name = "Arpan Dey";
    int total = name.size();   // 9 — the LENGTH, not the text
    cout << total << endl;

    return 0;
}
*/


/*
=====================================================================
  Demo 3 : string modifier — operator +=
=====================================================================

  Statement
    Strings can be modified like numbers: += appends the right
    side to the left side.

  Input
    none

  Expected output
    HiArpan

  Note — the main modifiers
        s1 += s2        append (same as s1.append(s2))
        s.push_back(c)  add ONE character at the end
        s.pop_back()    remove the last character
        s = "..."       assign / overwrite
        s.insert / s.erase / s.replace    edit inside

    Comparison works too: s1 == s1 compares the TEXT, not the
    addresses.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 4 : string iterator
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

  Note — the two spellings
        for (string::iterator it = name.begin(); it < name.end(); it++)
        for (auto it = name.begin(); it < name.end(); it++)

    begin() points at the FIRST character, end() one PAST the
    last (so it < end() covers every character), *it reads the
    character under the iterator.

    auto (C++11) lets the compiler deduce the iterator type —
    same behaviour, much shorter.

    Why iterators at all: in DSA some containers give no index
    to use; the iterator interface is the common way to walk
    them.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 5 : take string input with spaces
=====================================================================

  Statement
    cin >> stops at the first space. For a whole line use
    getline() — and after a cin >> of something else, drop the
    leftover newline with cin.ignore() first.

  Input (example)
    5
    Data Structure Lab

  Expected output
    5
    Data Structure Lab

  Note — the order (same rule as Module 1)
        cin >> n            reads 5, leaves '\n' in the buffer
        cin.ignore()        throws that '\n' away
        getline(cin, s)     now reads the real line, spaces kept

    Skipping ignore() would make getline() return an empty
    string.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 6 : stringstream
=====================================================================

  Statement
    A stringstream is a string you can READ FROM and WRITE TO
    like cin/cout — but the "input" is just a string in memory.
    >> pulls one whitespace-separated word at a time.

  Input (example)
    I Am Arpan Dey

  Expected output
    I
    Am
    Arpan
    Dey

  Note — where the words go
        stringstream ss(s);   ss now streams over the text
        ss >> word;           sends the NEXT word into word
        cout << word;         print it

    Four fixed reads work only because the example has exactly
    four words. With fewer words the failed read leaves word
    unchanged and the old value prints again — that is why
    Demo 7 exists.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 7 : the best way to use a stringstream
=====================================================================

  Statement
    Read words until the stream runs dry:

        while (ss >> word)

  Input (example)
    I Am Arpan Dey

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
*/
