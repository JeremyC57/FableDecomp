# RS2: class tables of actions, components, UI, states, spells
**Counts.** Input 4,981 slots + 1,020 tables = 6,001 entries. Auto 4,839 (81 %), by hand 920, account B 35, account C 181, open 26. Sum 6,001.
Every auto edit was compiled with the lane's cl; PROVEN.tsv has a line per row (compiled, own function equal to retail with calls and data by name, tables slot by slot).

| Folder | What |
|---|---|
| `headers/` | 108 shared headers, whole files of commit ef54e71a97; `blocks/` has the class bodies alone |
| `rows/` | 1,321 free row sources, for `apply_rows.py` |
| `rows_claimed/` | 96 proven rows with a live claim (EDITS names it): ask the owner of the claim first |
| `rows_question1/` | 63 proven rows that bring a new class of their own; counted as by hand (87 entries) until question 1 is answered |
| `for_b/`, `for_c/` | 18 and 51 row texts; `for_c/headers` has nine engine headers only C needs |

**Coverage, largest edits first.** 10 edits 32 %, 25: 42 %, 50: 48 %, 100: 53 %, 200: 61 %, 400: 69 %, 800: 79 %, all 1,526: 81 %. An entry counts at the last edit it needs, so H1_HEADERS must go in first and whole.
**Order.** H1_HEADERS, R_*, D_DELETING_DTORS, F_FUNCTIONS, then N_CALLEES and the hand groups.

**Checked.** 3,895 includers of the changed headers without an edit of their own: all compile and keep their function; six of them do not reproduce retail under cl here with old or new headers and count only because both preprocess to the same text. 20 of 20 random slots held against
Fable.exe. 11 of 11 deliberate mistakes found, and one flipped proof moved its ten entries from auto to hand. No name contradicts one that B has settled.

**Not done, not checked**
- Nothing was linked, and no test was compiled. About 1,260 edited rows have tests that declare classes or functions themselves; tests of renamed rows and stubs must follow the new name.
- Callers of the old names in rows I did not edit are not respelled (`respell_batch.py`, old and new in EDITS).
- All proofs had the nine `for_c` headers in place too. `CTCDriverBase.h` (7,010 includers) is opt-in with its old text unchanged; its includers were not compiled.
- Main has moved (compared with 4b46102a5a): row 0047e07f was landed by B and is in FOR_B; includer 00720cb0 changed and was not compiled in its new form.
- Hints of the hand edits are written by script from the compiler message; I did not work through them one by one.
- Row 008b8050, slot 68, has a public name where retail's is protected. It was so before; one line by hand in CCombatActionBase.h.

**Pitfalls**
- Three virtual blocks are switched off by a row's macro (CTCOpinionSource.h, NThingShot_CTCShotDefinitionBase.h, CTCActionUseBase.h): those rows stand on the flattened CTCBase, where virtual functions add a second table pointer.
- Thin rows need their edited home row landed first. Classes in anonymous namespaces (Kraken*, Summoner*) agree except for the `?A0x` hash, which depends on the file path: do not respell those by script.
- Most of the open deleting destructors have one cause: a shared base header declares a destructor out of line that retail inlines, or the reverse.

**Questions for the owner (my proposal)**
1. May a row bring its own leaf class, with retail's virtual list over the shared base, where no complete shared header exists? 52 of the 63 also need a small `Make_<addr>` function so that the compiler writes the table. (Yes, until the header exists.)
2. Anonymous-namespace classes: one source file per retail file, so that the hash agrees? (Yes.)
3. `virtual ~X();` where the PDB says compiler-made but retail calls it out of line? (Yes, with a comment.)
4. Virtual declarations always on in shared headers, opt-in only above some 5,000 includers? (Yes.)
5. `_tail_of_base[n]` in a row where a shared base is shorter than retail (8 rows)? (Only until the base is corrected.)
