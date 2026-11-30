# NF528 landing (2026-11-30): 0x004784E4 Transfer (B1) and fifteen `??_G` rows on their engine headers (B2)

The hand-back is in `pending/2026-11-30_nf528_handback/`, and rulings NF528-1..3 are in BRIEF_NF_BATCH.md. `../2026-11-30_landing_nf528_b2/`
is the same landing.
- **Result:** 16 rows. agree_pdb 32,092 -> 32,108.
- **Landed with** `coordinator/land_all.sh`, stop-on-fail. Full log: scratch `r29/nf528land/land_all.log`.

## The rows
- **B1:** 0x004784E4 `?Transfer@CAppearanceModifierScalingDef@@UAEXAAVCPersistContext@@@Z` (Ego_r + FableWin).
  - No header edit.
  - HAND adds the slot line, witnessed by 0x00478512 (NF526-3).
  - T3 nf324 on 0x004784E4 is answered and closed (`T3_CLOSED.tsv`).
- **B2:**
  - The rows: 0x00456851, 0x004E3BF2, 0x008FEC45, 0x008FF0BE, 0x008FF4C6, 0x0090109E, 0x00901AAD, 0x009002C9, 0x008FFBC8,
    0x008FF027, 0x008FFC9C, 0x00458C4A, 0x0045896B, 0x00478855 and 0x00A0A920.
  - Each self becomes the class's PDB `??_G`.
  - 13 rows use the implicit copy-ctor harness (NF528-2). 0x00478855 uses plain `delete new T`. 0x00A0A920 is NF526-1's item 2
    (NF528-1).
  - TABLE_CHANGES adds 16 class slot lines, and replaces `?CMeleeCombatAbilityDef_Destruct@@YIXPAX@Z` -> `??1CMeleeCombatAbilityDef@@UAE@XZ`
    at 0x00458C66, whose only emitter was the row itself.
  - HAND adds the 15 `??_E` slot-0 lines.
  - 15 relabels to `` `scalar deleting destructor' ``.

## The coordinator's checks
- **Names:** all 16 selves are in a PDB set.
- **Units:** no new object references another row's self.
- **Census:** the replaced spelling appears only in 0x00458C4A's own source.
- **Tests:** the HEAD tests are self-contained, so none links a stand-in. Not run on this lane; DEBT line.
- **The screen** moved 13 link-test DLLs to scratch.
- **pre:** OK. **land:** 1 + 15, 0 held, multi-target 21 -> 21. **HAND:** 1 + 15 adds, misses 0. **relabel:** 15.
- **Tracker:** against HP31's post rec dump. Exactly 17 expected moves, giving agree_pdb 32,108:
  - 16 rtti_identified -> agree_pdb;
  - 0x00458C66 split_unknown -> split_fixable, a narrowing.
- **pk:** 0 leaf-referenced NEQ, and 0 `reach y` NEQ.
  - The gained copies are all `leafref n` / `reach n` (R524-1). They are the copy ctors of the harness and the class bases.
  - Some read NEQ against a landed copy, for example `??_GCBaseClass` at 0x0099A470, 28 v 31, and the
    `CIntelligentPointer<T>` copy ctors (27 v 37). They are unreferenced pick-any copies, not retail's bodies for those spellings.
- **Re-witness:** B1 control 3 of 3; B2 30 rows, 0 missing, control 51 of 51 (33 through a slot).
  - The derives list 6 + 46 other-spelling slot pairs. They are not added (NF528-3), and they are NF530's pool.
