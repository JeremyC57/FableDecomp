# wfm4 COVER gates (2026-12-02; no landing marker during any counted grade)

All grades were taken after the wfm4-SFX landing finished (marker gone at 00:40Z). Final staleness check: see the end of this page.

Scope: NEW 0x0097A1B0, plus one run dir `UNITS/COVER` with one unit, `0097b3f0` {0x0097B3F0}. There is no header change.
- Landing order: UNITS/COVER with land_all, then NEW with verify_and_land.
- The new row's object does not depend on the unit (no header or overlay is involved). Where a gate reads more than that object (the
  definer link and the tracker), it was taken with the unit applied.

| gate | NEW 0x0097A1B0 | unit 0x0097B3F0 |
|---|---|---|
| vland non-strict | RELOCATION_MATCH PASS (1143 B) | HEAD RM PASS (HEAD source + HEAD test), new RM PASS |
| vland strict (HEADERS+LEAF+RELOCS) | RELOCATION_MATCH PASS | HEAD RM PASS, new RM PASS |
| test | PASS. Row body verbatim over the engine headers; 3 mutations FAIL | PASS. The new test drives the header's inline body |
| leaf HEAD v new | - | RAW_EQUAL 117 B, 6 relocations; selection NoDuplicates -> Any |
| object HEAD v new | - | every HEAD symbol RAW_EQUAL; gained the helper (45 B) and pick-any `??1CCreatureAction_JumpOutFromCover` (5 B) |
| name_gate | **PASS** with NEW/DESCRIPTIVE.tsv (DEBT TWO_PI, DESC x2). Without it: FAIL (2), exactly the two data names | PASS -> PASS |
| purity (crawl/purity.py) | genuine (row and test) | genuine (row and test, HEAD and new) |
| `.drectve` | - | EQUAL |
| pk_all `--leaf --addrs` | 6 EQ, 35 NOADDR, 0 NEQ | HEAD 1 EQ, 1 NOADDR; new 1 EQ, 3 NOADDR, 0 NEQ |
| laymove | N/A: no modelled layout changes | N/A: same header class, sizeof asserted 0x120 |

## pk_all
- NEW `# leaf` names the self. The leaf-referenced copy `??0CCreatureAction_JumpOutFromCover` is EQ at 0x0097B3F0 (y,y).
- `??_GCCreatureAction_JumpOutFromCover@@UAEPAXI@Z` is EQ at 0x0097B4C0 (given with `--addrs`; n,n).
- `??_G?$CIntelligentPointer@$$CBVCThing@@@@UAEPAXI@Z` is EQ at 0x0048A4F0.
- The IS_THING_ALIVE copies and the converting CIntelligentPointer ctor are EQ at 0x006961F0, 0x0069CE20 and 0x0091F990.
- No reach-y copy is gained except the leaf-referenced ctor, which reads EQ.
- Owner: the only gained copies are `??1CCreatureAction_JumpOutFromCover` (NOADDR, n,n; R524-1) and the per-TU helper. `??_G` stays EQ at
  0x0097B4C0.

## Definer link (evidence/link, expectations written first in EXPECT.txt)
- ext = 75 HEAD objects:
  - every landed row naming CCreatureAction_JumpOutFromCover, CAIStateGroup_CreatureTakeCover or CAIStateGroup_CreatureUseCoverBase,
    without the owner. That includes the four siblings 0x0097B4C0, 0x0097B620, 0x0097B5F0 and 0x008B7040;
  - plus 0x0069CE20, 0x0091F990 and 0x0048A4F0, the landed definers of the new objects' symbols (definers.py).
- Results:
  - A (HEAD owner + NEW): added 1, `??0CCreatureAction_JumpOutFromCover` 0097a1b0.obj v 0097b3f0.obj. This is the V1 blocker, reproduced.
  - B (new owner + NEW): **added 0**.
  - Control C (B + HEAD owner object): added 1 (the same symbol), as expected.
- Set 0 has 2 duplicates in every run, both outside the unit (DEBT.tsv).
- Re-run on the final objects after the 00:46Z landings (A2 / B2 / C2: the final NEW object and the fh2 / fn2 owner objects). The
  census is unchanged (ext2.txt == ext.txt) and no ext source or header is newer than the ext compile. The results are the same:
  A2 +1, B2 0, C2 +1.

## Table, census, tracker, T3
- Table re-derive (witness501s slots_obj + derive): the 3 lines 0x0097B3F0 witnesses (the vftable, Initialise and Clone) still
  reproduce: the vftable through the leaf relocation, the two slots as same_witness. Slot pairs HEAD == new (evidence/slots).
- TABLE_CHANGES: 2 adds witnessed by the run row (GetAnimationIndex -> 0x008565B0, IsKnockdownStrike -> 0x008565D0).
  - Both are self-check slot pairs: the slot symbol string-equals the target's landed self. This is the HP26 witness-stage slot form, and
    the HEAD object emits them too.
  - They are severable: dropping them changes no other gate, and the tracker moves are the same two.
  - The 7 other_spelling slot pairs are withheld (R527-1 / RN-B1-1; DEBT, F-WM4COVER-5).
  - Add-line census (RN-WN3A-5): the adds retire no spelling, so no deletion census is needed. Every other emitter of
    `??_7CCreatureAction_JumpOutFromCover@@6B@` emits the same two slots and only adds witnesses: the new row, and any landed row that
    constructs the class.
- HAND_TABLE_CHANGES: none.
- `apply_table --dry`: `{'add': 2}` misses 0; multi-target 21 -> 21.
- Old-spelling census: N/A. No spelling is dropped: the owner self is unchanged and no table line is deleted.
- Includer closure, objeq sample, RHP37-3: N/A, because there is no header change.
- Tracker. Sandbox HEAD v sandbox HEAD + unit + NEW (EXPECTED_MOVES written first: work/trk/EXPECTED_written_at.txt):
  - Moves, exactly the expected two: 0x01298860 and 0x01298864, no record -> agree_descriptive.
  - **0 new splits.**
  - Records whose status is unchanged: 0x0097A1B0 agree_pdb (landed n -> y); 0x0097B3F0, 0x008565B0 and 0x008565D0 agree_pdb (one
    more witness); 0x0124F2B8 split_unknown, still 2 spellings.
  - agree_descriptive 2091 -> 2093. Every other count is equal (agree_pdb 32,890, split_unknown 6,161).
- T3:
  - Neither 0x0097A1B0 nor 0x0097B3F0 appears in any column of T3_PORT_QUEUE.
  - Lines that name a relocation target in any column: 14 for NEW (NEW/T3_PULL.tsv) and 8 for the unit (UNITS/COVER/T3_PULL.tsv).
    All are pull_and_restore and none is answered.

## Callee pairs
- Differential (owner): symcmp HEAD v new compares every external symbol's bytes and full relocation list, symbol by symbol. Everything
  is RAW_EQUAL, including the leaf's 6 relocations, so no callee pair changes.
- Absolute:
  - strict RELOCS vland RM PASS on both objects;
  - name_gate OK on every leaf relocation: the owner's 5 callees / globals, and the new row's 17 (OK, DEBT TWO_PI, DESC x2);
  - the vftable slots read with witness501s (evidence/slots), never raw objdump.

## Bookkeeping at landing
- `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv` line 326 (0x0097A1B0, the wfm2 verifier's two blockers) is answered
  by this hand-back and should be closed when the row lands.
- NEW/FLAGS.tsv has an empty flags column: the row compiles with the base flags (/O2 /Oy /W3) only.

## Rulings used
- R-WFM2-DUP: the pair is cleared by the owner port in the same unit, so no ruling is needed.
- R-WFM4-1: the test exercises the row's own code (body verbatim, the row's defines and includes, instrumented stubs only).
- R-WFM4-3: the data names are one-source.
- No new ruling is needed (RULINGS_NEEDED.tsv is empty).

## Final staleness check (00:54Z, after the 00:46Z wfm4 SFX / ENEMY landings; no marker)
- orig/ equals the repo source and test of 0x0097B3F0; engine/CCreatureAction_JumpOutFromCover.h is unchanged since the first grade.
- Re-taken at the current HEAD (UNITS/COVER/evidence/final_regrade.txt):
  - vland NEW (both modes) and owner HEAD / new (both modes): every one RM PASS;
  - the four name_gate runs: the same results;
  - pk 6 EQ / 35 NOADDR;
  - definers: the same 5 lines;
  - owner symcmp: the same;
  - `apply_table --dry`: the same.
- The tracker sandboxes were re-run: exactly the 2 expected moves, 0 new splits (evidence/tracker/moves2.txt).
- T3_PULL line numbers were re-read against the current queue and all match.
