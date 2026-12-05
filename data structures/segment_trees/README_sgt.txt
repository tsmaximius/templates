For these segment tree templates, I implemented solutions for standard operations on each type of segment tree:

Basic Segment Tree (basic_sgt):
    • Add a value (val) to the element at position pos.
    • Find the sum of elements in the range [l, r].

Lazy Segment Tree (lazy_sgt):
    • Add an integer (val) to all elements in the range [l, r].
    • Find the maximum value among elements in the range [l, r].

Implicit / Dynamic Segment Tree (implicit_sgt):
    • Add a value (val) to the element at position pos.
    • Find the sum of elements in the range [l, r].
    • Note: The coordinate range (number of elements) can be very large.

Persistent Segment Tree (persistent_sgt):
    • Add a value (val) to the element at position pos and create a new version of the segment tree.
    • Find the sum of elements in the range [l, r] in a given version (ver).

Merge Sort Tree (mst):
    • Find the number of elements strictly lower than a given value (val) in the range [l, r].