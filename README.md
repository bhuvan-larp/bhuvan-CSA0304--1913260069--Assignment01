# CSA03 Data Structures - Assignment 1 (CO1)

Unit I: Basics, ADT, Arrays, Recursion and Performance Analysis. Seven questions, 12 tasks each, written in C99.

| Folder | Question |
|---|---|
| [Q1_mess_billing](Q1_mess_billing/) | Q1: Hostel Mess Billing |
| [Q2_token_queue](Q2_token_queue/) | Q2: Hospital OPD Token Queue |
| [Q3_undo_stack](Q3_undo_stack/) | Q3: Text Editor Undo History |
| [Q4_smart_campus](Q4_smart_campus/) | Q4: Smart Campus Data |
| [Q5_arrays](Q5_arrays/) | Q5: Cinema Seats and Sparse Fault Grid |
| [Q6_recursion](Q6_recursion/) | Q6: Recursion: Backup Scheduling |
| [Q7_performance](Q7_performance/) | Q7: Exam Result Lookup |

Each question has `task01` to `task12`: Tasks 1-4 implementation, 5-8 design and analysis, 9-12 experiments.

## How to compile and run

Needs GCC and Python 3.

```
pip install pillow reportlab
python run_all.py
python report/build_report.py --name "Your Name" --reg "Your Reg No"
```

To compile one program by hand, run the command shown at the top of that task's `output.txt` from inside the question folder, for example:

```
cd Q1_mess_billing
mkdir -p build
gcc -std=c99 -Wall -Wextra -O2 -Icommon task02/task02.c common/mess.c -o build/t02
./build/t02
```

- Compiler, OS and flags: see `environment.txt` (rewritten by `run_all.py`).
- Linux or WSL is recommended: Q3 Task 10 (AddressSanitizer) does not work with MinGW.
- Counts are reproducible on one system; timings vary between runs and machines. Random inputs can differ between C libraries.
- `output.png` files are pictures rendered from `output.txt`. They are not screen captures.

## Sample output (Q2, the 11-operation script)

```
ENQ 101  -> ok        | front=0  rear=0  size=1
ENQ 106  -> FULL      | front=0  rear=4  size=5
DEQ      -> got 101   | front=1  rear=4  size=4
```
