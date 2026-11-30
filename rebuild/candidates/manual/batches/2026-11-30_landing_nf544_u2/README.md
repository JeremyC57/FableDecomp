# NF544 landing (2026-11-30): the GetTimeToBlendIn unit, two singles, three CActionEvent ctors, the C3DMeshFile chunk rows

The hand-back is in `pending/2026-11-30_nf544_handback/` (with its P5a screen in `screen/`), and ruling NF544-1 is in BRIEF_NF_BATCH.md.
The batches are `_u2/` (this one) and `../2026-11-30_landing_nf544_{r1,e1,c3}/`.
- **Result:** 21 rows. agree_pdb 32,352 -> 32,362 (10 moves). Landed with `land_all.sh`; no pk stop.

## The runs
- **U2 (12 rows, one unit):** 0x005DC230 -> `?GetTimeToBlendIn@CAnimationEntry@@QBEJABVCThing@@@Z`, with eleven binders.
  - The compiled census and the retail call sites found seven more binders than F541-3 named. They emitted the three other old spellings,
    and respelling all of them closes the target (5 spellings -> 1).
  - TABLE_CHANGES deletes four duplicates of the ABV line witnessed by 0x008619C0.
  - Five binders keep their landed short Leaf lines; RESULTS and SELF_SYMBOLS carry the full self.
- **R1 (2 rows):**
  - 0x0093C6D0.
  - 0x00402130 -> `?TestDirForValidFilePermissions@@YIKABVCWideString@@@Z`. NF542-2's call-target kind: Ego_r's GFMain calls it three
    times, as the agree_pdb retail GFMain 0x00402510 calls 0x00402130. Catalog relabelled.
- **E1 (3 rows, NF544-1):** the CActionEvent ctors 0x00695690, 0x00695400 and 0x006955F0 (FableWin-only names, one PDB).
  - Their row-local CActionEventBase fields +0x0C / +0x10 become `CThingCreatureBase*` / `CGameCameraManager*`, as
    `engine/NCreatureActionEvents.h` declares them.
- **C3 (4 rows):** the C3DMeshFile chunk rows.
  - 0x00AA96B0 + 0x00AA9910 are one unit, with one table replace.
  - Also 0x00AAEA90 and 0x00AAACD0. 0x00AAACD0 is FableWin-only; its test is edited because it links the row object.
  - strict grades improve from HEADER_POLICY to RELOCATION_MATCH, and name_gate goes FAIL -> PASS on all four.

## Before landing
- **Marker:** written by hand first.
- **T3:** `t3_mentions()` finds no line naming any row. NF544's T3_PULL lines name rows only in reason text.
- **Census, by source text, not by compile:** the outside hits are the classes' default constructors (other spellings) and GFMain's
  declaration of the free function.
- **pk evidence:** no leaf-referenced NEQ copy.

## Checks
- **land_all.sh:** pre OK; land 12 + 2 + 3 + 4, 0 held; multi-target 21 -> 21; relabel 1.
- **Tracker:** against NF543's post rec dump. Exactly the 10 expected moves, giving agree_pdb 32,362.
- **pk:** 0 leaf-referenced NEQ, 0 reach-only NEQ.
- **Re-witness:** 0 missing pairs; controls 12 of 12, 3 of 3, 0 of 0 and 1 of 1.
