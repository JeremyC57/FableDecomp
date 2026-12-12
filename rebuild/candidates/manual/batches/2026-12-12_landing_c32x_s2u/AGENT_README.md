# C32X run s2u (new row): 0x012152D0, the unwind funclet of DecodeXboxAdpcm 0x00C425E0 (Codex pass 32)

| Row | Self (SELF_SYMBOLS) | Test |
|---|---|---|
| 0x012152D0 `Unwind@012152d0` | `?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z` (the parent's; leaf_given `Unwind@012152d0`) | the parent's landed link test, PASS |

- **Source.** The landed Unwind-row form (as 0x01214534 etc.): `// Flags: /EHsc`, a comment, and `#include` of the landed parent source `../src/compiled/00/c4/global_HeroProcessExperienceBlockParry_00c425e0.cpp`. It has no code of its own and no `// Leaf:` line.
  - Codex's source includes `../00c425e0/00c425e0.cpp` from its own return tree, so I respelt it to the landed path.
  - The comment's `funclet block offset 0x0` is what recheck.py (and now tools/gen_payload.py) read into the payload's `funclet_offset`. That makes the grader compare the parent's `.text$x` block, not the whole parent, against the 8-byte oracle.
- **Retail evidence (Fable.exe).** The funclet is 8 bytes at 0x012152D0: `lea ecx,[ebp-30h]; jmp 0x00C5EFB0` (~CImaAdpcmCodec, the stack codec).
  - FuncInfo 0x0136F4FC (magic 19930520, max state 1) has unwind map 0x0136F4F4: to-state -1, action 0x012152D0.
  - The __ehhandler thunk 0x012152D8 is pushed by the parent's prologue at 0x00C425E0.
- **Grades.** Strict RELOCATION_MATCH PASS and plain RELOCATION_MATCH PASS. Purity genuine/genuine, no banned text, pk 2 NOADDR plus the leaf (evidence/GATES.txt, GRADE_*).
- **Test.** Codex's test as given includes its own-tree parent path. The run's test is the parent's landed link test (my s2b port, `FABLE_TEST_LINK_SUBJECT`), with `012152d0_TEST PASS`.
  - The row object is the parent's TU, so the test links DecodeXboxAdpcm from it.
  - Its throwing cases (stages 3-5) leave through this funclet, which must destroy the stack codec exactly once.
- **Name.** The row owns no name. Its self is the parent's descriptive `DecodeXboxAdpcm` (S2B, already in descriptive_names), as for every landed Unwind row. No DESCRIPTIVE line, no catalog rename.

## Gained / postpk: one R-EHSTATIC DEBT line
- postpk (evidence/POSTPK_S2U.txt, leaf from SELF_SYMBOLS) fails on one line: `__ehhandler$?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z`, R524-1 NOADDR. It is the same static as landed 0x00C425E0's, which landed with the coordinator's R-EHSTATIC line.
- DEBT.tsv has the R-EHSTATIC line: the retail operand (`6a ff 68 d8 52 21 01`), and pk_all `--addrs` on this row's object (evidence/PK_012152d0_ehaddrs.tsv / _ehcheck.tsv). The handler reads EQ at 0x012152D8, and `$L471` reads SELF (it is the row).
- evidence/GAINED.txt: that handler is the only hold.
- Link: `?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z` is defined in this object and in 0x00C425E0's. That is the included-TU pattern of every landed Unwind row (evidence/LINK_012152d0.txt).

## Table: no line. A tool bug to watch at landing
- gates' relocation pair for the funclet's `jmp` reads `??1CImaAdpcmCodec@@QAE@XZ -> 9cc5efb0` (evidence/PAIRS_012152d0.tsv). That is 0x9C000000 past the real target 0x00C5EFB0, which reloc_bindings already binds (witness 00c425e0). work/tabdiff.py showed the same bogus `9cc...` reads on s4ai's Unwind rows.
- mkfiles' `add` line for that pair is dropped, so TABLE_CHANGES is empty.
- HEAD already holds one such line: `??1CVtable_012b9584@@UAE@XZ  9cc69870  012165b8` (witness = an Unwind row).
- If the land step derives this row's pairs itself, check that it does not write `9cc5efb0` (witness 012152d0). The fix is to drop that line; the correct pair already exists.

## Files
- RESULTS: strict and plain RELOCATION_MATCH PASS.
- SELF_SYMBOLS: one line, the parent symbol with leaf_given `Unwind@012152d0` (the landed Unwind-row form; mkfiles wrote `Unwind@012152d0`, which I corrected).
- CATALOG_FLAGS.tsv: 012152d0 `/O2 /Oy /W3 /EHsc`. The catalog entry the land step creates needs /EHsc, as landed 0x00C425E0 and its sibling funclets have. No CATALOG_CHANGES.
- Tracker (fx/groupsim.sh, which now takes a new row's self from its SELF_SYMBOLS): one move, 012152d0 `- -> agree_unverified`, 0 new splits (evidence/TRACKER_SIM.tsv = TRACKER_SIM_GROUP.tsv; EXPECTED_MOVES).
  - Landed Unwind rows of descriptive parents read the same; 0x012165B8 is one.
  - mkrun's first sim (evidence/TRACKER_SIM_mkrun_payloadleaf.tsv, and the `tracker: 2 moves` in GATES.txt) used the payload leaf `Unwind@` and the bogus pair; it is superseded.
- evidence/OBJCHECK9.txt reads `objcheck bad 1 of 1` (`leaf:Unwind@012152d0`). The objcheck takes the payload leaf, and `Unwind@012152d0` is not a symbol in a funclet object. The self is the parent's `?DecodeXboxAdpcm@@YIJPBXKKPAXK@Z` (SELF_SYMBOLS), and pk_all and postpk with that leaf find it (`# leaf` line in evidence/PK_012152d0_ehcheck.tsv and evidence/POSTPK_S2U.txt). Not a defect.
- DEBT: 1 R-EHSTATIC. NAME_FIXES, BOUNDS, T3_PULL, HAND_TABLE_CHANGES: none.

## Landing order
s2u alone (its parent 0x00C425E0 landed in 5a0e670552). It is independent of S2C-4.
