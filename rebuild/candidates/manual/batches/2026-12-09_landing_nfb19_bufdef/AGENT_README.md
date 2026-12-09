# run bufdef (agent NFB19, 2026-12-09): the four CSalSwBuffer definers take their GameCODA SDK selves, with their 8 binder ports (PRIORITY nfb6)

12 rows, all ACCEPT, MATCH / RELOCATION_MATCH + test PASS, strict headers + strict leaf and non-strict. FABLE_ROOT wt_BEH69 at cbf7f3fdea.
This is the buffer half of NFB18's "bufdef+queue" group. The group splits into three disjoint cuts, each closed under one name, with no shared
binder, so no binder is ported twice: bufdef (this run), queue (Q) and setplay (S). See the stage README.

## Self respells (4 definers; NFB2 / NFB4 staged sources, regraded at cbf7f3fdea)
| address | was (style) | now (one-source:gamecoda-sdk) | SDK v retail |
|---|---|---|---|
| 00c5cf00 | ?CommitWrite@CAudioRingBuffer@@QAEXK@Z | ?Add@CSalSwBuffer@@QAEXI@Z | 32 bytes identical |
| 00c5cf20 | ?CommitRead@CAudioRingBuffer@@QAEXK@Z | ?Remove@CSalSwBuffer@@QAEXI@Z | 52 identical |
| 00c5cfd0 | ?ClearChannel@CAudioRingBuffer@@QAEXKK@Z | ?ZeroChannel@CSalSwBuffer@@QAEXII@Z | 58 identical |
| 00c5cea0 | ?Flush@CAudioRingBuffer@@QAEXXZ | ?Invalidate@CSalSwBuffer@@QAEXXZ | 12 identical |
- The sources are on engine/CSalSwBuffer.h, existing opt-ins only (PASS22 / ISEMPTY / UPDATE_PASS30). There is no header change.
- DESCRIPTIVE_NAMES.tsv has 4 lines. They REPLACE the 4 style lines by address.
- SELF_SYMBOLS.tsv has 4 lines. 0x00C5CEA0 has no self_symbols line at HEAD, so one is inserted.

## Binder ports (8 rows; each self unchanged, RESULTS col 3 == col 4 = the full self)
0x00C54F30, 0x00C5A250, 0x00C5A2A0, 0x00C5A5B0, 0x00C5AF50, 0x00C5B030, 0x00C5B0F0, 0x00C5B480.
- Each is orig/ (HEAD) with only the definer calls changed: `reinterpret_cast<CSalSwBuffer&|*>(<stand-in ring>).Add / Remove / ZeroChannel /
  Invalidate(...)` on engine/CSalSwBuffer.h, plus a 4-line comment. Rows that did not include it add the three opt-in macros and the include.
- The stand-in `CAudioRingBuffer` loses its now-unused CommitWrite / CommitRead / ClearChannel / Flush declarations.
- Nothing else changes: the self, the other callees, the statics g_monoRing / g_mixRing (0x0143BF88 / 0x0143BF68, step 03's respell) and the
  stand-in classes all stay. These are the transitional views RN4-0 booked as debt.
- 0x00C5B030 also gets its `// Leaf:` line completed. It read `?Resample@CSoftwareVoice@@` (a prefix) and now reads the full self
  `?Resample@CSoftwareVoice@@QAEXPAVCAudioRingBuffer@@0KK@Z`, which clears its strict LEAF_MISMATCH (HEAD st has it).
- evidence/BINDIFF.txt, new v HEAD object per row: identical .text bytes (instructions + relocation kinds), and the symbol sets differ only by
  old -> new definer spelling.
- The binder tests are HEAD's, unchanged. They are self-contained mirrors and link no definer.

## The cut and its closing proof: evidence/CUTS.tsv
- **Code references:** every retail code reference to the 4 definers is inside a run row.
- **Bindings:** every reloc_bindings line on them is respelt in the run.
- **Old spellings:** no object of the after state emits an old spelling (re-witness: 0 missing).
- **B rows:** none references a definer. B's 0x00C5B7C0 calls 0x00C5AF50 / 0x00C5B480, whose selves are unchanged.

## reloc_bindings lines (TABLE_CHANGES.tsv; every witness is a row of this run)
| action | symbol | target | witness |
|---|---|---|---|
| delete | ?CommitWrite@CAudioRingBuffer@@QAEXK@Z | 00c5cf00 | 00c5a5b0 |
| delete | ?CommitRead@CAudioRingBuffer@@QAEXK@Z | 00c5cf20 | 00c5b030 |
| delete | ?ClearChannel@CAudioRingBuffer@@QAEXKK@Z | 00c5cfd0 | 00c5b480 |
| delete | ?Flush@CAudioRingBuffer@@QAEXXZ | 00c5cea0 | 00c5a2a0 |
| add | ?Invalidate@CSalSwBuffer@@QAEXXZ | 00c5cea0 | 00c5a2a0 |
| add | ?Add@CSalSwBuffer@@QAEXI@Z | 00c5cf00 | 00c5a5b0 |
| add | ?Remove@CSalSwBuffer@@QAEXI@Z | 00c5cf20 | 00c54f30 |
| add | ?ZeroChannel@CSalSwBuffer@@QAEXII@Z | 00c5cfd0 | 00c5b480 |

The add lines are the ones land_check's witness derive asks for (NF501: leaf relocation of a landed row). With them, the re-witness has 0 missing.

## Gates
- **Grades** (evidence/GRADE_*): new ns / st are MATCH x4 and RELOCATION_MATCH x8, all PASS.
  - RELOC_NAME warnings on the new spellings come from HEAD's self table and disappear in the after-state grade
    (evidence/GRADE_after_*: after2.sh, with the run's tables and rows applied).
  - What remains in the after state is HEAD's own GetDesc alias warning on 0x00C5A5B0 (0x00C3C4A0, accepted earlier).
  - STANDIN_LEAF on the 4 definers (catalog CAudioRingBuffer::*) is cleared by relabel.tsv.
- **Objects:** relsym 12 objects, 0 problems. pk_all finds no NEQ and nothing gained (0x00C5B480: 5 NOADDR, the same as HEAD). symeq: no
  ??_G / ??_E / ??1 in any object. purity: genuine/genuine x12.
- **Tracker** (evidence/TRACKER_MOVES.txt): 0 status moves, so EXPECTED_MOVES.tsv is header only.
  - The 4 definers stay agree_descriptive. Their spellings go from "old (witness, self)" to "new (self)", so each has one name.
- **land_check:** pre stops at the claim stage (the coordinator's). lcrest PASS (holds, results, stale: orig/ equals HEAD, 24 files, and the
  main checkout).
- **Tests:** evidence/PASSCHK.txt. The 4 definer tests are production-linked and print the catalog PassPattern. 0x00C5CEA0's test is changed
  from NFB4's `00c5cea0_TEST PASS` to the catalog `INIT_B_OK` (with `// Pass: INIT_B_OK`). The 8 binder tests are unchanged.
- **Other tables:** HAND_TABLE_CHANGES / T3_PULL / CATALOG_CHANGES are header only. No HEADERS/.
