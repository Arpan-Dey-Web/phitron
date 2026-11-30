# Module 5 — String Class Quiz

Practice quiz on the **C++ `string` class**: character access, concatenation,
emptiness checks, comparison, `getline()` / `cin.ignore()`, and `stringstream`.

How to use this file:

1. Attempt each question yourself first.
2. Check the answer and explanation below each question.

---

## Question 1

How can you access an individual character in a string?

A. Using the `a()` function
B. Using the `get()` function
C. Using the `put()` function
D. Using the index operator `[]`

<details>
<summary>Answer</summary>

**D) Using the index operator `[]`**

</details>

### Explanation

স্ট্রিংকে সি++-এ অ্যারের মতো ব্যবহার করা যায়। তাই ইনডেক্স অপারেটর (`[]`) ব্যবহার করে
স্ট্রিং-এর নির্দিষ্ট পজিশনের ক্যারেক্টার অ্যাক্সেস করা সম্ভব। যেমনঃ `str[0]` স্ট্রিং-এর
প্রথম ক্যারেক্টার রিটার্ন করে।

---

## Question 2

Which function is used to concatenate two strings?

A. `append()`
B. `concat()`
C. `join()`
D. `merge()`

<details>
<summary>Answer</summary>

**A) `append()`**

</details>

### Explanation

সি++-এ `append()` ফাংশন ব্যবহার করে দুটি স্ট্রিং যুক্ত করা হয়। এটি প্রথম স্ট্রিংয়ের
শেষে দ্বিতীয় স্ট্রিং যোগ করে। (`+=` অপারেটরও একই কাজ করে — দেখুন Question 8।)

---

## Question 3

What is the difference between `push_back()` and `append()` functions?

A. `push_back()` adds a character to the end, while `append()` concatenates two strings
B. `push_back()` is used with integers, while `append()` is used with strings
C. `push_back()` is used with vectors, while `append()` is used with strings
D. There is no difference, they are interchangeable

<details>
<summary>Answer</summary>

**A) `push_back()` adds a character to the end, while `append()` concatenates two strings**

</details>

### Explanation

- `push_back()`: এটি শুধুমাত্র একটি ক্যারেক্টার স্ট্রিংয়ের শেষে যোগ করে।
- `append()`: এটি পুরো একটি স্ট্রিংকে আরেকটি স্ট্রিংয়ের সাথে যুক্ত করে।

---

## Question 4

How can you check if a string is empty?

A. Using the `is_empty()` function
B. Using the `empty()` function
C. Using the `is_null()` function
D. Using the `insert()` function

<details>
<summary>Answer</summary>

**B) Using the `empty()` function**

</details>

### Explanation

সি++-এ `empty()` ফাংশন ব্যবহার করে কোনো স্ট্রিং খালি কি না তা যাচাই করা যায়। এটি একটি
বুলিয়ান মান রিটার্ন করে।

---

## Question 5

Which of the following options will you use to compare two strings for equality?

A. `compares()`
B. `equals()`
C. `isEqualTo()`
D. `==` operator

<details>
<summary>Answer</summary>

**D) `==` operator**

</details>

### Explanation

সি++-এ `==` অপারেটর দুটি স্ট্রিং তুলনা করতে ব্যবহার করা হয়। যদি স্ট্রিংগুলো সমান হয়,
তবে এটি `true` রিটার্ন করে, অন্যথায় `false`। (এটি টেক্সট তুলনা করে — ঠিক যেমন `int`
ভ্যালুতে `==` কাজ করে।)

---

## Question 6

How can you input a string named `str` containing spaces using cin?

A. `cin >> str;`
B. `cin.getline(str);`
C. `getline(cin, str);`
D. `cin.read(str, size);`

<details>
<summary>Answer</summary>

**C) `getline(cin, str);`**

</details>

### Explanation

`cin >>` ডিফল্টভাবে প্রথম স্পেস পর্যন্ত ইনপুট নেয়। স্পেসসহ পুরো লাইন ইনপুট নিতে
`getline(cin, str)` ব্যবহার করা হয়।

---

## Question 7

Which function is used to ignore a particular character?

A. `cin.ignore()`
B. `ignore()`
C. `getchar()`
D. Both A and C

<details>
<summary>Answer</summary>

**D) Both A and C**

</details>

### Explanation

- `cin.ignore()`: ইনপুট স্ট্রিম থেকে নির্দিষ্ট সংখ্যক ক্যারেক্টার বা একটি নির্দিষ্ট
  ক্যারেক্টার পর্যন্ত উপেক্ষা করতে ব্যবহৃত হয়।
- `getchar()`: ইনপুট স্ট্রিম থেকে একটি ক্যারেক্টার গ্রহণ করে এবং সেটি রিটার্ন করে।
  আপনি যদি এটি রিটার্ন করা ভ্যালুটি ব্যবহার না করেন, তাহলে এটি কার্যত ক্যারেক্টারটি
  উপেক্ষা করে।

---

## Question 8

Which operator is used to concatenate two strings?

A. `+=`
B. `-`
C. `*`
D. `=`

<details>
<summary>Answer</summary>

**A) `+=`**

</details>

### Explanation

`+=` অপারেটর ব্যবহার করে দুটি স্ট্রিং যুক্ত করা হয়।

---

## Question 9

Which one is used to extract data from a stringstream?

A. `getline()`
B. `extract()`
C. `get()`
D. `>>`

<details>
<summary>Answer</summary>

**D) `>>`**

</details>

### Explanation

`>>` অপারেটর ব্যবহার করে ডেটা `stringstream` থেকে বের করা হয় — ঠিক যেমন `cin >> x`
থেকে ইনপুট নেওয়া হয়।

---

## Question 10

How can you pass string `s` to our stringstream `ss`?

A. `stringstream ss(s);`
B. `stringstream ss; ss >> s;`
C. `stringstream ss; ss << s;`
D. Both A and C

<details>
<summary>Answer</summary>

**D) Both A and C**

</details>

### Explanation

stringstream তৈরি করার দুইটি পদ্ধতি আছে:

1. সরাসরি ইনিশিয়ালাইজ করা: `stringstream ss(s);`
2. স্ট্রিমে লেখা: `stringstream ss; ss << s;`

দুটিতেই `ss` এখন `s`-এর কনটেন্ট ধরে রাখে।
