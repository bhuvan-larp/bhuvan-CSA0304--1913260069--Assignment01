# Task 12: Sparse vs full at different densities

Bytes: full is always 40,000; triplet is 12(t + 1). The break-even is t = 3332, so 30% favours triplet and 40% favours full.
Time: full transpose touches all 10,000 cells whatever the density, while fast transpose does O(columns + t) work plus one allocation. Read the time columns in your output to see where the triplet stops being faster.
