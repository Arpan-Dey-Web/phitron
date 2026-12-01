# Module 6 — More about Class and String Quiz

Practice quiz on **string constructors, `sort()`, range-based `for`, `reverse()`,
member functions, and copying dynamic objects**.

How to use this file:

1. Attempt each question yourself first.
2. Check the answer and explanation below each question.

---

## Question 1

What will be the value of `s` if we declare `string s("hello", 2);`?

A. `hello`
B. `lo`
C. `he`
D. `NULL`

<details>
<summary>Answer</summary>

**C) `he`**

</details>

### Explanation

স্ট্রিং কনস্ট্রাক্টর `string s("hello", 2)` ব্যবহারের মাধ্যমে স্ট্রিং `s`-এর মধ্যে স্ট্রিং
`"hello"` থেকে প্রথম ২টি ক্যারেক্টার কপি করা হয়। এভাবে, `s`-এর মান হয় `"he"`।
এটি স্ট্রিং কনস্ট্রাক্টরের একটি গুরুত্বপূর্ণ বৈশিষ্ট্য, যেখানে সংখ্যা ব্যবহার করে সীমিত
অংশ নির্বাচন করা যায়।

---

## Question 2

What will be the value of `s` if we declare `string s(5, 'a');`?

A. `aaaaa`
B. `a`
C. `5a`
D. `A5`

<details>
<summary>Answer</summary>

**A) `aaaaa`**

</details>

### Explanation

স্ট্রিং কনস্ট্রাক্টর `string s(5, 'a')` ব্যবহার করে `'a'` ক্যারেক্টারটি ৫ বার স্ট্রিংয়ের
মধ্যে যোগ করা হয়। এর ফলে, `s` হয় `"aaaaa"`। এটি কনস্ট্রাক্টরের একটি সুবিধা যা
নির্দিষ্ট সংখ্যক ক্যারেক্টার দিয়ে স্ট্রিং তৈরি করতে ব্যবহৃত হয়।

---

## Question 3

What is the correct syntax of sorting a string object named `s` in C++?

A. `sort()`
B. `sort(s, s + n)`
C. `sort(s.begin(), s.end() - 1)`
D. `sort(s.begin(), s.end())`

<details>
<summary>Answer</summary>

**D) `sort(s.begin(), s.end())`**

</details>

### Explanation

C++-এ `sort()` ফাংশন ব্যবহার করে স্ট্রিং বা অ্যারে সাজাতে হয়। `s.begin()` স্ট্রিংয়ের
প্রথম ক্যারেক্টার নির্দেশ করে এবং `s.end()` শেষ ক্যারেক্টারের ঠিক পরের পজিশন নির্দেশ
করে। এভাবে পুরো স্ট্রিং সাজানো সম্ভব। ভুল অপশনগুলোর মধ্যে `s.end() - 1` ব্যবহার করলে
শেষ ক্যারেক্টার বাদ পড়ে।

---

## Question 4

What is the name of the following loop?

```cpp
for (char ch : s) {}
```

A. Shortcut for loop
B. Simple for loop
C. Range based for loop
D. Ranger for loop

<details>
<summary>Answer</summary>

**C) Range based for loop**

</details>

### Explanation

C++-এর একটি সরলীকৃত ফর্ম যা রেঞ্জের প্রতিটি এলিমেন্টের উপর কাজ করে। স্ট্রিং `s`-এর
প্রতিটি ক্যারেক্টার `ch`-এ ক্যারেক্টার হিসেবে পাওয়া যায়। এটিকে রেঞ্জ-বেসড ফর লুপ
বলা হয়।

---

## Question 5

Which one is the correct syntax for copying dynamic object B to A?

A. `*A = *B`
B. `A = B`

<details>
<summary>Answer</summary>

**A) `*A = *B`**

</details>

### Explanation

ডায়নামিক অবজেক্ট কপি করার জন্য ডি-রেফারেন্স অপারেটর (`*`) ব্যবহার করতে হয়। সরাসরি
`A = B` করলে পয়েন্টার অ্যাসাইন হয়, কিন্তু অবজেক্টের ডেটা কপি হয় না। `*A = *B`
ব্যবহার করলে উভয় অবজেক্টের ডেটা এক হয়।

---

## Question 6

Which keyword is used to refer to the current object instance within a class?

A. `self`
B. `that`
C. `me`
D. `this`

<details>
<summary>Answer</summary>

**D) `this`**

</details>

### Explanation

C++-এ `this` কীওয়ার্ড ব্যবহার করে বর্তমান ক্লাস অবজেক্টকে রেফার করা হয়। এটি মেম্বার
ভ্যারিয়েবল এবং প্যারামিটার ভ্যারিয়েবলের মধ্যে পার্থক্য করতে সাহায্য করে। উদাহরণস্বরূপ,
`this->x` মানে বর্তমান অবজেক্টের `x` ভ্যারিয়েবল।

---

## Question 7

How do you copy an object in C++?

A. Using the `memcpy` function
B. Using the assignment operator (`=`)
C. Using the `copy` function
D. Objects cannot be copied

<details>
<summary>Answer</summary>

**B) Using the assignment operator (`=`)**

</details>

### Explanation

C++-এ অবজেক্ট কপি করতে `=` অপারেটর ব্যবহার করা হয়। এটি ক্লাসের কপি কনস্ট্রাক্টর
অথবা অ্যাসাইনমেন্ট অপারেটরের মাধ্যমে ডেটা কপি করে। উদাহরণস্বরূপ, `obj1 = obj2`
করলে `obj2`-এর ডেটা `obj1`-এ কপি হবে।

---

## Question 8

Suppose a string `s` contains the word `"world"`. What will the following code snippet
output?

```cpp
string s = "world";
reverse(s.begin(), s.end());
cout << s;
```

A. `dlrow`
B. `world`
C. `rowld`
D. None of the above

<details>
<summary>Answer</summary>

**A) `dlrow`**

</details>

### Explanation

কোডে `reverse(s.begin(), s.end());` ফাংশনটি `s` স্ট্রিং-এর শুরু থেকে শেষ পর্যন্ত (পুরো
স্ট্রিং) রিভার্স করে দেয়। `"world"` স্ট্রিংটি রিভার্স হলে `"dlrow"` হয়ে যায়। তারপর
`cout << s;` এটি রিভার্স হওয়া স্ট্রিংটি প্রিন্ট করে। তাই আউটপুট হবে `"dlrow"`।

---

## Question 9

How do you access a member of a class using the `this` pointer?

A. `this.member`
B. `this->member`
C. `this::member`
D. `this>member`

<details>
<summary>Answer</summary>

**B) `this->member`**

</details>

### Explanation

`this` পয়েন্টার ব্যবহার করে ক্লাসের বর্তমান অবজেক্টের মেম্বার অ্যাক্সেস করা যায়।
উদাহরণস্বরূপ, `this->x` মানে বর্তমান অবজেক্টের `x` ভ্যারিয়েবল। (`.` কাজ করে না কারণ
`this` একটি পয়েন্টার — পয়েন্টারের মেম্বার নিতে `->` লাগে।)

---

## Question 10

What will the following code snippet print?

```cpp
string s = "hello";
for (char ch : s) {
    cout << ch << " ";
}
```

A. `h e l l o`
B. `hello`
C. Compile error
D. None of the above

<details>
<summary>Answer</summary>

**A) `h e l l o`**

</details>

### Explanation

কোডটি একটি range-based for loop ব্যবহার করে স্ট্রিং `s`-এর প্রতিটি ক্যারেক্টারকে প্রিন্ট
করে। `for (char ch : s)` লুপটি `s`-এর প্রতিটি ক্যারেক্টারকে একে একে `ch` ভেরিয়েবলে
ধারণ করে। তারপর `cout << ch << " ";` লাইনটি প্রতিটি ক্যারেক্টারের পর একটি স্পেস সহ
প্রিন্ট করে। ফলাফল: `h e l l o` (প্রতিটি ক্যারেক্টার একটি স্পেস দিয়ে আলাদা)।
