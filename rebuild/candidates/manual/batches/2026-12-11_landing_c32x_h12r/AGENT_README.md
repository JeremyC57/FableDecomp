# C32X in-place unit H12R: the h12 caller respell (CInitBaseClass destructor callers and the init counter)

Source: C32W NAME_FIXES (h12_cbaseclass). Form: BRIEF_FIX1 in-place unit.
- `orig/` holds HEAD 3c1bb11b98's sources and tests. Base check: the worktree is still 3c1bb11b98. The landed runs r1 / a868 / a868c0 touch none
  of these files.
- `head/` holds the HEAD payload and `paths.tsv`.
- `rows/<addr>.cpp` is the new source for each repo path in `head/paths.tsv`.
- `tests/<addr>_test.cpp` is the new test for each repo test path (two of them).
- No header change. Diffs: evidence/RESPELL_<addr>.diff and evidence/TEST_<addr>.diff.

## What changes (spelling only; bytes unchanged)
| Row | Change |
|---|---|
| 0x0099A490 (`??_GCInitBaseClass`) | The counter at 0x013BCA14: `extern long g_initialisedCount_013bca14` becomes `extern unsigned long GNoInitClassesInitialised`. That is the Ego_d.pdb public `?GNoInitClassesInitialised@@3KA` (one PDB set: proven, noted). Landed 0x0099A360 already uses it. |
| 0x004E59E1 (`CPersistContext::Transfer<CFireEffectCreationSet>`) | The local non-virtual `class CInitBaseClass { unsigned char _body[8]; ~CInitBaseClass(); }` becomes `#include "engine/CInitBaseClass.h"`. The destructor 0x0099A410 is now the virtual `??1CInitBaseClass@@UAE@XZ` (Ego_r.pdb + FableWin.pdb). |
| 0x00419352 (`?Destroy@Pair@@QAEXXZ`) | The stand-in `struct Part { void Release_0099a410(); }` plus pad becomes two `CInitBaseClass` members from the shared header, at +0 and +8 as before. The calls become qualified `~CInitBaseClass` calls. |
| 0x004E0A1F (`@FableDestVal_004e0a1f@4`) | The stand-in `outer` tail call becomes a qualified `CInitBaseClass::~CInitBaseClass()` call. The struct derives from the header class, and its 8-byte pad goes. |

Side effect in 0x004E59E1: its implicit pick-any copy of `~CFireEffectCreationSet` used to be spelled `??1CFireEffectCreationSet@@QAE@XZ` (NOADDR).
It is now the PDB virtual spelling `??1CFireEffectCreationSet@@UAE@XZ`, and pk_all finds it EQ at 0x004E0A1F. No landed source defines it
strongly. The new objects emit no new `??_7` or `??_G`.

## Tests
- 0x004E59E1 and 0x004E0A1F: the tests' local `CInitBaseClass` stand-ins take the virtual destructor and the header's 8 bytes
  (vfptr + `bool Valid`), so they define `??1CInitBaseClass@@UAE@XZ`, which the rows now call.
- 0x004E0A1F's test counts that call in place of the removed `outer`, and still prints `DESTVAL_004e0a1f_OK`.
- Pass patterns are unchanged.
- 0x0099A490 (model test) and 0x00419352 (print-only): unchanged.

## Grades (vland --recheck-landed; ns = plain, st = LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1)
```
address   head_ns           head_st           new_ns            new_st            test
0099a490  RELOCATION_MATCH  HEADER_POLICY     RELOCATION_MATCH  HEADER_POLICY     PASS
004e59e1  RELOCATION_MATCH  HEADER_POLICY     RELOCATION_MATCH  HEADER_POLICY     PASS
00419352  RELOCATION_MATCH  RELOCATION_MATCH  RELOCATION_MATCH  RELOCATION_MATCH  PASS
004e0a1f  RELOCATION_MATCH  RELOCATION_MATCH  RELOCATION_MATCH  RELOCATION_MATCH  PASS
```
Strict HEADER_POLICY on 0x0099A490 / 0x004E59E1 is pre-existing (local CBaseClass / CFireEffectCreationSet / CPersistContext models). This unit
removes 0x004E59E1's local CInitBaseClass model, one of those causes. RESULTS.tsv reads CHECK for those two only because strict is not a match.

## Other gates
- pk_all, new against HEAD:
  - 0x0099A490: identical (2 EQ, 2 EQ_AMBIG, 1 NEQ, 1 NOADDR; all pre-existing).
  - 0x004E59E1: one NOADDR becomes EQ (above).
  - 0x00419352 / 0x004E0A1F: no pick-any copies.
- gates.py: purity genuine (sources and tests), no banned text, no new table pairs. Selves unchanged; no relabel; no catalog change.
- TABLE_CHANGES.tsv: four `delete` lines, the stand-ins each witnessed only by its row:
  - `?Release_0099a410@Part@@QAEXXZ`, `?outer@FableDestVal_004e0a1f_t@@QAIXXZ` and `??1CInitBaseClass@@QAE@XZ` -> 0099a410;
  - `?g_initialisedCount_013bca14@@3JA` -> 013bca14.
  The PDB spellings are already bound: `??1CInitBaseClass@@UAE@XZ` (witness 009a5800) and `?GNoInitClassesInitialised@@3KA` (witness 0099a360).
  So the change is deletes only, no add and no replace.
- Tracker sim, with the run's deletes applied (evidence/TRACKER_SIM.tsv): 2 moves, 0 new splits.
  - 0099a410 split_fixable -> agree_pdb (`??1CInitBaseClass@@UAE@XZ`)
  - 013bca14 split_fixable -> agree_pdb (`?GNoInitClassesInitialised@@3KA`)

## T3_PORT_QUEUE lines settled
None. The only queue line on these addresses is nf303 for 0x004E0A1F, about its own self and the `?CFireEffectCreationSet_Destruct@@YIXPAX@Z`
binding (witness 0x004E0A32). This unit leaves both alone.

## Landing order
Independent. It clears no matrix row; it is name hygiene for 0x0099A410 / 0x013BCA14.
