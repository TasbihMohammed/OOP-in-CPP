# Sorting Strings in C++ — 10 Different Approaches


There are two flavors of the problem:

| Problem | Example | Methods |
|---|---|---|
| **A. Sort a list of strings** | `{"banana","apple","fig"}` → `{"apple","banana","fig"}` | 1 – 8 |
| **B. Sort the characters inside one string** | `"programming"` → `"aggimmnoprr"` | 9 – 10 |

All files use the same sample data so the results are easy to compare:

```
banana apple Cherry date fig apple Banana
```

---

## How to compile and run

Any C++11 (or newer) compiler works. Example with g++:

```bash
g++ -std=c++17 -Wall -Wextra 01_std_sort.cpp -o 01_std_sort
./01_std_sort            # Linux / macOS
01_std_sort.exe          # Windows
```

Compile and run every file at once (Linux / macOS):

```bash
for f in *.cpp; do g++ -std=c++17 "$f" -o "${f%.cpp}" && echo "=== $f" && "./${f%.cpp}"; done
```

---

## Files overview

| # | File | Method | Solves |
|---|------|--------|--------|
| 1 | `01_std_sort.cpp` | `std::sort` | A |
| 2 | `02_sort_with_comparator.cpp` | `std::sort` + custom comparator (lambda) | A |
| 3 | `03_stable_sort.cpp` | `std::stable_sort` | A |
| 4 | `04_bubble_sort.cpp` | Bubble Sort (manual) | A |
| 5 | `05_selection_sort.cpp` | Selection Sort (manual) | A |
| 6 | `06_insertion_sort.cpp` | Insertion Sort (manual) | A |
| 7 | `07_multiset.cpp` | `std::multiset` / `std::set` | A |
| 8 | `08_qsort_c_style.cpp` | `qsort` with C-strings | A |
| 9 | `09_sort_characters_std.cpp` | `std::sort` on the characters of a string | B |
| 10 | `10_counting_sort_characters.cpp` | Counting Sort on characters | B |

---

## Main comparison table

`n` = number of strings, `m` = number of characters in one string, `k` = alphabet size (256).

| # | Method | Core idea | Best | Average | Worst | Extra space | Stable | In place |
|---|--------|-----------|------|---------|-------|-------------|:------:|:--------:|
| 1 | `std::sort` | Library sort (introsort: quicksort + heapsort + insertion sort) | O(n log n) | O(n log n) | O(n log n) | O(log n) | No | Yes |
| 2 | `std::sort` + comparator | Same as above, but *you* define "who comes first" | O(n log n) | O(n log n) | O(n log n) | O(log n) | No | Yes |
| 3 | `std::stable_sort` | Library merge sort; equal elements keep their original order | O(n log n) | O(n log n) | O(n log n)* | O(n) | **Yes** | No |
| 4 | Bubble Sort | Swap neighbors that are out of order; big values "bubble" to the end | O(n) | O(n²) | O(n²) | O(1) | **Yes** | Yes |
| 5 | Selection Sort | Repeatedly pick the smallest remaining item and put it in place | O(n²) | O(n²) | O(n²) | O(1) | No | Yes |
| 6 | Insertion Sort | Insert each item into the already-sorted left part (like sorting cards) | O(n) | O(n²) | O(n²) | O(1) | **Yes** | Yes |
| 7 | `std::multiset` | Balanced tree keeps items sorted as you insert them | O(n log n) | O(n log n) | O(n log n) | O(n) | **Yes** | No |
| 8 | `qsort` (C style) | Generic C sort on raw memory using a comparator function | O(n log n) | O(n log n) | Depends on library** | Depends | No | Yes |
| 9 | `std::sort` on chars | Treat the string as a container of chars and sort it | O(m log m) | O(m log m) | O(m log m) | O(log m) | n/a | Yes |
| 10 | Counting Sort | Count each character, then rebuild the string in order | O(m + k) | O(m + k) | O(m + k) | O(k) | n/a | No |

\* O(n log² n) if the library cannot allocate its temporary buffer.
\** The C standard does not specify which algorithm `qsort` uses. Some implementations can degrade to O(n²) in rare cases.

> **Hidden cost of strings:** comparing two strings is *not* O(1). It costs up to O(L), where L
> is the length of the shorter string. So the real cost of the O(n log n) methods is roughly
> **O(n · L · log n)**. Counting sort avoids comparisons entirely.

---

## Detailed notes on each method

### 1. `std::sort`
- **Idea:** call `sort(v.begin(), v.end())`. `std::string` already knows how to compare itself.
- **Pros:** shortest code, very fast, hard to get wrong.
- **Cons:** not stable; uppercase letters come before lowercase (ASCII order).
- **Use when:** you just need a normal sort. This is the default choice.

### 2. `std::sort` + comparator
- **Idea:** pass a lambda `(a, b) -> bool` that returns `true` if `a` must come before `b`.
- **Shown examples:** descending order, by length, case-insensitive.
- **Pros:** unlimited flexibility.
- **Cons:** the comparator must be a *strict* ordering (`<`, never `<=`) or the behavior is undefined.
- **Use when:** you need a custom rule (length, case-insensitive, by last letter, ...).

### 3. `std::stable_sort`
- **Idea:** same interface as `sort`, but equal elements keep their input order.
- **Pros:** perfect for multi-level sorting (e.g. sort alphabetically first, then stable-sort by length).
- **Cons:** uses extra memory (O(n)) and can be slightly slower than `sort`.
- **Use when:** the order of "equal" items matters.

### 4. Bubble Sort
- **Idea:** compare neighbors and swap if wrong; repeat until a full pass makes no swaps.
- **Pros:** very simple; the early-exit flag makes already-sorted input O(n).
- **Cons:** slow (O(n²)); many swaps.
- **Use when:** learning only.

### 5. Selection Sort
- **Idea:** find the minimum of the unsorted part and swap it to the front.
- **Pros:** at most n−1 swaps; simple.
- **Cons:** always O(n²) comparisons, even for sorted input; not stable.
- **Use when:** learning, or when swaps are extremely expensive.

### 6. Insertion Sort
- **Idea:** take the next item and slide it left into its correct position.
- **Pros:** excellent on small or nearly-sorted data; stable; adaptive.
- **Cons:** O(n²) on random or reversed data.
- **Use when:** small inputs, or learning. Real libraries use it for tiny sub-ranges.

### 7. `std::multiset` / `std::set`
- **Idea:** inserting into the container *is* the sorting. Iterating gives sorted output.
- **`set` vs `multiset`:** `set` removes duplicates; `multiset` keeps them.
- **Pros:** data stays sorted while you keep adding/removing; O(log n) insert, erase, and search.
- **Cons:** more memory (one tree node per element); slower than `sort` for a one-time sort.
- **Use when:** data arrives continuously and must always be sorted, or you need unique sorted values (`set`).

### 8. `qsort` (C style)
- **Idea:** generic C function using a comparator that returns negative / zero / positive (like `strcmp`).
- **Pros:** works with plain C arrays and C APIs.
- **Cons:** verbose, type-unsafe (`void*` casts), no stability guarantee.
- **Warning:** never use `qsort` on `std::string` objects — it moves them with raw memory copies, which is unsafe.
- **Use when:** you are in C code or must sort `char*` arrays.

### 9. `std::sort` on the characters of one string
- **Idea:** a `std::string` is a container of `char`, so `sort(s.begin(), s.end())` works.
- **Bonus in the file:** an anagram checker (two words are anagrams if their sorted letters are equal).
- **Use when:** you need the letters of a word in order.

### 10. Counting Sort on characters
- **Idea:** count how many times each character appears, then write them back in order.
- **Pros:** linear time O(m + k), no comparisons.
- **Cons:** only works for small fixed ranges like characters or digits, not for sorting whole words.
- **Use when:** the string is long and the alphabet is small.

---

## Quick decision guide

| Your situation | Best choice |
|---|---|
| Normal alphabetical sort of a `vector<string>` | **Method 1** |
| Custom rule (length, case-insensitive, descending) | **Method 2** |
| Equal items must keep their original order | **Method 3** |
| Data keeps arriving and must stay sorted | **Method 7** |
| Remove duplicates *and* sort | **Method 7** with `std::set` |
| Working with `char*` arrays in C | **Method 8** |
| Sort letters inside one word | **Method 9**, or **Method 10** for very long strings |
| Learning how sorting algorithms work | **Methods 4, 5, 6** |

---

## Important things to remember

1. **ASCII order:** by default `'A' < 'a'`, so `"Banana" < "apple"`. Use the case-insensitive comparator from Method 2 if you want dictionary-style order.
2. **Same result, different performance:** all methods in group A produce the same ascending order on this data (except where a custom rule is used). The difference is speed, memory, and stability.
3. **Prefer the standard library:** in real projects use `std::sort` (or `std::stable_sort`). Write manual sorts only to learn.
4. **Stable** means equal elements keep their relative input order. It only matters when "equal" items can still be told apart (for example, same length but different words).

---
