/*
 * ============================================================
 * Method 10: Counting Sort for the characters of a string
 * ============================================================
 *
 * IDEA
 *   Instead of comparing characters, COUNT how many times each
 *   character appears, then rebuild the string by writing each
 *   character as many times as it was counted, in character-code
 *   order. No comparisons at all!
 *
 * EXAMPLE: "banana"
 *   counts: a=3, b=1, n=2
 *   rebuild in order: "aaa" + "b" + "nn" = "aaabnn"
 *
 * STEPS
 *   1. Create an array `count[256]` filled with zeros
 *      (256 = number of possible char values).
 *   2. For each character c in the string: count[c]++.
 *   3. For code = 0..255: append the character `code`,
 *      count[code] times, to the result.
 *
 * COMPLEXITY
 *   Time : O(m + k) where m = string length, k = alphabet size
 *          (k = 256 here, a constant) -> effectively O(m)
 *   Space: O(k) for the counting array (+ the result string)
 *   Stable: not relevant for single characters
 *
 * WHEN TO USE
 *   Long strings with a SMALL alphabet (letters, digits). It beats
 *   std::sort (O(m log m)) there. It does not work for sorting
 *   whole words, only for small fixed-range keys like characters.
 */

#include <iostream>
#include <string>
using namespace std;

string countingSortChars(const string& s) {
    // 256 slots: one for every possible unsigned char value.
    // {} initializes all slots to 0.
    int count[256] = {};

    // Step 1: count occurrences of each character.
    // Cast to unsigned char so negative char values (non-ASCII)
    // never become a negative array index.
    for (char c : s)
        count[(unsigned char)c]++;

    // Step 2: rebuild the string in increasing character order.
    string result;
    result.reserve(s.size());  // avoid repeated reallocations

    for (int code = 0; code < 256; code++) {
        // append(n, ch) adds the character `ch` n times.
        result.append(count[code], (char)code);
    }
    return result;
}

int main() {
    string s = "programming";
    cout << "Before: " << s << "\n";
    cout << "After : " << countingSortChars(s) << "\n";  // aggimmnoprr
    return 0;
}
