# Class tables of all landed rows compared with Fable.exe (second run 2026-12-25, base 17bd819faf)

**Second run, 2026-12-25 03:05 UTC.** All files here are written anew from it. 4,601 tables compared, 2,601 without a fault, 1,043 wrong in every object (class A), 957 with a right object besides (class B), 2,000 faulty; 2,661 rows. 1,790 are too short and 109 too long (LENGTH.tsv; 1,907 and 114 in the first run). Counted by address: 156 tables of the first run are right now, 12 are new in the list because their names had no address before (8 class B, 4 class A), and **no table that was right in the first run is wrong now**. 27 went from class A to B.
Landed before this run: everything up to C_CTCTAB_1. Not in it: C_UITABLES_2 (queued), which has all the wrong rows of 70 of the faulty tables, and C_PRIMHANDLE_1.

**First run, 2026-12-24, base bf63296273** (the numbers below are its numbers):

Every landed row whose object holds a class table was compiled (11,246 files, 10,981 with a readable table that is not a local stand-in's only) and every slot was compared with Fable.exe.

**Correction, 21:45 UTC (found by account C):** 26 tables were listed too long. Behind the table stands a string whose bytes look like a code address (`END`, wide `TEXT_GUI_...`). 22 of them were wrong in `rtti-vtables-full.tsv` and `rtti-vtables.tsv` too; the generators `crawl/rtti.py` and `rtti_full.py` stop at such a word now. **Numbers that hold:** 4,573 tables compared, 2,425 without a fault, 1,208 wrong in every object (class A), 940 with a right object besides (class B); 1,907 too short, 114 too long; 2,911 rows. (23:45 UTC: 0x0125871C CUIStateDef has 25 slots, one less again.) `ALL_FAULTY.tsv` and `LENGTH.tsv` are written anew.

**Correction, 20:10 UTC (gap found by account C):** the first files compared only the slots that our table has, so tables that are too short were missing. `ALL_FAULTY.tsv` is the full list now: 4,573 tables compared, 2,409 without a fault, 1,228 where every object that holds the table is wrong (class A), 936 where another object is right (class B); 2,944 rows. The compiler marks class tables pick-any, so the linker may keep a short copy although a right one exists.

| File | What |
|---|---|
| `ALL_FAULTY.tsv` | one line a table with a wrong slot, a wrong length or both; the rows that are right and those that are wrong. Start here |
| `LENGTH.tsv` | tables that are shorter or longer than in Fable.exe. The table in Fable.exe ends before the next word that is no address in .text, the next known table and the next address that an instruction stores as a class table. Every length agrees with the slot count of rtti-vtables-full.tsv (second version, 20:35 UTC: the first one took any four bytes that look like an address for a reference and cut 188 tables short) |
| `TABLES.tsv` | tables with a slot that leads to another function than in Fable.exe. Class A (209): every object that holds the table is wrong. Class B (338): another object has a copy without this error, but the linker may pick the wrong one |
| `SLOTS.tsv` | the wrong slots of those tables: slot, function in Fable.exe, its landed name, the name in our object, rows |
| `SHARED_NAMES.tsv` | 10 made-up class names whose table name stands for several different tables of Fable.exe |
| `NAMES.tsv` | slots whose name belongs to no landed row (4,133 pairs; 3,973 of the functions are landed under another name): a link error, not a wrong call. SAMECODE: our name belongs to another function with the same code |
| `NO_ADDRESS.tsv` | table names without a line in reloc_bindings.tsv, mostly abstract bases and local stand-ins |
| `ADDED_BASES.tsv` | 36 of them whose address the class records of Fable.exe give, compared later (185 row and table pairs, 121 right): 14 tables with a fault, almost all abstract bases that are too short |

Kinds in `SLOTS.tsv`: OTHER = another landed function; PURE = our slot is __purecall, Fable.exe has a function; STUB = our slot has a function, Fable.exe has __purecall (mostly abstract bases; least urgent).
A deleting destructor counts as right under the ??_G or the ??_E name. Limits: thin rows are not compiled apart (their object is that of the row they include), 4 files gave no result (0x00C28DC0, 0x00C28E50, 0x00C298D0 not compiled; 0x0076A990 read separately, right), and a row whose symbol cache was missing is not in the sweep.
`tabsweep.py` compiles and compares, `tabfinal.py`, `tablen.py` and `taball.py` write these files; they need the retail exe.
