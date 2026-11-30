# MiniString — What is inside `std::string`?

> **Level note:** this is *extra* material. The class's main lesson is in
> [readme.md](readme.md). Read this file when you are curious about how the
> standard library `string` works under the hood. Nothing here is required to
> use `string` — it connects ideas from **Module 2 (dynamic memory / heap)**
> with the string class from this module.

## 1. Why would anyone build their own string?

A `string` is really a sequence of characters stored in memory. Two hard
questions decide how to store it:

1. **Where do the characters live?**
   - **Inline (SSO):** inside the string object itself — no `new`, no `delete`.
   - **Heap:** a buffer allocated with `new char[]` — more room, but needs
     manual memory management (Module 2!).
2. **What happens on copy?** A naive copy would make two objects point at the
   *same* buffer — when one is destroyed, the other dangles. A correct copy
   must allocate a new buffer and copy the characters (**deep copy**).

`MiniString` is a teaching implementation that solves both questions the way
`std::string` does.

## 2. SSO — Small String Optimization

```text
MiniString object (64-bit)
┌──────────────────────────────────────┐
│ union Storage {                      │
│    HeapRep heap;   // data, size, cap│  ← long strings: heap buffer
│    char sso[16];    // 15 chars + \0 │  ← short strings: stored inline
│ }                                    │
│ sso_size_   (length when inline)     │
│ is_heap_    (which member is active) │
└──────────────────────────────────────┘
```

The trick: **short strings (≤ 15 characters) never touch the heap.** The
characters sit directly inside the object in a 16-byte buffer. Since most
strings in real programs are short (`"yes"`, `"Arpan"`, `"Dey"`), this avoids
thousands of pointless `new`/`delete` calls.

The two union members share the same memory, so a `bool is_heap_` flag
(discriminator) records which one currently holds the real data.

Key code:

```cpp
static constexpr std::size_t SSO_CAP = 15; // 15 chars + '\0' = 16 bytes
```

## 3. The full implementation

```cpp
#include <cstddef>
#include <cstring>
#include <stdexcept>
#include <utility>

class MiniString
{
      public:
      // Inline buffer fits inside the object without calling operator new.
      // Total sizeof(MiniString) on 64-bit: 8 (ptr/size) + 8 (cap) + 16 (sso_buf) = 32 bytes.
      static constexpr std::size_t SSO_CAP = 15; // 15 chars + '\0' = 16 bytes

      private:
            struct HeapRep {
                  char* data;
                  std::size_t size;
                  std::size_t capacity; // Usable chars before '\0' (excluding null terminator)
            };

            union Storage {
                  HeapRep heap;
                  char sso[SSO_CAP + 1];

                  Storage() { sso[0] = '\0'; }
                  ~Storage() {}
            };

            Storage storage_;
            std::size_t sso_size_ = 0; // Active length when in SSO mode
            bool is_heap_ = false;    // Discriminator tracking active union member

            // Growth policy: double capacity, ensuring at least `needed` usable chars.
            static std::size_t next_capacity(std::size_t current_cap, std::size_t needed) {
                  std::size_t cap = (current_cap == 0) ? SSO_CAP : current_cap * 2;
                  while (cap < needed) {
                        cap *= 2;
                  }
                  return cap;
            }

            char* active_ptr() noexcept {
                  return is_heap_ ? storage_.heap.data : storage_.sso;
            }

            const char* active_ptr() const noexcept {
                  return is_heap_ ? storage_.heap.data : storage_.sso;
            }

            void set_size(std::size_t n) noexcept {
                  if (is_heap_) {
                        storage_.heap.size = n;
                  } else {
                        sso_size_ = n;
                  }
                  active_ptr()[n] = '\0'; // Keep C-string invariant intact
            }

            // Transition from SSO inline storage to a heap buffer.
            void promote_to_heap(std::size_t new_cap) {
                  std::size_t old_size = size();
                  char* buf = new char[new_cap + 1];
                  std::memcpy(buf, storage_.sso, old_size + 1);

                  storage_.heap.data = buf;
                  storage_.heap.size = old_size;
                  storage_.heap.capacity = new_cap;
                  is_heap_ = true;
            }

            void release() noexcept {
                  if (is_heap_) {
                        delete[] storage_.heap.data;
                        storage_.heap.data = nullptr;
                        storage_.heap.size = 0;
                        storage_.heap.capacity = 0;
                        is_heap_ = false;
                  } else {
                        sso_size_ = 0;
                        storage_.sso[0] = '\0';
                  }
            }

      public:
      MiniString() noexcept = default;

      MiniString(const char* str) {
            if (!str) {
                  throw std::invalid_argument("null C-string");
            }
            std::size_t len = std::strlen(str);
            if (len <= SSO_CAP) {
                  std::memcpy(storage_.sso, str, len + 1);
                  sso_size_ = len;
                  is_heap_ = false;
            } else {
                  char* buf = new char[len + 1];
                  std::memcpy(buf, str, len + 1);
                  storage_.heap.data = buf;
                  storage_.heap.size = len;
                  storage_.heap.capacity = len;
                  is_heap_ = true;
            }
      }

      // Copy constructor: deep copy; stays in SSO if length fits.
      MiniString(const MiniString& other) {
            std::size_t len = other.size();
            if (!other.is_heap_) {
                  std::memcpy(storage_.sso, other.storage_.sso, len + 1);
                  sso_size_ = len;
                  is_heap_ = false;
            } else {
                  char* buf = new char[len + 1];
                  std::memcpy(buf, other.storage_.heap.data, len + 1);
                  storage_.heap.data = buf;
                  storage_.heap.size = len;
                  storage_.heap.capacity = len;
                  is_heap_ = true;
            }
      }

      // Move constructor: steals heap pointer in O(1) or copies small inline buffer.
      MiniString(MiniString&& other) noexcept {
            if (other.is_heap_) {
                  storage_.heap = other.storage_.heap;
                  is_heap_ = true;
                  other.storage_.heap.data = nullptr;
                  other.storage_.heap.size = 0;
                  other.storage_.heap.capacity = 0;
                  other.is_heap_ = false;
                  other.storage_.sso[0] = '\0';
            } else {
                  std::memcpy(storage_.sso, other.storage_.sso, other.sso_size_ + 1);
                  sso_size_ = other.sso_size_;
                  is_heap_ = false;
                  other.sso_size_ = 0;
                  other.storage_.sso[0] = '\0';
            }
      }

      // Copy-and-swap assignment handles self-assignment and exception safety.
      MiniString& operator=(MiniString rhs) noexcept {
            swap(*this, rhs);
            return *this;
      }

      ~MiniString() {
            release();
      }

      friend void swap(MiniString& a, MiniString& b) noexcept {
            MiniString tmp(std::move(a));
            a.release();
            if (b.is_heap_) {
                  a.storage_.heap = b.storage_.heap;
                  a.is_heap_ = true;
                  b.storage_.heap.data = nullptr;
                  b.storage_.heap.size = 0;
                  b.storage_.heap.capacity = 0;
                  b.is_heap_ = false;
                  b.storage_.sso[0] = '\0';
            } else {
                  std::memcpy(a.storage_.sso, b.storage_.sso, b.sso_size_ + 1);
                  a.sso_size_ = b.sso_size_;
                  a.is_heap_ = false;
            }

            b.release();
            if (tmp.is_heap_) {
                  b.storage_.heap = tmp.storage_.heap;
                  b.is_heap_ = true;
                  tmp.storage_.heap.data = nullptr;
                  tmp.storage_.heap.size = 0;
                  tmp.storage_.heap.capacity = 0;
                  tmp.is_heap_ = false;
            } else {
                  std::memcpy(b.storage_.sso, tmp.storage_.sso, tmp.sso_size_ + 1);
                  b.sso_size_ = tmp.sso_size_;
                  b.is_heap_ = false;
            }
      }

      std::size_t size() const noexcept {
            return is_heap_ ? storage_.heap.size : sso_size_;
      }

      std::size_t capacity() const noexcept {
            return is_heap_ ? storage_.heap.capacity : SSO_CAP;
      }

      bool using_heap() const noexcept {
            return is_heap_;
      }

      const char* c_str() const noexcept {
            return active_ptr();
      }

      char& operator[](std::size_t idx) noexcept {
            return active_ptr()[idx];
      }

      const char& operator[](std::size_t idx) const noexcept {
            return active_ptr()[idx];
      }

      void reserve(std::size_t new_cap) {
            if (new_cap <= capacity()) {
                  return;
            }
            if (!is_heap_) {
                  promote_to_heap(new_cap);
                  return;
            }
            std::size_t old_size = storage_.heap.size;
            char* buf = new char[new_cap + 1];
            std::memcpy(buf, storage_.heap.data, old_size + 1);
            delete[] storage_.heap.data;
            storage_.heap.data = buf;
            storage_.heap.capacity = new_cap;
      }

      void push_back(char ch) {
            std::size_t cur_size = size();
            std::size_t cur_cap = capacity();
            if (cur_size + 1 > cur_cap) {
                  std::size_t target = next_capacity(cur_cap, cur_size + 1);
                  reserve(target);
            }
            active_ptr()[cur_size] = ch;
            set_size(cur_size + 1);
      }

      void append(const char* str) {
            if (!str) {
                  throw std::invalid_argument("null C-string");
            }
            std::size_t add_len = std::strlen(str);
            std::size_t cur_size = size();
            std::size_t cur_cap = capacity();
            if (cur_size + add_len > cur_cap) {
                  std::size_t target = next_capacity(cur_cap, cur_size + add_len);
                  reserve(target);
            }
            std::memcpy(active_ptr() + cur_size, str, add_len + 1);
            set_size(cur_size + add_len);
      }
};
```

## 4. How to read this code (the important parts)

| Piece | What it means |
|---|---|
| `union Storage` | One memory block that can be *either* a heap descriptor *or* a 16-byte inline buffer |
| `is_heap_` | Tells which union member is currently real |
| `promote_to_heap()` | String grew past 15 chars → allocate heap buffer, copy chars in |
| `release()` | Destructor helper: `delete[]` the heap buffer, or just reset the inline buffer |
| Copy constructor | **Deep copy** — new buffer, new allocation, never shares memory |
| Move constructor | **Steal** the pointer in O(1) instead of copying — the source is left empty |
| `operator=(MiniString rhs)` + `swap` | Copy-and-swap: self-assignment-safe and exception-safe assignment |
| `next_capacity()` | Growth policy: capacity doubles, like `std::vector` |

## 5. Quick Revision

- `std::string` stores short strings **inside the object** (SSO) and long
  strings on the **heap** — this file shows how.
- The union holds both storage kinds; `is_heap_` says which one is active.
- Copying must be a **deep copy**; moving **steals** the buffer.
- Destructor must `delete[]` exactly when `is_heap_` is true — the classic
  "who owns the memory" rule from Module 2.
- This is reference material — using `string` never requires knowing it.

## What to Learn Next

- `std::vector` — the same SSO-style growth thinking, for numbers
- Rule of Three/Five (destructor, copy, move) in C++
- How `std::string::reserve()` and growth factor affect performance
