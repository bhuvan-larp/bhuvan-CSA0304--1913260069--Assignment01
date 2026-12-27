# Task 12: Recommendation for the portal

The output compares the three methods for 50,000 records and 20,000 look-ups.
**Recommendation:** sort once with `qsort` (O(n log n) on typical library implementations) and use binary search (O(log n) per look-up). Linear search costs O(n) for every look-up, and insertion sort pays an O(n^2) price up front that grows quickly with more records. Confirm with the totals in your own output.
If records keep arriving, the sorted order has to be maintained, and a balanced tree or hash table would then be worth considering.
