/*
 * ============================================================
 * Method 7: std::multiset (sorted automatically on insert)
 * ============================================================
 *
 * IDEA
 *   std::set / std::multiset are containers built on a balanced
 *   binary search tree (red-black tree). Every element you insert
 *   is placed in its correct sorted position automatically.
 *   When you iterate over the container, you get the elements in
 *   sorted order. So "sorting" = "inserting everything".
 *
 * set vs multiset
 *   - std::set      : removes DUPLICATES (keeps one copy of "apple").
 *   - std::multiset : keeps duplicates.
 *   Use multiset if you want a plain sort that keeps all items.
 *
 * CUSTOM ORDER
 *   You can pass a comparator as a template argument, e.g.
 *   multiset<string, greater<string>> for descending order.
 *
 * COMPLEXITY
 *   Time : O(n log n) total (each insert is O(log n))
 *   Space: O(n) (extra memory for tree nodes)
 *   Stable: YES (equal elements keep insertion order in C++11+)
 *
 * WHEN TO USE
 *   When data keeps arriving and you need it sorted at all times
 *   (insert/erase/search in O(log n)). For a one-time sort of an
 *   existing vector, std::sort is faster and uses less memory.
 */

#include <functional>  // std::greater
#include <iostream>
#include <set>         // std::set, std::multiset
#include <string>
#include <vector>
using namespace std;

int main() {
    vector<string> words = {"banana", "apple", "Cherry", "date",
                            "fig", "apple", "Banana"};

    // Build the multiset from the whole vector. The constructor
    // inserts each element one by one, keeping the tree ordered.
    multiset<string> ms(words.begin(), words.end());

    cout << "multiset (ascending, keeps duplicates): ";
    for (const string& s : ms) cout << s << " ";   // already sorted
    cout << "\n";

    // set removes duplicates: "apple" appears only once here.
    set<string> st(words.begin(), words.end());
    cout << "set      (ascending, unique only)     : ";
    for (const string& s : st) cout << s << " ";
    cout << "\n";

    // Descending order using a comparator as a template argument.
    multiset<string, greater<string>> desc(words.begin(), words.end());
    cout << "multiset (descending)                 : ";
    for (const string& s : desc) cout << s << " ";
    cout << "\n";

    // Bonus: copy the sorted result back into a vector if needed.
    vector<string> sorted(ms.begin(), ms.end());
    cout << "Copied back to vector, size = " << sorted.size() << "\n";
    return 0;
}
