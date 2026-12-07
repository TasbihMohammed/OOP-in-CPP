/*
 * ============================================================
 * Method 4: Bubble Sort (manual implementation)
 * ============================================================
 *
 * IDEA
 *   Repeatedly walk through the list and compare each pair of
 *   NEIGHBORING elements. If a pair is in the wrong order, swap
 *   them. After each full pass, the largest remaining element
 *   "bubbles up" to its final position at the end.
 *
 * EXAMPLE (numbers shown as letters): [c, a, b]
 *   Pass 1: compare (c,a) -> swap -> [a, c, b]
 *           compare (c,b) -> swap -> [a, b, c]   <- 'c' is in place
 *   Pass 2: compare (a,b) -> OK    -> done (no swaps = sorted)
 *
 * OPTIMIZATION USED HERE
 *   The `swapped` flag: if a whole pass makes NO swaps, the list
 *   is already sorted, so we stop early. This makes the best case
 *   (already sorted input) O(n).
 *
 * COMPLEXITY
 *   Time : Best O(n), Average O(n^2), Worst O(n^2)
 *   Space: O(1) (in place)
 *   Stable: YES (we only swap when strictly greater)
 *
 * WHEN TO USE
 *   Only for learning. It is slow for big inputs.
 */

#include <iostream>
#include <string>
#include <utility>   // std::swap
#include <vector>
using namespace std;

void print(const string& title, const vector<string>& v) {
    cout << title << ": ";
    for (const string& s : v) cout << s << " ";
    cout << "\n";
}

void bubbleSort(vector<string>& v) {
    int n = (int)v.size();

    // Each outer iteration is one "pass" over the list.
    // After pass i, the last i elements are already in place.
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;  // did we swap anything in this pass?

        // Compare neighbors. We stop at n-i-1 because the last
        // i elements are already sorted.
        for (int j = 0; j < n - i - 1; j++) {
            // string operator> compares lexicographically.
            if (v[j] > v[j + 1]) {
                swap(v[j], v[j + 1]);  // put the pair in order
                swapped = true;
            }
        }

        // No swaps in a full pass => everything is sorted already.
        if (!swapped) break;
    }
}

int main() {
    vector<string> words = {"banana", "apple", "Cherry", "date",
                            "fig", "apple", "Banana"};
    print("Before", words);
    bubbleSort(words);
    print("After ", words);
    // Expected: Banana Cherry apple apple banana date fig
    return 0;
}
