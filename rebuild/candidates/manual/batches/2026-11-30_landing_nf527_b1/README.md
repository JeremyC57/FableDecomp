# NF527 landing (2026-11-30): sixteen CPersistContext_Transferable* slot selves (B1), the CQuestManager / CDriveManager singleton `??_G` (S2), and the CPlayerGui ctor's singleton opt-in (S3)

The hand-back is in `pending/2026-11-30_nf527_handback/`, and rulings R527-1..3 are in BRIEF_NF_BATCH.md.
- **Batches:** `_b1/` (this one), `../2026-11-30_landing_nf527_s2/`, `../2026-11-30_landing_nf527_s3/`.
- **Result:** 19 rows. agree_pdb 32,062 -> 32,081.

## The units
- **B1** (PLAN2 P2, 16 rows): the TransferableVector `Size` / `TransferIn` / `TransferOut` and TransferableComponent `TransferOut`
  selves, ported onto `engine/CPersistContext_TransferableVector.h` / `CPersistContext_TransferableComponent.h`.
  - Every callee keeps its HEAD spelling (UND sets equal HEAD v new). The rows keep the row-local models NF527 lists in DEBT.
  - HAND adds the 16 slot lines (one per vftable emitter).
  - 10 catalog relabels to the PDB slot member and its real T. This includes F527-12's misnamed T: 0x0057F6E9 is now `<long>`,
    0x005E8CC0 `<unsigned long>`, and 0x005663C0 `<float>`.
  - Names: 6 in Ego_r + FableWin, 10 in FableWin only (one PDB).
- **S2** (R525-2's answer): 0x004B6AA0 / 0x009A6B70 move onto `engine/CTBaseSingletonNoDefaultAlloc.h` in 0x0043CB60's form, as
  `??_G?$CTBaseSingletonNoDefaultAlloc@VCQuestManager@@@@UAEPAXI@Z` / `...@VCDriveManager@@@@...` (Ego_r + FableWin).
  - TABLE_CHANGES adds `??_7?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@6B@ 0129afec` (Ego_d, RTTI).
  - HAND adds `??_E<CQuestManager> 004b6aa0`, witnessed by 0x004B4770.
  - No stand-in pair was added, so multi-target stays 21.
- **S3** (R525-1's fix): 0x0043B570 defines `FABLE_RETAIL_SINGLETON_INLINE_DTOR`. Its pick-any `??_G<CPlayerGui>` copy goes from NEQ
  (30 v 31) to EQ at 0x0043CB60, which closes the R525-1 DEBT line.

## The coordinator's checks (`land_check.py`)
- **HEAD:** `c977677ff3..06ec41b7e5` touches only the dashboard files, so NF527's definer links stand. The tracker was rerun at post.
- **Names:** all 18 new selves and the `??_7<CDriveManager>` spelling are character-for-character in a PDB set.
- **Tests:** no run dir has `tests/`, and the recheck graded every row with its HEAD test: 0 held.
- **S2 definer link (NF527 evidence):** duplicates 1 -> 1, 0 new unresolved, with the plant stated first.
- **The screen** kept S3's two 1.7 MB clang layout dumps out of the repo (EXCLUDED.md).
- **pre:** all OK on the three run dirs and the hand-back copy.
- **land:** 16 + 2 + 1 landed, 0 held. Multi-target lines 21 -> 21.
- **HAND_TABLE_CHANGES:** B1 16 adds, S2 1 add. `--dry` clean, multi-target 21.
- **Tracker:** against NF526's post rec dump, with the moves written first. Exactly 19 moves, giving agree_pdb 32,081:
  - B1's 16 rows standin -> agree_pdb;
  - 0x004B6AA0 / 0x009A6B70 agree_std -> agree_pdb;
  - 0x0129AFEC, absent from the base, -> agree_pdb.
  - land_check's tracker stage now reads a header line and a `None` from-status (tools fix).
- **pk_all `--leaf`:** 0 NEQ in all 19 objects.
- **Re-witness (slot reader), with the emitters as extras:**
  - B1: 27 rows, 0 missing, control 60 of 60 (28 through a slot).
    - The derive shows exactly R527-1's 8 other-spelling slot pairs (`slot_missing` 8, at split_fixable stand-in targets). They are not
      added (R527-1).
  - S2: 3 rows, control 10 of 10.
    - The one missing pair is in the extra 0x004B4770, which this landing does not edit: `?DestroyPairs@@YIXPAUCPersistPair@@0ABU__false_type@@@Z`
      -> 0x004B93E0, whose self is the agree_std `??$__destroy_aux<pair<CCharString,CPersistInfo>>`.
    - It was there before this landing, and adding it would create a split, so it is not added (RHP25-5).
  - S3: control 82 of 82 (2 through a slot), the same count as HP30, so R527-2 holds with no table change.
    - pk: `??_G<CPlayerGui>` reads EQ 31 / 31 at 0x0043CB60. The only gain is a NOADDR `??1<CPlayerGui>` copy (leafref n, reach n).

## Left
- R527-1's 8 slot pairs land with their targets' ports.
- R527-3's RTTI test runs on the 14 same_class_multi_address targets.
- INHERITED_ROUTING: 34 header_queue pairs plus F527-10 / F527-11, the CItem ctor and the Resize rows. These are HP31's scope.
- NF527 item 3 and 0x00B1DB00 run first in the next naming brief.
- F527-15: T3 line 3549 may be closable.
