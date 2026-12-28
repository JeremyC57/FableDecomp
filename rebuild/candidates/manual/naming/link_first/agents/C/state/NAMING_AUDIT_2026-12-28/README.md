# What is left of the naming work (check of 2026-12-28, tree f93001b71f)

Question of the owner: are the names correct and the same everywhere (function, callers, callees, tables, data)? Read-only check, no source changed.

Method: the stored compile result of each of the 58,978 landed rows holds the name the object defines and every name it uses, with the address in Fable.exe that each use leads to. All names of one address are compared (the hash of an unnamed namespace and ??_E / ??_G are ignored).
Checks of the method: 200 rows compiled again, 200 equal to the stored result; a wrong name put in by hand raises the count, a wrong own name too. The project's tracker (`naming_status.py`) reads the lists instead of the objects and comes to 3,224 addresses with several names; this check finds 3,193.

| | addresses |
|---|---:|
| named in the code | 63,725 |
| one name everywhere, proven (PDB, library, STLport / compiler name) | 49,823 |
| one name everywhere, listed best guess | 5,532 |
| one name everywhere, generated `name_<address>` | 851 |
| one name everywhere, placeholder (address or `Unproven` in the name) | 2,250 |
| one name everywhere, no source noted (without 887 start-up names of the compiler) | 2,076 |
| **several names** | **3,193** |

## Several names (consistency)

| list | what | addresses | rows |
|---|---|---:|---:|
| `1_FIX_USERS.tsv` | the function has its proven name, some users say another | 562 | 817 |
| `2_FIX_HOME.tsv` | a user has the PDB name, the function itself does not | 589 | 2,060 |
| `3_STL_USERS.tsv` | STLport or compiler-made function, users say another name | 756 | 924 |
| `4_FOLLOW_BEST_GUESS.tsv` | the function has a listed best guess, users say another | 107 | 174 |
| `5_DECIDE.tsv` | no proven name on either side | 984 | 1,994 |
| `6_DATA.tsv` | global data with several names (81 with a PDB name in use) | 194 | 436 |
| (A's `NAMES.tsv`) | class table slots: 504 of 554 lines still under another name; 415 functions, none of them in the lists above | 415 | 441 |

Together 5,911 different rows. A row can stand in several lists. The kind of a name in lists 1, 2 and 5 is judged by name only: a PDB name on the wrong body still counts as proven, so each edit needs its proof.

## One name, but not a good one

- `8_PLACEHOLDERS.tsv`: 2,114 functions and 136 data. `9_NO_SOURCE.tsv`: 1,419 functions and 657 data without a noted source; 156 have the class and name of a PDB symbol with other types or const. 851 generated names (basis `generated:link-only`).
- `11_SHARED_NAMES.tsv`: 57 names that several functions define (131 rows; 18 of them PDB names), and 12 used for several addresses. Compiler start-up names and file-private names are normal and left out.

## Names a link does not see

- File names: 8,972 of 54,488 do not contain the function's present name or class (2,468 of them have a PDB name). Cosmetic.
- Comments: 2,994 rows have a cut or old name in the `// Leaf:` line, 2,779 have none. Most of the first are only cut short.
- Own classes: 28,355 of 52,498 rows with code define a class or struct of their own, 20,191 one that has a shared header.
- Members: about 7,289 rows give a member of such a class a name the header does not have (rough: base-class members are counted too).
- Shared engine headers: 18,030 filler arrays in 902 of 3,239 files, 19 unknown members, 23 stand-in classes.

Not measured: parameter and local-variable names, and whether a proven name stands on the right body (the table sweep and the call-target checks do that in part).

Tools in `tools/` (`load.py`, then the others; they need the stored results of the lane).
