/*
 * ============================================================
 * Method 2: std::sort with a custom comparator (lambda)
 * ============================================================
 *
 * IDEA
 *   std::sort accepts an optional 3rd argument: a function that
 *   decides the order. It receives two elements (a, b) and must
 *   return TRUE if `a` should come BEFORE `b`.
 *   This lets us sort by ANY rule we want.
 *
 * RULES FOR A GOOD COMPARATOR
 *   - Use strict "less than" (<), never "<=". Using <= can crash
 *     or give undefined behavior.
 *   - It must be consistent: if comp(a,b) is true then comp(b,a)
 *     must be false.
 *
 * This file shows 3 common examples:
 *   (a) Descending (Z -> A)
 *   (b) By length (shortest first, ties broken alphabetically)
 *   (c) Case-insensitive alphabetical order
 *
 * COMPLEXITY
 *   Time : O(n log n) comparisons (each comparison may cost O(L),
 *          where L is the string length)
 *   Space: O(log n)
 *   Stable: NO
 */

#include <algorithm>
#include <cctype>      // std::tolower
#include <functional>  // std::greater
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
    print("Original            ", words);

    // ---------- (a) Descending order ----------
    // std::greater<string>() is a ready-made comparator that
    // returns (a > b), so the biggest string goes first.
    vector<string> a = words;                       // work on a copy
    sort(a.begin(), a.end(), greater<string>());
    print("(a) Descending      ", a);

    // ---------- (b) Sort by length ----------
    // [](...) { ... } is a "lambda": an inline, unnamed function.
    vector<string> b = words;
    sort(b.begin(), b.end(), [](const string& x, const string& y) {
        if (x.size() != y.size())      // different lengths?
            return x.size() < y.size();// -> shorter string first
        return x < y;                  // same length -> alphabetical
    });
    print("(b) By length       ", b);

    // ---------- (c) Case-insensitive ----------
    // lexicographical_compare compares two ranges element by element.
    // We give it our own character comparison that lowers both chars
    // first, so 'B' and 'b' are treated as equal in value.
    // (We cast to unsigned char because tolower() requires a value
    //  that fits in unsigned char to be safe.)
    vector<string> c = words;
    sort(c.begin(), c.end(), [](const string& x, const string& y) {
        return lexicographical_compare(
            x.begin(), x.end(),
            y.begin(), y.end(),
            [](char p, char q) {
                return tolower((unsigned char)p) < tolower((unsigned char)q);
            });
    });
    print("(c) Case-insensitive", c);

    return 0;
}
