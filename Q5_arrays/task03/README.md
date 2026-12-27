# Task 3: loc_row() and loc_col()

Both functions return an address for any bounds, base and element size. `loc_row` is checked against real pointer arithmetic on `A[-5..10][3..20]`. C stores arrays in row-major order, so `loc_col` is a formula only and is not compared with a C array.
