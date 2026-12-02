# Module 3.5 — Week 01 Practice Day 02 (C++ track)

This folder holds my **extra practice** from week 01 practice day 02 — five problems from
the course problem set (comparison, expressions, palindrome array, pair brute force,
sorting). I solved them without separate class notes, so every problem statement and my
solution lives as a block comment inside `extrapractice.cpp`. This readme is the
revision index for that folder.

Files:

| File | Purpose |
| ---- | ------- |
| `extrapractice.cpp` | 5 problems — statement + my solution, kept as block comments |
| `input.txt` | Last input I tested with (problem I's sample) |
| `output.txt` | Output produced for that input (`7`) |

How to run a problem — the file is all comments, so first uncomment exactly one solution
(remove its `/*` `*/` markers and wrap the others the same way), then:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic extrapractice.cpp -o extrapractice
./extrapractice < input.txt
```

The prebuilt `extrapractice` binary in this folder is problem I, which is what
`input.txt` / `output.txt` record.

---

# Problems Solved

| No. | Problem | Main Concept |
| --- | ------- | ------------ |
| 1 | V. Comparison | `if` / `else if` on a `char` operator, ternary `?:` |
| 2 | W. Mathematical Expression | `if` / `else` chain, `&&` over `\|\|`, grouping parentheses |
| 3 | G. Palindrome Array | Two pointers from both ends, early exit |
| 4 | I. Smallest Pair | Brute force every pair, nested loops, `T` test cases |
| 5 | H. Sorting | Selection sort (built-in functions forbidden) |

---

# 1. V. Comparison

**Problem:** Given a comparison symbol `S` between two numbers `A` and `B`, determine
whether the comparison is **Right** or **Wrong**.

```text
A < B,   A > B,   A = B
```

Input: one line with `A`, `S`, `B` (`-100 <= A, B <= 100`), where `S` is one of
`<`, `>`, `=`.

Output: `Right` if the comparison is true, `Wrong` otherwise.

**Idea:** branch on **which** symbol it is, then evaluate exactly that comparison — the
ternary prints the right word either way:

```cpp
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
```

**Sample:**

```text
Input:  5 > 4     Output: Right
Input:  9 < 1     Output: Wrong
Input:  4 = 4     Output: Right
```

**Important Note:** the operator must be compared as a **character** (`s == '>'`), not as
a string — `S` is one `char`. Also, inside `if (s == '>')` only the `>` comparison makes
sense, so the ternary asks the matching question in each branch.

---

# 2. W. Mathematical Expression

**Problem:** Given an expression of one of these forms:

```text
A + B = C,   A - B = C,   A * B = C
```

Print `Yes` if the written answer is right; otherwise print the **right answer** of the
expression.

Input: one line `A S B Q C` (`0 <= A, B <= 100`, `-100000 <= C <= 100000`), `S` is one of
`+`, `-`, `*`, and `Q` is the `=` sign.

**Idea:** first ask "is the written answer correct?" — the sign **and** the arithmetic
must both match. If not, the sign tells us which single computation to print:

```cpp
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
```

**Sample:**

```text
Input:  5 + 10 = 15    Output: Yes
Input:  3 - 1 = 2      Output: Yes
Input:  2 * 10 = 19    Output: 20
```

**Important Notes:**

- Parentheses matter. `&&` binds tighter than `||`, so `(s == '+' && a + b == c) || ...`
  would work even without them — but grouping each sign-and-sum pair keeps the condition
  obvious instead of relying on precedence from memory.
- The `else if (s == '+')` chain runs only when the first big condition failed — that
  means "the written answer was wrong", so printing `a + b` gives the correction.
- `q` is read only to consume the `=` sign; it never needs checking (the input format
  guarantees it).

---

# 3. G. Palindrome Array

**Problem:** Given a number `N` and an array `A` of `N` numbers, determine whether the
array is a **palindrome** — reads the same backward and forward (`{1}` and
`{1,2,3,2,1}` are palindromes; `{1,12}` and `{4,7,5,4}` are not).

Output: `YES` if it is a palindrome array, otherwise `NO`.

**Idea — two pointers:**

```cpp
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
```

**Sample:**

```text
Input:
    5
    1 3 2 3 1
Output: YES

Input:
    4
    1 2 3 4
Output: NO
```

**How it works:**

```text
left  -> 1 3 2 3 1  <- right     1 == 1  -> move both
        3 2 3                    3 == 3  -> move both
           2                     left crossed right -> done: YES
```

**Important Notes:**

- Compare `a[left]` with `a[right]`; on any **mismatch** the whole array cannot be a
  palindrome — print `NO` and leave at once (early exit).
- One comparison per element → `O(N)`, which matters at `N = 100000`.
- The class used a VLA (`long long a[n]`). This solution uses `new long long[n]` /
  `delete[]` — a VLA is not standard C++ and `g++ -pedantic` warns about it.

---

# 4. I. Smallest Pair

**Problem:** Given an array `A` of `N` numbers, print the smallest possible value of

```text
A[i] + A[j] + j - i      where 0 <= i < j < N  (the statement counts positions from 1)
```

Input: `T` test cases; each has `N` (`2 <= N <= 100`) and `N` numbers.

**Idea — try every pair:** there is no smarter formula, so generate all `i < j` with two
nested loops, compute the value, and keep the minimum:

```cpp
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
```

**Sample:**

```text
Input:
    1
    4
    20 1 9 4
Output:
    7
```

The six pairs give `22, 31, 27, 11, 7, 14` — the smallest is `(i=2, j=4)`:
`1 + 4 + 4 - 2 = 7` (1-based positions).

**Important Notes:**

- Start the answer from the first pair (`i=0, j=1`): `N >= 2` is guaranteed, so `a[0]`
  and `a[1]` always exist.
- `N <= 100` means at most ~5000 pairs per test — brute force is cheap here.
- The `(j - i)` part uses **indexes**, so it stays small; `a[i] + a[j]` can reach
  `2 * 10^6`, safe for `int`, but `long long` keeps the pattern future-proof.

---

# 5. H. Sorting

**Problem:** Given `N` numbers, print them sorted. **Note:** do NOT use built-in
functions — solve it with bubble sort or selection sort.

**Idea — selection sort:** repeatedly scan the **unsorted tail** for the smallest value,
remember its index, and swap it into the current position `i`. After `i` passes the
first `i` positions are sorted:

```cpp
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
```

**Sample:**

```text
Input:  3
        3 1 2
Output: 1 2 3

Input:  4
        5 2 7 3
Output: 2 3 5 7
```

**Important Notes:**

- `O(N^2)` is fine here: `N < 1000` → at most ~500000 comparisons.
- Output trick: `a[i] << (i + 1 == n ? '\n' : ' ')` — the **last** number ends the line,
  the others get a space (no trailing space).
- `std::swap` comes from `<utility>`; the swap is not "using a built-in sort" — the
  sorting decisions are still all ours.

---

# Quick Revision

```text
s == '>'                compare a char operator (single quotes)

&& binds tighter than ||  -> group each sign-and-sum pair anyway

two pointers from both ends -> palindrome check, early exit on mismatch
NO as soon as a[left] != a[right], else YES when they cross

brute force i < j with nested loops -> smallest pair (N <= 100)
ans starts from pair (0, 1) because N >= 2

selection sort -> find min in unsorted tail, swap into place i
ternary in output -> (i + 1 == n ? '\n' : ' ') avoids trailing space
```

**Common mistakes to avoid:**

- Comparing the operator with `==` against a string instead of a `char`
- Forgetting that the "wrong answer" branch must print the **computed** value
- Checking a palindrome only halfway or only one direction
- Using `int` indexes with an off-by-one in `j - i`
- Printing a trailing space after the last sorted number

---

# Important Corrections from My Original Notes

### 1. The old `output.txt` did not match any statement sample

The recorded output was `22` then `7` for problem I's input — `22` is the value of the
first pair `(i=1, j=2)`, not the minimum. The correct answer for
`1 / 4 / 20 1 9 4` is just `7`. Fixed `output.txt` and rebuilt the binary from the
verified solution.

### 2. VLA `int arr[n]` / `long long a[n]` is not standard C++

The original solutions used variable-length arrays — a C99/GCC extension that strict
ISO C++ rejects (`g++ -pedantic` warns). All demos here use `new[]` + `delete[]`
instead (Module 2's way).

### 3. `<bits/stdc++.h>` replaced with standard headers

The original file included the GCC-only `<bits/stdc++.h>` with `using namespace std;`.
Each solution now includes only what it uses (`<iostream>`, `<utility>`) and writes
`std::` explicitly.

---

# What to Learn Next

Directly connected to this practice day:

- **`std::vector`** — the container that replaces `new[]` / `delete[]` for dynamic arrays
- **Two-pointer patterns** beyond palindromes — pair sum, removal of duplicates
- **`std::sort` with a custom comparator** — what `cmp` does (official Module 07)
- **Complexity comparison** — why `O(N^2)` is acceptable at `N = 1000` but not at `N = 10^5`
