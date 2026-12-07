/*
 * ============================================================
 * Method 1: std::sort  (the simplest and most common way)
 * ============================================================
 *
 * IDEA
 *   std::sort lives in <algorithm>. You give it two iterators
 *   (the beginning and the end of your container) and it sorts
 *   everything between them in place.
 *
 * HOW STRINGS ARE COMPARED
 *   std::string already defines operator<, which compares two
 *   strings "lexicographically" (like a dictionary), character
 *   by character, using the character codes (ASCII).
 *   Important: uppercase letters ('A'-'Z' = 65-90) have SMALLER
 *   codes than lowercase letters ('a'-'z' = 97-122).
 *   So "Banana" comes BEFORE "apple".
 *
 * COMPLEXITY
 *   Time : O(n log n)  (n = number of strings)
 *   Space: O(log n)    (internal recursion)
 *   Stable: NO (equal strings may change their relative order)
 *
 * WHEN TO USE
 *   Almost always, when you just need a normal alphabetical sort.
 */

#include <algorithm>   // std::sort
#include <iostream>    // std::cout
#include <string>      // std::string
#include <vector>      // std::vector
using namespace std;

// Small helper that prints a vector of strings on one line.
void print(const string& title, const vector<string>& v) {
    cout << title << ": ";
    for (const string& s : v) cout << s << " ";
    cout << "\n";
}

int main() {
    // Our sample data (note the mix of upper/lower case and a duplicate).
    vector<string> words = {"banana", "apple", "Cherry", "date",
                            "fig", "apple", "Banana"};

    print("Before", words);

    // words.begin() -> iterator to the first element
    // words.end()   -> iterator to one past the last element
    // sort() rearranges the elements in ascending order.
    sort(words.begin(), words.end());

    print("After ", words);
    // Expected: Banana Cherry apple apple banana date fig
    return 0;
}
