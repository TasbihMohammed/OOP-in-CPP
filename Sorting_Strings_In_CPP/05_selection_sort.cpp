/*
 * ============================================================
 * Method 5: Selection Sort (manual implementation)
 * ============================================================
 *
 * IDEA
 *   Split the list into two parts: a SORTED part (left) and an
 *   UNSORTED part (right). In every step:
 *     1. Find the smallest element in the unsorted part.
 *     2. Swap it with the first element of the unsorted part.
 *     3. The sorted part grows by one element.
 *
 * EXAMPLE: [c, a, b]
 *   i=0: smallest in [c,a,b] is 'a' -> swap with c -> [a, c, b]
 *   i=1: smallest in [c,b]   is 'b' -> swap with c -> [a, b, c]
 *   done.
 *
 * KEY PROPERTY
 *   It performs at most n-1 swaps (very few), but ALWAYS does
 *   about n^2/2 comparisons, even if the input is already sorted.
 *
 * COMPLEXITY
 *   Time : Best/Average/Worst all O(n^2)
 *   Space: O(1) (in place)
 *   Stable: NO (the long-distance swap can jump an element over
 *           an equal element and change their relative order)
 *
 * WHEN TO USE
 *   Only for learning, or when swaps are extremely expensive.
 */

#include <iostream>
#include <string>
#include <utility>
#include <vector>
using namespace std;

void print(const string& title, const vector<string>& v) {
    cout << title << ": ";
    for (const string& s : v) cout << s << " ";
    cout << "\n";
}

void selectionSort(vector<string>& v) {
    int n = (int)v.size();

    // i = the position where the next smallest element must go.
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;  // assume the first unsorted element is smallest

        // Scan the rest of the list to find the real smallest one.
        for (int j = i + 1; j < n; j++) {
            if (v[j] < v[minIdx])
                minIdx = j;  // found a smaller string, remember its index
        }

        // Put the smallest element in position i (one swap per pass).
        if (minIdx != i)
            swap(v[i], v[minIdx]);
    }
}

int main() {
    vector<string> words = {"banana", "apple", "Cherry", "date",
                            "fig", "apple", "Banana"};
    print("Before", words);
    selectionSort(words);
    print("After ", words);
    // Expected: Banana Cherry apple apple banana date fig
    return 0;
}
