/*
 * ============================================================
 * Method 6: Insertion Sort (manual implementation)
 * ============================================================
 *
 * IDEA
 *   Works like sorting playing cards in your hand. The left part
 *   of the list is always sorted. Take the next element (the
 *   "key") and slide it LEFT into the correct place inside the
 *   sorted part, shifting bigger elements one step to the right.
 *
 * EXAMPLE: [c, a, b]
 *   i=1: key='a'. 'c' > 'a' -> shift 'c' right -> insert 'a' -> [a, c, b]
 *   i=2: key='b'. 'c' > 'b' -> shift 'c' right.
 *        'a' > 'b'? no -> insert 'b'            -> [a, b, c]
 *
 * KEY PROPERTY
 *   Very fast on lists that are already (almost) sorted, because
 *   few shifts are needed. Also good for small lists.
 *
 * COMPLEXITY
 *   Time : Best O(n) (already sorted), Average/Worst O(n^2)
 *   Space: O(1) (in place)
 *   Stable: YES (we shift only while strictly greater)
 *
 * WHEN TO USE
 *   Small inputs, nearly-sorted inputs, or for learning. Real
 *   library sorts even use it internally for tiny sub-arrays.
 */

#include <iostream>
#include <string>
#include <vector>
using namespace std;

void print(const string& title, const vector<string>& v) {
    cout << title << ": ";
    for (const string& s : v) cout << s << " ";
    cout << "\n";
}

void insertionSort(vector<string>& v) {
    // Element 0 alone is a sorted list, so start from index 1.
    for (int i = 1; i < (int)v.size(); i++) {
        string key = v[i];  // the element we want to insert
        int j = i - 1;      // last index of the sorted part

        // Shift every string that is greater than `key` one slot
        // to the right to open a gap for `key`.
        while (j >= 0 && v[j] > key) {
            v[j + 1] = v[j];
            j--;
        }

        // The gap is at j+1: place the key there.
        v[j + 1] = key;
    }
}

int main() {
    vector<string> words = {"banana", "apple", "Cherry", "date",
                            "fig", "apple", "Banana"};
    print("Before", words);
    insertionSort(words);
    print("After ", words);
    // Expected: Banana Cherry apple apple banana date fig
    return 0;
}
