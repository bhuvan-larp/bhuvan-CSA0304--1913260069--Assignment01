# Task 8: Abstraction and information hiding

**Changed:** one compile flag (`-DUSE_LIST`), which selects the struct definition and the implementation file.
**Unchanged:** every line of the driver, the function names, parameters, return values and the results of each command.

The driver depends on *what* a queue does (the specification), not on *how* it is stored. That is abstraction. Keeping the storage details out of the driver is information hiding, so the representation can change without editing the client.
The index columns show `-` for the list, because a list has no array positions.
