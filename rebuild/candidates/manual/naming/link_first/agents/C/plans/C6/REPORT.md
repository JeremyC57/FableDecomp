# C6: differing copies of landed functions, part engine (0x00980000-0x00BFFFFF)
Tree 4ff669056a. Input 1,564 listed copies (706 functions).

| state | copies | behaviour differs / not decided / same (RS4) | where |
|---|---|---|---|
| automatic, compiled | 237 | 78 / 24 / 135 | EDITS.tsv: 224 in 185 row patches diffs/, 13 name edits in diffs_names/ |
| by hand | 149 | 74 / 4 / 71 | EDITS.tsv: 60 in three destructor families, 89 inner names |
| hand, conditional (edit adds a copy without a landed row) | 30 | 7 / 1 / 22 | diffs_cond/, COND.tsv |
| open | 250 | 178 / 72 / 0 | OPEN.tsv |
| account A or B holds the row | 245 | 59 / 21 / 165 | FOR_OTHERS.tsv (243 B, 2 A) |
| no edit: uncured, same behaviour | 349 | 0 / 0 / 349 | NO_EDIT.tsv |
| no edit: flags or pragma only | 301 | | the landed source under the row's settings gives the copy byte for byte; no naming fault |
| already equal | 3 | | |

Coverage (of the 1,260 with a real cause): 1 edit 4 %, 5 edits 11 %, 20 edits 21 %, 50 edits 28 %, all 33 %. Of the 396 `differs` copies all edits close 159 (40 %).

## Findings
- Largest cause of really different behaviour: CCountedPointer::DeleteData on an incomplete class (39 of its 42 copies differ): one existing opt-in line.
- 599 of the 1,015 copies on free rows have no cure; for about 420 of them the reason measured is that the row's own bytes change when the different copy goes: VC7.1 uses what it sees of a body in the same unit. These rows need the landed body in the unit, by hand.
- 16 functions of COPIES.tsv are listed under the wrong landed row (WRONG_HOMES.tsv; no landed home found for ??_GCAInputProcess).
- CONTRADICTIONS.tsv lists every disagreement with RS4: 223 copies that are flags only here but another cause there (byte proof here), 57 the other way round, 179 of its uncompiled candidate edits that fail, 44 `differs` whose code bytes are equal, 3 equal copies, 1 other home.

## Checks
- All 185 patches applied with patch(1), compiled, compared: own function and every other function unchanged, the closed copies equal or gone. Patches of the last 5 were checked separately.
- Deliberate mistakes: byte change, wrong callee, wrong callee name with equal bytes, change in another function: all rejected; 7 of 7 broken patches and 10 of 10 wrong names rejected; 706 of 706 homes flagged with a changed byte; exchanged names flip the side to edit.
- 20 random cases read against Fable.exe: the landed row equals retail and the cause group fits in 20 of 20.

## Pitfalls for editors
- One patch per row. A row that stands in two kits (GROUPS.tsv, must_come_first) needs the second edit remade on top.
- C5 edits some of the same rows (GROUPS.tsv): C5 first. None of its blocks defines the family classes. 25 name edits are also in the EDITS.tsv of C3 (17) or C7 (8) with the same new name, none with another: take them there (marked in `evidence`). 13 patched rows are edited by C3 too. C4 had no EDITS.tsv yet: run tools/overlap.py and tools/assemble.py again before a kit.
- "Gone" copies fall under R4b: clean link and orphan check at the gate were not run here.
- 0x00485400 lies outside C's range: own claim. `patches/` and `tmp/probe/` are left-overs of a first test: ignore.

## Not checked
No link, no gate, no census. Hand edits (names and families) were not compiled. Behaviour comes from RS4 (random runs, no proof). Claims as of origin/FullDecomp without a new fetch. Two edited sources made cl hang: rows 0x00B4CED0 (ended by me after 90 s) and 0x00B3C5D0 (40 s limit).
