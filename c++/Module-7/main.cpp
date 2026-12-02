/*
  Module 7 — Array of objects (official Module 07)

  Every demo from the class is written as:
    1. a block comment  -> what it shows (statement, example, expected output, note)
    2. a block comment  -> the demo program, kept commented out

  All demos are kept commented out.
  To run one, remove the block-comment markers around its code
  and wrap the others the same way, then compile:

      g++ -std=c++17 -Wall -Wextra -pedantic -o main main.cpp
      ./main < input.txt

  Demos (standard headers only — no <bits/stdc++.h>):
     1. array of objects      — read and print n students
     2. minimum marks         — running minimum, INT_MAX sentinel
     3. maximum marks         — running maximum, INT_MIN sentinel
     4. sort array of objects — sort(arr, arr + n, cmp)

  input.txt / output.txt record Demo 4.
  The class wrote the arrays as a VLA (Student arr[n]); the
  demos use new[] / delete[] instead — see the note in Demo 1.
*/


/*
=====================================================================
  Demo 1 : array of objects — read and print n students
=====================================================================

  Statement
    An array of objects is an array whose ELEMENTS are objects.
    Here every slot of arr[] holds one complete Student, so
    arr[i].name is the name of the i-th student, arr[i].roll is
    its roll, and so on.

    Read an integer n, then n groups of (name, roll, marks),
    and print every student on its own line.

  Input
    3
    Arpan 15 68
    Rakib 20 48
    Sakib 25 60

  Expected output
    Arpan 15 68
    Rakib 20 48
    Sakib 25 60

  Notes
    - No constructor is written for the loop. We could add one,
      but then every iteration would need temporary variables
      (name, roll, marks) just to pass as arguments. Assigning
      arr[i].name / arr[i].roll / arr[i].marks directly does the
      same job with less code.
    - cin >> name reads ONE WORD — it stops at the first space.
      That is why the sample names have no spaces. A name with
      a space (Arpan Dey) cannot be read this way; the input
      layout must change (name on its own line) and getline()
      must be used instead.
    - The class wrote this with a VLA (Student arr[n]). These
      demos use new Student[n] / delete[] instead: a VLA is not
      standard C++ and g++ -pedantic warns about it.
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
*/


/*
=====================================================================
  Demo 2 : minimum marks — array of objects
=====================================================================

  Statement
    Given n students, print the student with the smallest marks.

  Idea — running minimum
    Keep the best student found so far in mn. Start mn.marks at
    INT_MAX (<climits>) — larger than any real marks — so the
    FIRST student always replaces it. Then one loop over the
    array: whenever arr[i].marks is smaller than the current
    best, copy the WHOLE object (mn = arr[i]) — name, roll and
    marks together.

  Input
    3
    Arpan 15 68
    Rakib 20 48
    Sakib 25 60

  Expected output
    Rakib 20 48

  Notes
    - mn = arr[i] copies every member at once — no need to copy
      name, roll and marks one by one.
    - The sentinel guarantees mn is fully assigned before it is
      printed (n >= 1 in the constraints). If n could be 0,
      printing mn would show garbage.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 3 : maximum marks — array of objects
=====================================================================

  Statement
    Given n students, print the student with the largest marks.

  Idea — the mirror of Demo 2
    Same running-maximum pattern, only the pieces flip:
    the sentinel is INT_MIN (smaller than any real marks) and
    the comparison is `>` instead of `<`. Every student with a
    larger marks than the current best replaces it.

  Input
    3
    Arpan 15 68
    Rakib 20 48
    Sakib 25 60

  Expected output
    Arpan 15 68

  Notes
    - Swap the sentinel and the comparison together. Using
      INT_MAX with `>` would never find a maximum; using
      INT_MIN with `<` would never find a minimum.
    - Swap the operator alone and you get the other demo —
      min and max are the same loop with two characters changed.
=====================================================================
*/

/*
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
*/


/*
=====================================================================
  Demo 4 : sort array of objects — sort(arr, arr + n, cmp)
=====================================================================

  Statement
    Print all n students sorted by marks, smallest first.

  Idea — a comparison function
    std::sort must know WHICH member decides the order.
    cmp(l, r) returns true when l should come BEFORE r. Here
    "before" means smaller marks, so one line does it:

        return l.marks < r.marks;

    (The class first wrote this as an if/else pair returning
    true/false — the one-line return is exactly the same thing.)

    sort(arr, arr + n, cmp) sorts the array in place: arr is
    the first position, arr + n is one past the last.

  Input  (recorded in input.txt)
    6
    Arpan 15 68
    Rakib 20 48
    Sakib 25 60
    sifat 24 92
    rifat 23 95
    eifat 17 86

  Expected output  (recorded in output.txt)
    Rakib 20 48
    Sakib 25 60
    Arpan 15 68
    eifat 17 86
    sifat 24 92
    rifat 23 95

  Notes
    - cmp takes const Student& — passing by value would copy
      every Student (string included) on each comparison.
    - For descending order, write `l.marks > r.marks` instead.
    - std::sort does not promise to keep the original order of
      students with EQUAL marks (std::stable_sort does).
=====================================================================
*/

/*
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
*/
