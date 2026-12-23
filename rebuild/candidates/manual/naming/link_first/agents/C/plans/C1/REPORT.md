# C1: differing copies in 0x00CD0000-0x00F3FFFF (4,322 entries)
Base 4ff669056a. Main tree b877589187 compared at the end: none of my rows or homes changed, and no header. All patches pass `git apply --check` there.

| class | entries |
|---|---|
| closed by A (`engine/CSpawnedFuncBase.h`) | 519 |
| no edit (RS4: behaviour same as retail) | 2,530 |
| edit by script (`auto_*`) | 1,194 |
| edit by hand (row-specific text, finished) | 35 |
| open | 38 |
| for others (rows B holds) | 6 |

**Proven by compile:** the 1,229 edits (1,213 rows, 3 add-only header blocks). The own function keeps retail's bytes; the copy equals its home, or the row no longer emits it.
Four rows and two homes keep their bytes and change only a wrong callee or global name. SCRIPTDTOR: no other function in any of the 1,073 objects changed.
Other groups bring new library copies: every one with a landed row equals it; 117 names have no landed row and were not compared.
Second check, the edited copies of the rows against Fable.exe (bytes and call targets): 1,147 of 1,147 equal, 84 no longer emitted. 20 random ones read by eye: 20 held, 19 of them `??_G`.

**Curve** (of the 1,273 that need something): group 1 = 84.3 %, first 3 = 90.1 %, first 5 = 92.3 %, all 30 = 96.5 %. Nearly every row closes one copy, so inside a group it is a straight line.

**Files:** finished texts `proven/<row>.cpp`; patches `patches/<group>.patch`, row to patch in `patches/INDEX.tsv` (a row with several causes sits in one patch). In `EDITS.tsv`,
`auto_nodtor` is RS4's name for the deleted destructor line and `auto_script` stands for the other rule-made edits; the patches do both. Do not land `patches/undecided/` before question 1 is answered.

**Differences from RS4, both measured**
- `auto_nodtor`, 1,108 candidates: 1,070 pass alone; 36 also need `FABLE_RETAIL_CLEVELSCRIPTBASE`; 2 need more (00E0AF60, 00E299F0). Three passing copies are missing in RS4's list.
- `FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE` on 00F2D6E0: RS4 candidate; compiled, no effect on the three `erase` copies.
- `auto_declare` for the CLevelScriptBase constructor and CBasicString `==` changes the row's own function; SCAFCTOR and STREQ_MOVE do not.
- 00E54D10 and 00CD5170 (`push_back`): the copy is right, the landed home names its callee wrongly.

**Pitfalls**
- RS1: a script class moved to a shared header must not declare the destructor where the landed class has none, or these copies return.
- Many `??_G` functions are twins (same bytes, same calls). Bytes cannot show which address belongs to which class; that rests on the landed row's name. In the mistake test all 15 swaps between twins went unseen; the other 45 mistakes were found.
- C2 must settle `_M_insert_overflow` at 0x00CDBDC0 (public or protected spelling) before the HOME_NAME edit of 0x00CDBF10.

**Not done:** gate, row tests, link; RS4's 164 `auto_home` lines (not in my input); its `define:` candidates for copies with the same behaviour. "No edit" is RS4's verdict; I did not re-check it. For 27 of the 38 open copies I tried no edit.
Script tests: `tools/mistakes.py`, `tools/exe.py mistakes`.
