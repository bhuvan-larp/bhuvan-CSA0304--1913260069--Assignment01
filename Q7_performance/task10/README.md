# Task 10: Insertion vs selection sort timing

Both are O(n^2), so doubling n should multiply the time by about 4. The times are in the output, `times.csv` and the plot `plot.png`.
Selection sort always makes about n^2/2 comparisons but few swaps. Insertion sort makes about n^2/4 comparisons on random input, each with a data move. Which is faster depends on the compiler and CPU, so go by your own measurements.
