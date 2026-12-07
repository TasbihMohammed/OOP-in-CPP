/*
 * ============================================================
 * Method 3: std::stable_sort
 * ============================================================
 *
 * IDEA
 *   Works exactly like std::sort, but it is STABLE:
 *   if two elements are considered "equal" by the comparator,
 *   they keep the same relative order they had before sorting.
 *
 * WHY STABILITY MATTERS
 *   Imagine we sort by LENGTH only. "banana", "Cherry", "Banana"
 *   all have length 6, so they are "equal" for this comparator.
 *   - std::sort   may shuffle them in any order.
 *   - stable_sort keeps them as: banana, Cherry, Banana
 *     (the same order they appeared in the input).
 *   This is very useful for multi-step sorting (e.g., first sort
 *   alphabetically, then stable-sort by length: strings of equal
 *   length stay alphabetical).
 *
 * HOW IT WORKS INTERNALLY
 *   Usually a merge sort. It tries to allocate a temporary buffer.
 *
 * COMPLEXITY
 *   Time : O(n log n) when extra memory is available
 *          (O(n log^2 n) if it cannot allocate the buffer)
 *   Space: O(n)  (temporary buffer)
 *   Stable: YES
 */

#include <algorithm>   // std::stable_sort
#include <iostream>
#include <string>
#include <vector>
using namespace std;

void print(const string& title, const vector<string>& v) {
    cout << title << ": ";
    for (const string& s : v) cout << s << " ";
    cout << "\n";
}

int main() {
    vector<string> words = {"banana", "apple", "Cherry", "date",
                            "fig", "apple", "Banana"};
    print("Before", words);

    // Compare ONLY by length. Strings with the same length are
    // "equivalent", so stable_sort keeps their original order.
    stable_sort(words.begin(), words.end(),
                [](const string& a, const string& b) {
                    return a.size() < b.size();
                });

    print("After ", words);
    // Expected: fig date apple apple banana Cherry Banana
    //           ^^^ the three 6-letter words keep input order ^^^
    return 0;
}
