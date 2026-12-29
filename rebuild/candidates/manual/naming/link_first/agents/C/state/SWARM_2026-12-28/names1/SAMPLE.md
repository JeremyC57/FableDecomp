# Measured sample, 29 December 2026 (17:30 to 17:55, machine load 12 to 16)

Every text was compiled with `fx/cc.py`, compared with HEAD's object (bytes, relocation places, symbol names) and with Fable.exe (`swarm/tool/exe.py`, `swarm/tool/retail.sh`).
**Grade 1** = the object is HEAD's object byte for byte, only symbol names differ. **Grade 2** = the row's own function equals Fable.exe with the right names, but copies in the object changed.
**Grade 3** = right, but the text needs a NEW local class that has a shared header (the packer refuses it). **0** = not done.

## A. 60 random addresses (sample60.tsv; A 10, B 12, C 4, D 22, E 6, G 6), 98 row places

| kind | addresses | complete by script | row places | grade 1 | grade 2 | still to write |
|---|---|---|---|---|---|---|
| A calls only | 10 | 9 | 14 | 10 | 1 | 3 |
| B home's own name | 12 | 12 | 17 | 16 | 1 | 0 |
| C needs a header | 4 | 0 | 12 | 3 | 0 | 9 |
| D signature or type | 22 | 10 | 29 | 5 | 8 | 16 |
| E data, class table | 6 | 2 | 15 | 3 | 6 | 6 |
| G copies with other bytes | 6 | 4 | 11 | 3 | 6 | 2 |

(6 of the rows were finished by hand after the draw, part C.) The 60 different rows that had a text at the draw, with the official checkers: exe.py 57 equal, 3 "other target"; retail.sh 58 equal, 2 "name unknown"; bytes that differ: **0**.
The three: 0121ac30 only the number of the unnamed namespace; 00709660 and 00c1f380 bring the right name to an address that had ONE (other) name until now. Found that way: 4 such addresses in all prepared texts
(newtwo.py); their other rows are now in ADDR.tsv, so no new pair arises.

## B. All addresses that were mine

| kind | addresses | complete by script | row places | grade 1 | grade 2 | to write |
|---|---|---|---|---|---|---|
| A | 307 | 222 (72 %) | 397 | 262 | 23 | 112 |
| B | 425 | 331 (78 %) | 613 | 462 | 30 | 121 |
| C | 14 | 2 | 38 | 12 | 1 | 25 |
| D | 1,011 | 266 (26 %) | 1,658 | 220 | 421 | 1,017 |
| E | 120 | 44 (37 %) | 276 | 89 | 74 | 113 |
| F | 7 | 1 | 12 | 0 | 0 | 12 |
| G | 75 | 42 (56 %) | 145 | 32 | 59 | 54 |

1,279 different rows have a proven text in `texts/` (868 grade 1, 411 grade 2).

**Correction (18:05).** These tables count every text whose object is right. `grade.py` did not look for the class rule in the older texts: 263 of the 1,279 bring a new local class that has a shared header and count as grade 3
(219 of the grade 1, 44 of the grade 2 texts). Left: 649 grade 1, 367 grade 2; 705 addresses complete. `collect.py` checks it now, the lists in `kits/` and KITS.tsv are corrected.

## C. What does the rest: script or hand?

| trial | rows | right | not |
|---|---|---|---|
| `onename.py` on 100 random open rows | 100 | 21 (20 grade 1, 1 grade 2), 7 to 10 minutes at this load | 3 grade 3, 76 not |
| `onename.py GRADE1=1` on 60 random grade 2 rows, from HEAD's text | 60 | 8 grade 1 | 52 |
| by hand (brief.py, a few replacements, chk.py), random rows the script could not do, or grade 2 rows | 28 | 16 grade 1, 1 grade 2, after one or two rounds | 5 right but stopped by the class rule (4 grade 3; 1 unused copy that stood at HEAD under another name), 6 not tried (constructors through a header, `??_G` thin rows, a name in a wide header) |

The 28 rows took about 4 minutes on the clock with reading and compiling. So hand work beats more script work; the plan counts 30 s per row on average, because the 20 to 25 % hard rows take a minute or more.
The 17 hand-made texts with the official checkers: exe.py 17 of 17 equal, retail.sh 17 of 17 equal (after leaf.py).

What fails in the script: explicit specialization of a std template whose primary is not declared before it (most), nested types of classes that are not declared, constructors and destructors,
`??_G` rows, texts where cl.exe hangs.

## D. Tests (testchk.py = verify_and_land.behaviour_of with the new objects)
77 rows (60 + 17), HEAD's tests unchanged: 75 PASS alone (the test holds its own copy of the function, no name to respell), 2 link the row's object and need the new name (006a8be0, 006b94e0). 60 tests took under 100 s.

## E. Tables
`tables.py` on the 177 rows of C_ONE_01, whole run 40 seconds: ends `TABLES ok`; 271 HAND lines, 254 KIT lines, 217 old table lines, 107 names-only rows, 0 names changed at foreign addresses.
No kit was built or gated with it: the format is that of landed kits, but the first build is its real test. It does not write EXPECTED_ADD or EXPECTED_MOVES.
