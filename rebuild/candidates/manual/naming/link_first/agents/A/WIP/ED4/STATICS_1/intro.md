**Problem.** For a static variable the compiler writes two functions: an initializer (`_$E1`) and an exit destructor (`_$E2`). Many of these rows were landed with a made-up variable (`g_tree_013b8c1c`), an empty class made for one address, or a made-up function name for the exit destructor. So one variable had up to four names.

**Change.** %ROWS% rows:
- 10 initializers of variables that a landed row already defines under the right name: now a thin row that includes that row.
- 11 initializers that define the variable themselves now, with its original name and type, mostly from the shared class; 9 exit destructors belong to them and include the initializer's text.
- 10 exit destructors whose initializer was right already: now a thin row of it.
- 12 rows that read one of these variables, or define it, under another name.
- 21 exit destructors that need no new text. Their object has the symbol `_$E2`, but the name table still had the made-up name; only the table line changes.

**Proof of each variable.** The order of the initializers in Ego_r.pdb is one source. The second one is in the header comment of each row: a landed function that uses the address, the constructor or destructor that is called, or the size of the object. For 0x0121A110 (`error` in ui_dirtydisc.obj) it is the place between two proven neighbours in the same object file. No variable of this kit is a best-evidence name, except the four of the sound library below.
