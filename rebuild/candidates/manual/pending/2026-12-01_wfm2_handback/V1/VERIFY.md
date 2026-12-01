# wfm2 pool 1: adversarial verification (V1, 2026-12-01)

Result: 5 confirmed ready (0x009F3DA0, 0x0096A3C0, 0x00A1B5A0, 0x00A4CEC0, 0x00A4D330), 2 blocked (0x00881C90, 0x0097A1B0).
Both held rows spot-checked (0x00700AE0, 0x0076CCE0): the stated blockers are real.

## How it was run
- Own tools in `V1/work/tools/` (mk.py, run.sh, definer.py, landed.sh, body.py); own payloads, oracles and LANDVERIFY_WORK under
  `V1/work/`. Nothing written in P1 or the repo. No git. One compile job at a time, every grade under `timeout`.
  `$S/LANDING_IN_PROGRESS` did not exist before or after any grade.
- Oracle: none of the seven is in `auto-re-candidates.tsv`, so the oracle is read from the retail image. Length derived here, not taken
  from the finisher: UNMATCHED_ROWS length_estimate minus trailing CC. For all seven the remainder up to the next 16-byte boundary is
  CC only and the last instruction is a return. My lengths equal the finisher's (582, 874, 872, 1143, 1136, 1128, 1083).
- Rows and tests graded are P1's `rows/` and `tests/`. `cmp` against the inventory: only 0x009F3DA0 differs (row and test), as stated.
  Row sha1 prefixes equal the finisher's GRADES_LOG.
- Grades: stock `vland.py`, no `--land`, non-strict then strict (HEADERS / LEAF / RELOCS). All seven: RELOCATION_MATCH PASS in both.
- pk_all on my strict object, first without `--addrs`, then with an `--addrs` file I derived from my own definer scan
  (symbol the object defines -> the landed row whose `// Leaf:` / self_symbols line is that symbol).
- Definer: `llvm-readobj` selection of every external my object defines, against self_symbols.tsv and landed `// Leaf:` lines.
  Reverse direction: 90 landed rows compiled from HEAD here (`--recheck-landed`, all MATCH / RELOCATION_MATCH PASS), bodies compared
  as reloc-masked bytes plus relocation symbol names.
- name_gate run without the finisher's DESCRIPTIVE.tsv (S pointed into `V1/work/ngS`), with `--test`.
- Static: `// Leaf:` of all ten rows is in Ego_r and FableWin (exact string, 1 hit each). No `__asm` / `naked` / `_emit` / `volatile`
  in any ready row or test. No `#pragma` in any ready row. No class / struct body in any ready row. name_gate reports no
  SHARED_HEADER_AVAILABLE / LOCAL_CLASS / NOT_GENUINE / BAKED_* on any ready row or its test.
- Hand-back scan (P1 minus `work/`): no hex runs, no byte arrays, no oracle file, no binary file.
- None of the seven is landed (no `*_<addr>.cpp` under rebuild/src/compiled).

## Per row

### 0x009F3DA0 CSurface::CopyToMemoryB8G8R8A8: CONFIRMED
- Grades reproduce. name_gate PASS. Definer: the leaf is the only non-pick-any external; 0 strong duplicates (the draft's strong
  CSurface::Lock is gone: Lock is pick-any, 141 bytes, EQ at 0x009F33E0, identical to landed 0x009F3B00's HEAD copy).
- Test: the grader's test object has the leaf undefined, so the row object is what runs. Engine headers; one local struct (a fake
  IDirect3DSurface9). Negative control run here (expected channel order flipped in a V1 payload copy): RELOCATION_MATCH FAIL.
- Owners: GetDimensions 0x009F2F90 and GetPixelFormat 0x009F2F60 are NoDuplicates in their HEAD objects; landed 0x009F3B00 already
  emits both pick-any copies, identical: not new. Uninitialise, Unlock and Lock owners are pick-any.
- pk: 5 EQ, 3 NEQ, 13 NOADDR with the `??_G` address given. Leaf-referenced: Lock only, EQ. The three NEQ are leafref n / reach n.
  - GetWidth / GetHeight (24 v 18 / 19): identical to the copies in landed 0x009F3B00's HEAD object, where pk reads them NEQ and
    leaf-called. Existing debt of that row: the brief's exception applies.
  - `??_GCSurface` 58 v 36 at 0x0041C9C0: R-LINKORDER-1 names this row. Reproduced: (1) compiler-generated; (2) the only relocation to
    Uninitialise in my object is in `.debug$F`; (3) landed 0x004979A0's HEAD object carries the 36-byte copy and pk reads it EQ at
    0x0041C9C0; definer adds 0 duplicates. (4) the probe record exists (codex_pass31 auth30b_archive ESCALATE.md); not re-run.

### 0x0096A3C0 CAIStateGroup_WhisperPotionCombat::GetValidJumpPosition: CONFIRMED
- Grades reproduce (/Gr). STANDIN_LEAF is a WARN from the stale catalog label; strict leaf passes. Self is the Ego_r + FableWin name.
- name_gate FAIL (1): 0x0040F020 split_unknown. The exact (symbol, target) pair is already in reloc_bindings.tsv (witness 0x00635080):
  no new spelling. Self reads OK split_fixable (landed 0x0096AAD0 binds a stand-in here: respell at landing, F-WFM2P1-4).
- pk: 16 EQ, 70 NOADDR; six leaf-referenced copies all EQ; one ADDR_CONFLICT(EQ) table alias. Definer: 0 strong duplicates.
  GFRandom and fabs beside their owners are already emitted, identical, by HEAD objects (0x0097A630; 0x0096BA30 and others): not new.
- Every other copy with a landed owner (five std algorithm instances, two IS_THING_ALIVE, bitset::test): the owner's HEAD object
  defines it pick-any. No new pair.
- Test: own copy of the body, text-identical to the row, same FABLE_RETAIL define set, 11 engine headers, 2 local fixture structs.

### 0x00A1B5A0 CNavigatorAStar::GetRandomNavigablePos: CONFIRMED
- Grades reproduce. Definer: 0 strong duplicates.
- The finisher's "NEW duplicate pair" (C3DVector::Initialise beside strong owner 0x0043CE90) is NOT new: ten landed rows compiled from
  HEAD here emit the identical pick-any copy (0x0049ED80, 0x00642AA0, 0x006AB820, 0x00715A70, 0x00880EC0, 0x00A19430, 0x00A1E5C0,
  0x00A364E0, 0x00B0CAD0, 0x00B16410). Existing debt; the DEBT line can drop "NEW".
- name_gate FAIL (1): the per-TU hash of the anonymous-namespace datum at 0x013D27D0. Landed 0x00A1AD40 and 0x00A1E110 carry the same
  declaration line; EXTRA_RULES 2026-11-20 counts the hashes as one spelling.
- pk: 1 EQ, 24 NOADDR, nothing leaf-referenced, no reach y.
- Test: own copy of the body (text-identical, same define set), 9 engine headers, 3 local fixture types. FABLE_NAV_LINK_PRODUCTION exists but is not defined
  by the grader, so the test's own copy runs.

### 0x00A4CEC0 / 0x00A4D330 C3DAnimation2::CalcLocalTransformations / CalcLocalBoneTransformation: CONFIRMED
- Grades reproduce. name_gate PASS, both. Definer: 0 strong duplicates.
- pk: 7 EQ, 11 NOADDR each; leaf-referenced ConvertTimeToFrames EQ at 0x00A52650.
- All seven pick-any copies beside landed owners are identical to the copies landed 0x00A4D770 and 0x00A4D920 emit at HEAD
  (compiled here): no new pair.
- Tests: own copy of the body (text-identical, same define set), engine headers only, no local class, table-driven cases with a case-count check.

### 0x00881C90 NScreenEffect::CScreenEffectPriorityStack::InsertScreenFilterEntry: BLOCKED
- Everything else reproduces: grades (/Gr), pk 17 EQ / 4 EQ_AMBIG / 94 NOADDR with three leaf-referenced copies EQ, 0 strong duplicates
  in the row object, name_gate FAIL (1) with no new spelling (0x00883FD0: the exact pair is bound by landed 0x00881690 and is the
  landed self there), test on engine headers with 288 cases (body text-identical; the test defines
  eleven more STL opt-ins than the row). The other eleven copies with a landed owner have pick-any owners.
- Blocker: the object emits pick-any `~CScreenFilterEntry` (83 bytes, identical to the owner body) and landed owner 0x00884B60 defines
  it as a NoDuplicates COMDAT (read from its HEAD object). None of the 40 other landed rows that name CScreenFilterEntry or include its header emits that
  pick-any at HEAD (all compiled here). So landing this row adds one duplicate that HEAD does not have. RULES_DIGEST gate:
  "Definer link: 0 new duplicates". The finisher books it as debt on the brief's gate 7 wording; no ruling was asked for it.
- This is a ruling-needed block, not a defect in the row. Two texts disagree: EXTRA_RULES (2026-11-20, nf184) accepts one
  identical-bytes LNK2005 with the owner port queued, for the size-body opt-in case; RULES_DIGEST (2026-11-30) says 0 new duplicates.
- Route: port owner 0x00884B60 onto the header's inline body (nf88 form) in the same unit, or a coordinator ruling that an
  identical-bytes pair beside a strong owner is debt for a new row. If ruled debt, this row is ready unchanged.

### 0x0097A1B0 CAIStateGroup_CreatureTakeCover::MoveFromCoverToFiringPosition: BLOCKED
- Grades, pk (5 EQ, 36 NOADDR, leaf-called ctor EQ at 0x0097B3F0) and the 0 strong duplicates reproduce.
- Blocker 1, new duplicate: the leaf-called JumpOutFromCover constructor is emitted pick-any; landed owner 0x0097B3F0 defines it as a
  NoDuplicates COMDAT; none of the four other landed rows that name the class or include its header emits it at HEAD. Same gate and same ruling as 0x00881C90. GATES.md cites
  "R-WFM2P1-1" for this, and RULINGS_NEEDED.tsv has no such line. The other four copies have pick-any owners.
- Blocker 2, data order (new finding): the row declares MIN_JUMP_OUT_DISTANCE then MAX_JUMP_OUT_DISTANCE, and my object lays them out
  MIN at offset 0, MAX at offset 4 of one `.rdata` section. Retail has MAX at 0x01298860 and MIN at 0x01298864 (values 1.2 and 0.8
  read here). GATES.md says the order matches; it does not. Probe in `V1/work/probe/0097a1b0`: with the two lines swapped the row
  still grades strict RELOCATION_MATCH PASS and the object reads MAX at 0, MIN at 4. A two-line fix (row and test), then regrade.
  This finding stands whatever the ruling on blocker 1. If blocker 1 is ruled debt, the row is ready after the swap and a regrade.
- Note: DESCRIPTIVE.tsv's basis is a Codex pass 30 record that claims a PDB local-data symbol; the three name sets on the lane have no
  hit, so it is a one-source best guess. Without the file name_gate is FAIL (2) on exactly these two names (plus DEBT TWO_PI).

## Held rows spot-checked
- 0x00700AE0: the row wraps `#include "engine/CTCCreatureOpinionOfHero.h"` in `#pragma optimize("s",on)` / `("y",off)` ...
  `("",on)` (lines 35-42). F519-3 puts size pragmas after the includes. Blocker real. (No-pragma probe not re-run.)
- 0x0076CCE0: the test defines `EnemyDecision<CDefPointer>::IsEnemyOf` over about 14 Test* collaborator classes mapped in by typedefs and
  includes 3 engine headers; it never compiles against the real CTCEnemy / CThing. Blocker real under brief item 5.

## Notes for the lander
- Six of the seven tests compile their own copy of the row body (identical text) and do not link the row object; only 0x009F3DA0 does.
  That is the question in R-WFM2P1-3; I did not treat it as a block because the bodies are text-identical, the classes come from the engine
  headers and the checks can fail.
- Three of the finisher's ready rows have a stale catalog label and need CATALOG.tsv applied (0x00881C90, 0x0096A3C0, 0x00A1B5A0).
- Finisher claims reproduced exactly: lengths, grades, pk counts, body identity with owners, owner selections.
