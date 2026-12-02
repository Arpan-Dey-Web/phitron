/*
  Module 3.5 — Week 01 Practice Day 02 (C++ track)

  Five extra-practice problems. Every problem is written as:
    1. a block comment  -> cleaned-up statement (input, output, examples)
    2. a block comment  -> my solution, kept commented out

  All solutions are kept commented out.
  To run one, remove the block-comment markers around its code
  and wrap the others the same way, then compile:

      g++ -std=c++17 -Wall -Wextra -pedantic -o extrapractice extrapractice.cpp
      ./extrapractice < input.txt

  Problems:
    V. Comparison            — if/else-if + ternary, char operator
    W. Mathematical Expression — if/else chain, && over || precedence
    G. Palindrome Array      — two pointers, early exit
    I. Smallest Pair         — brute force all pairs, nested loops
    H. Sorting               — selection sort (built-ins forbidden)

  input.txt / output.txt record problem I's sample
  (1 test case, 4 numbers -> 7).
*/


/*
=====================================================================
  Problem V : Comparison
=====================================================================
  time limit 1 second / memory limit 256 MB

  Statement
    Given a comparison symbol S between two numbers A and B,
    determine whether the comparison is Right or Wrong.

        A < B,  A > B,  A = B

  Input
    One line containing A, S and B respectively
    (-100 <= A, B <= 100). S can be ('<', '>', '=')
    without the quotes.

  Output
    Print "Right" if the comparison is true, "Wrong" otherwise.

  Examples
    Input:  5 > 4     Output: Right
    Input:  9 < 1     Output: Wrong
    Input:  4 = 4     Output: Right

  Idea
    Read two ints and one char. Branch on WHICH symbol it is,
    then inside the branch evaluate exactly that comparison —
    the ternary prints the right word either way.

  Complexity
    O(1) — one comparison.
=====================================================================
*/

/*
#include <iostream>

int main()
{
    int a, b;
    char s;
    std::cin >> a >> s >> b;

    if (s == '>')
    {
        std::cout << (a > b ? "Right" : "Wrong") << '\n';
    }
    else if (s == '<')
    {
        std::cout << (a < b ? "Right" : "Wrong") << '\n';
    }
    else if (s == '=')
    {
        std::cout << (a == b ? "Right" : "Wrong") << '\n';
    }

    return 0;
}
*/


/*
=====================================================================
  Problem W : Mathematical Expression
=====================================================================
  time limit 0.25 seconds / memory limit 256 MB

  Statement
    Given a mathematical expression of one of these forms:

        A + B = C,   A - B = C,   A * B = C

    Print "Yes" if the expression is right; otherwise print the
    RIGHT ANSWER of the expression.

  Input
    One line: A, S, B, Q, C respectively
    (0 <= A, B <= 100, -100000 <= C <= 100000), where S is one
    of ('+', '-', '*') and Q is the '=' sign.

  Output
    Either "Yes", or the correct value of A S B.

  Examples
    Input:  5 + 10 = 15    Output: Yes
    Input:  3 - 1 = 2      Output: Yes
    Input:  2 * 10 = 19    Output: 20

  Idea
    First ask "is the written answer correct?" — check the sign
    AND the arithmetic together. If not, the sign tells us which
    single computation to print.

    Parentheses matter even though && binds tighter than ||:
    grouping each sign-and-sum pair keeps the condition obvious
    instead of relying on precedence.

  Complexity
    O(1) — a couple of arithmetic checks.
=====================================================================
*/

/*
#include <iostream>

int main()
{
    int a, b, c;
    char s, q;
    std::cin >> a >> s >> b >> q >> c;

    if ((s == '+' && a + b == c) ||
        (s == '-' && a - b == c) ||
        (s == '*' && a * b == c))
    {
        std::cout << "Yes\n";
    }
    else if (s == '+')
    {
        std::cout << a + b << '\n';
    }
    else if (s == '-')
    {
        std::cout << a - b << '\n';
    }
    else // s == '*'
    {
        std::cout << a * b << '\n';
    }

    return 0;
}
*/


/*
=====================================================================
  Problem G : Palindrome Array
=====================================================================
  time limit 1 second / memory limit 256 MB

  Statement
    Given a number N and an array A of N numbers, determine if
    the array is a palindrome.

    An array reads the same backward and forward — {1} and
    {1,2,3,2,1} are palindromes; {1,12} and {4,7,5,4} are not.

  Input
    First line:  N (1 <= N <= 100000)
    Second line: N numbers (1 <= Ai <= 1000000000)

  Output
    Print "YES" if A is a palindrome array, otherwise "NO".

  Examples
    Input:
        5
        1 3 2 3 1
    Output: YES

    Input:
        4
        1 2 3 4
    Output: NO

  Idea — two pointers
    left starts at the first index, right at the last. Compare
    a[left] with a[right]; on any mismatch the whole array
    cannot be a palindrome — print NO and leave at once.
    Otherwise move both pointers toward the middle. If they
    cross without a mismatch, every mirrored pair matched.

    One pointer pair per element -> O(N), which matters at
    N = 100000.

  Complexity
    O(N) time, O(N) space for the array.
=====================================================================
*/

/*
#include <iostream>

int main()
{
    int n;
    std::cin >> n;

    long long* a = new long long[n];
    for (int i = 0; i < n; i++)
    {
        std::cin >> a[i];
    }

    int left = 0;
    int right = n - 1;

    while (left < right)
    {
        if (a[left] != a[right])
        {
            std::cout << "NO\n";
            delete[] a;
            return 0;
        }
        left++;
        right--;
    }

    std::cout << "YES\n";
    delete[] a;
    return 0;
}
*/


/*
=====================================================================
  Problem I : Smallest Pair
=====================================================================
  time limit 1 second / memory limit 256 MB

  Statement
    Given a number N and an array A of N numbers, print the
    smallest possible value of  A[i] + A[j] + j - i  where
    0 <= i < j < N (the statement counts positions from 1).

  Input
    First line:  T (1 <= T <= 100) — number of test cases.
    Each test case:
        N (2 <= N <= 100)
        N numbers (-1000000 <= Ai <= 1000000)

  Output
    For each test case, one line with the smallest possible sum.

  Example
    Input:
        1
        4
        20 1 9 4
    Output:
        7

    The six pairs give 22, 31, 27, 11, 7, 14 — the smallest
    is (i=2, j=4): 1 + 4 + 4 - 2 = 7 (1-based positions).

  Idea — try every pair
    There is no smarter formula, so generate all i < j with
    two nested loops, compute the value, and keep the minimum.
    N <= 100 means at most ~5000 pairs per test — cheap.

    Start the answer from the first pair (i=0, j=1): N >= 2 is
    guaranteed, so a[0] and a[1] always exist.

  Complexity
    O(T * N^2) time, O(N) space.
=====================================================================
*/

/*
#include <iostream>

int main()
{
    int t;
    std::cin >> t;

    while (t--)
    {
        int n;
        std::cin >> n;

        long long* a = new long long[n];
        for (int i = 0; i < n; i++)
        {
            std::cin >> a[i];
        }

        long long ans = a[0] + a[1] + 1;   // the (0, 1) pair: j - i = 1
        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                long long cur = a[i] + a[j] + (j - i);
                if (cur < ans)
                {
                    ans = cur;
                }
            }
        }

        std::cout << ans << '\n';
        delete[] a;
    }

    return 0;
}
*/


/*
=====================================================================
  Problem H : Sorting
=====================================================================
  time limit 1 second / memory limit 64 MB

  Statement
    Given a number N and an array A of N numbers, print the
    numbers after sorting them.

    NOTE: do NOT use built-in functions — solve it with bubble
    sort or selection sort.

  Input
    First line:  N (0 < N < 1000)
    Second line: N numbers (-100 <= Ai <= 100)

  Output
    The sorted numbers, separated by spaces.

  Examples
    Input:
        3
        3 1 2
    Output: 1 2 3

    Input:
        4
        5 2 7 3
    Output: 2 3 5 7

  Idea — selection sort
    Repeatedly: scan the UNSORTED tail for the smallest value,
    remember its index, swap it into the current position i.
    After i passes the first i positions are sorted.

    O(N^2) is fine here: N < 1000 -> at most ~500000 compares.

    Output trick: print (i + 1 == n ? '\n' : ' ') so the LAST
    number ends the line and the others get a space.

  Complexity
    O(N^2) time, O(1) extra space.
=====================================================================
*/

/*
#include <iostream>
#include <utility>

int main()
{
    int n;
    std::cin >> n;

    int* a = new int[n];
    for (int i = 0; i < n; i++)
    {
        std::cin >> a[i];
    }

    for (int i = 0; i < n - 1; i++)
    {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
        {
            if (a[j] < a[min_idx])
            {
                min_idx = j;
            }
        }
        if (min_idx != i)
        {
            std::swap(a[i], a[min_idx]);
        }
    }

    for (int i = 0; i < n; i++)
    {
        std::cout << a[i] << (i + 1 == n ? '\n' : ' ');
    }

    delete[] a;
    return 0;
}
*/
