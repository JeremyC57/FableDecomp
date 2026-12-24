# Class tables of all landed rows compared with Fable.exe (2026-12-24, base bf63296273)

Every landed row whose object holds a class table was compiled (11,246 files, 10,981 with a readable table that is not a local stand-in's only) and every slot was compared with Fable.exe.

| File | What |
|---|---|
| `TABLES.tsv` | tables with a slot that leads to another function than in Fable.exe. Class A (209): every object that holds the table is wrong. Class B (338): another object has a copy without this error, but the linker may pick the wrong one |
| `SLOTS.tsv` | the wrong slots of those tables: slot, function in Fable.exe, its landed name, the name in our object, rows |
| `SHARED_NAMES.tsv` | 10 made-up class names whose table name stands for several different tables of Fable.exe |
| `NAMES.tsv` | slots whose name belongs to no landed row (4,133 pairs; 3,973 of the functions are landed under another name): a link error, not a wrong call. SAMECODE: our name belongs to another function with the same code |
| `NO_ADDRESS.tsv` | table names without a line in reloc_bindings.tsv, mostly abstract bases and local stand-ins; not compared |

Kinds in `SLOTS.tsv`: OTHER = another landed function; PURE = our slot is __purecall, Fable.exe has a function; STUB = our slot has a function, Fable.exe has __purecall (mostly abstract bases; least urgent).
A deleting destructor counts as right under the ??_G or the ??_E name. Limits: thin rows are not compiled apart (their object is that of the row they include), 4 files gave no result (0x00C28DC0, 0x00C28E50, 0x00C298D0 not compiled; 0x0076A990 read separately, right), and a row whose symbol cache was missing is not in the sweep.
`tabsweep.py` compiles and compares, `tabfinal.py` writes these files; both need the retail exe.
