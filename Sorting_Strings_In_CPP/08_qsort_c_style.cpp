/*
 * ============================================================
 * Method 8: qsort (the C-language way) with C-strings
 * ============================================================
 *
 * IDEA
 *   qsort comes from C (<cstdlib>). It is a generic sort that works
 *   on raw memory, so it needs to be told:
 *     1. base        : pointer to the first element
 *     2. count       : number of elements
 *     3. element size: size in bytes of ONE element
 *     4. comparator  : a function that returns
 *            < 0  if a should come before b
 *            = 0  if they are equal
 *            > 0  if a should come after b
 *
 * C-STRINGS
 *   Here each element is a `const char*` (pointer to text).
 *   So the comparator receives POINTERS TO those pointers
 *   (const void* -> const char**). We cast, dereference once to
 *   get the real `const char*`, then compare with strcmp().
 *
 * WARNING
 *   Do NOT use qsort on std::string objects. qsort moves memory
 *   with raw copies (like memcpy), which is unsafe for C++ objects
 *   that manage their own memory. Use std::sort for std::string.
 *
 * COMPLEXITY
 *   Time : O(n log n) on average (the standard does not guarantee
 *          the algorithm, so the worst case depends on the library)
 *   Space: implementation-defined
 *   Stable: NO (not guaranteed)
 *
 * WHEN TO USE
 *   C code, or when you must work with char* arrays and C APIs.
 */

#include <cstdlib>   // qsort
#include <cstring>   // strcmp
#include <iostream>
using namespace std;

// Comparator for qsort.
// a and b point to ELEMENTS of the array; each element is a const char*,
// so a and b are really of type (const char**).
int compareCStrings(const void* a, const void* b) {
    const char* s1 = *(const char**)a;  // first string
    const char* s2 = *(const char**)b;  // second string
    return strcmp(s1, s2);              // <0, 0, or >0 (lexicographic)
}

int main() {
    const char* words[] = {"banana", "apple", "Cherry", "date",
                           "fig", "apple", "Banana"};

    // Number of elements = total bytes / bytes of one element.
    int n = sizeof(words) / sizeof(words[0]);

    cout << "Before: ";
    for (int i = 0; i < n; i++) cout << words[i] << " ";
    cout << "\n";

    // qsort(base, count, size_of_one_element, comparator)
    qsort(words, n, sizeof(const char*), compareCStrings);

    cout << "After : ";
    for (int i = 0; i < n; i++) cout << words[i] << " ";
    cout << "\n";
    // Expected: Banana Cherry apple apple banana date fig
    return 0;
}
