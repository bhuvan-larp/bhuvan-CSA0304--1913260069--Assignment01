# Task 8: Return codes, assert() and exit()

| Method | Behaviour | Suits |
|---|---|---|
| Return code | Caller is told and decides what to do | Expected run-time conditions |
| assert() | Aborts with file and line; removed by -DNDEBUG | Programming errors during development |
| exit() | Ends the whole program | Unrecoverable errors in an application, not in a library |

**Choice for `st_pop`: return codes.** Undo on an empty history is a normal user action, not a bug. An editor must not quit and lose the document because the user pressed Undo once too often. `assert` disappears with `-DNDEBUG`, and `exit` takes the decision away from the caller. The value is returned through a pointer, so every int stays a legal action code.
