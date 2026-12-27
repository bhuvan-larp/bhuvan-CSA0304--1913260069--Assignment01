# Task 5: Call stack of fact(4) and tree of fib(5)

**fact(4), build-up** (stack grows down the page):

```
| fact(4)  waits for 4 * fact(3) |   recursive case
| fact(3)  waits for 3 * fact(2) |   recursive case
| fact(2)  waits for 2 * fact(1) |   recursive case
| fact(1)  returns 1             |   BASE case (top of stack)
```

**Unwinding:**

```
fact(1) = 1
fact(2) = 2 * 1 = 2
fact(3) = 3 * 2 = 6
fact(4) = 4 * 6 = 24
```

4 calls in total.

**fib(5)** (* = base case, others recursive):

```
                          fib(5)
                  /                    \
             fib(4)                     fib(3)
            /      \                   /      \
       fib(3)      fib(2)         fib(2)      fib(1)*
       /    \      /    \         /    \
  fib(2)  fib(1)* fib(1)* fib(0)* fib(1)* fib(0)*
  /    \
fib(1)* fib(0)*
```

15 calls: 7 recursive and 8 base. This matches 2F(6) - 1 = 15.
