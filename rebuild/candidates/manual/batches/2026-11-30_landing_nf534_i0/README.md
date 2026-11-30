# NF534 landing (2026-11-30): the CCameraPointModeBase unit and the NShape::CTrack unit (I0), two P6 retypes (P1)

The hand-back is in `pending/2026-11-30_nf534_handback/`, and ruling NF534-1 is in BRIEF_NF_BATCH.md. `../2026-11-30_landing_nf534_p1/`
is the same landing.
- **Result:** 8 rows. agree_pdb 32,178 -> 32,184 (6 moves). Landed with `land_all.sh`. Both units NF532 held at landing came back fixed.

## The rows
- **Unit 0056e2f0 (4 rows):**
  - 0x0056E2F0's self becomes the PDB `??_GCCameraPointModeBase@NCameraModes@@MAEPAXI@Z` (FableWin / Ego_d: protected virtual dtor).
  - 0x0056E2D0 drops its `#pragma optimize("s",on)` (NF534-1). Its leaf stays byte-equal, and its file now emits the 49-byte `??_G`
    copy that reads EQ at 0x0056E2F0 instead of a 28-byte NEQ one.
  - 0x0056E3E0 / 0x0069DF50 (NF529's rows) replace `MakeOne` (`return new X;`) with a destroy-only helper. They no longer emit the
    base vftable, the base `??_G` or the `??0` copies. The two strong `MakeOne` duplicates in HEAD are gone (definer link 2 -> 0).
  - TABLE: `??_E...MAE` -> 0x0056E2F0, witnessed by 0x0056E2D0. This supersedes NF532's HAND line, whose witness no longer emits the
    base vftable.
  - Census beyond the run: pk `--addrs` on the 14 other landed rows that model CCameraPointModeBase; none emits the MAE `??_G` / `??_E`.
- **Unit 00764f70 (2 rows):**
  - 0x00764F70 `??1CShape@NShape@@UAE@XZ`, with the row-carried inline body (NF532-1; DEBT until F532-9).
  - 0x007650D0 `??_GCTrack@NShape@@UAEPAXI@Z` on `engine/NShape_CClosedShapeBase.h`, with only CTrack modelled locally. Its helper
    only destroys, so the 40-byte `??0CTrack` copy that NF532-4 held on is no longer emitted. Its vftable slots match retail 0x0126A288.
  - TABLE: replace `??1CBase_00764f70` -> `??1CShape@NShape@@UAE@XZ`, delete `??_7CTrack@@6B@`, add the three CTrack slots.
- **P1 (2 rows):** 0x004FAB10 `?ContainsPoint@C2DBoxI@@QBE_NABVC2DCoordI@@@Z` and 0x009CC0B0
  `?GetRandomValidationValue@CBankFile@@AAEKXZ`, onto their headers.
- **Gained copies:** pick-any `??1` of CSnapToPoint, CFixedDolly and CTrack. They read NOADDR; no table line or self names them, and the
  one bodiless declaration (0x0056E3B0's `virtual ~CSnapToPoint();`) is never referenced (no inline ctor, so no vftable).

## Checks
- **land_all.sh:** pre OK on both runs; land 6 + 2, 0 held; multi-target 21 -> 21.
- **Tracker:** against NF533's post rec dump. Exactly the 6 expected moves, giving agree_pdb 32,184 and agree_std 5,336.
- **pk:** 0 NEQ in all 8 objects, under the NF532-4 rule.
- **Re-witness (slot reader):** 0 missing pairs; control I0 9 of 9 (4 through a slot), P1 1 of 1.
- **Closed:** HEADER_QUEUE's CTrack line, and the HOLDS lines for 0x0056E2F0, 0x0056E3E0 / 0x0069DF50 / 0x007650D0 and 0x00764F70 /
  0x007650D0. F532-9 (inline `~CShape` in the header) stays open.
