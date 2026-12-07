/*
 * ============================================================
 * Method 9: Sorting the CHARACTERS of one string with std::sort
 * ============================================================
 *
 * DIFFERENT PROBLEM
 *   Methods 1-8 sort a LIST of strings. Here we sort the letters
 *   INSIDE a single string:   "programming" -> "aggimmnoprr"
 *
 * IDEA
 *   A std::string is a container of chars, so it has begin() and
 *   end() iterators and std::sort works on it directly. Characters
 *   are compared by their ASCII code.
 *
 * COMMON USES
 *   - Checking if two words are anagrams
 *     ("listen" and "silent" both become "eilnst").
 *   - Grouping anagrams together using the sorted word as a key.
 *
 * COMPLEXITY
 *   Time : O(m log m)  (m = number of characters in the string)
 *   Space: O(log m)
 *   Stable: not relevant (equal chars are indistinguishable)
 */

#include <algorithm>
#include <iostream>
#include <string>
using namespace std;

// Returns true if both strings contain exactly the same letters.
bool isAnagram(string a, string b) {   // passed by value = we sort copies
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    return a == b;
}

int main() {
    string s = "programming";
    cout << "Before: " << s << "\n";

    sort(s.begin(), s.end());          // sort the characters in place

    cout << "After : " << s << "\n";   // aggimmnoprr

    // Bonus: anagram check built on top of character sorting.
    cout << "listen / silent anagram? "
         << (isAnagram("listen", "silent") ? "yes" : "no") << "\n";
    cout << "apple  / pearl  anagram? "
         << (isAnagram("apple", "pearl") ? "yes" : "no") << "\n";
    return 0;
}
