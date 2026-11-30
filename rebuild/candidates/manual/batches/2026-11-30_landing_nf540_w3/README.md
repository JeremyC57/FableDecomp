# NF540 landing (2026-11-30): 0x007634E0's inline ~CShape, the 0x00550A70 unit, and nine P4 rows (I1, W3, P4)

The hand-back is in `pending/2026-11-30_nf540_handback/`, and rulings NF540-1..6 are in BRIEF_NF_BATCH.md. The batches are `_w3/`
(this one), `../2026-11-30_landing_nf540_i1/` and `../2026-11-30_landing_nf540_p4/`.
- **Result:** 12 rows. agree_pdb 32,256 -> 32,264 (8 moves). Landed with `land_all.sh`, second run.

## The runs
- **I1 (1 row, no move):** 0x007634E0 carries the inline `~CShape` body. The coordinator's pk `--addrs` on the landed object reads
  `??_GCShape` EQ at 0x00764FC0 (63 B) and `??1CShape` EQ at 0x00764F70 (43 B). That closes F538-1, and its debt line is removed.
- **W3 (2 rows, one unit, NF540-3):** 0x00550A70, the CEnginePrimitive2DAnimatingMesh ctor, moves to its PDB spelling (`EEngineInterpolationSet`).
  - It is defined `inline` with an emitting use, as a pick-any copy. Its same-TU owner 0x005502E0 keeps the body `__declspec(noinline) inline`.
  - The owner's object changes only from strong to pick-any for that symbol (leaf raw 1288/1288). Demoting it to a declaration moves Draw's
    leaf (1300 v 1288), which shows retail's TU saw the body.
  - The pk of the landed 0x005502E0 reads its copy EQ at 0x00550A70.
  - TABLE_CHANGES adds two C3DAnimationState slot pairs witnessed by 0x005502E0. Closes HOLDS line 158.
  - Debt: 0x005502E0's unchanged leaf calls `??0C3DAnimationBlendState@@QAE@XZ` at 0x004C2DD0, but the table binds that spelling to
    0x00C59BA0. The re-witness reads that one missing pair, and the derived add (which would make it two-target) is not applied.
- **P4 (9 rows):**
  - 0x006E8730: row-carried pick-any, EQ, as 0x006EAE20 already emits it.
  - 0x0091D820 + 0x0095A890: one unit, NF540-5. `virtual` on the row-local declarations matches
    `engine/CAIStateGroup_EnemyCreatureBase.h`; layout SAME.
  - 0x00A3C310 + 0x00A9F0D0: one unit.
  - 0x009EB690, 0x009EB8E0, 0x00A2D5F0 and 0x00BE03A0.
  - Two table deletes: the old Initialise and AddCombinationBlend spellings.

## Not landed
- **U2** (0x00657037, 0x0064E1E4, 0x0064E24F): held, NF540-2. No landed object defines the two-argument STLport `resize` callee at
  0x00656F6D. NF541 item 1 has the probe.
- **0x00B50C80 + 0x00BB6B50:** pulled, NF540-4 refused (header lane). 0x00BB6B50's own respell goes to NF541 item 2.
- **0x009B05F0:** pulled after run 1. pk stopped on its leaf-referenced NEQ strong `?InsertGrow@CFileChecksumMap` copy (0x009B71B0).
  The coordinator's objdump compare shows its callees changed too (`begin` / `end` move from the CWideStringVector stand-in to
  `std::vector<CWideString>`), so HP31-1 does not apply (R502-2). Run 1 was reverted with `git checkout` and re-run without it
  (`run1/` in the coordinator's scratch).

## Before landing
- **T3:** `t3_mentions()` finds no line naming any row.
- **Census, by source text, not by compile:** class token and member over `rebuild/src`. The outside hits are declarations, other
  overloads (0x009CB910's `AddCombinationBlend` is `QAEPAV1@PAV`), or the known EQ pick-any copies (0x0064E978, 0x006EAE20).
- **Pre-stage hold, fixed:** NF541's claim text named 0x005502E0. It was reworded to keep the probe without the address.

## Checks
- **land_all.sh:** pre OK on all three runs; land 1 + 2 + 9, 0 held; multi-target 21 -> 21.
- **Tracker:** against NF538's post rec dump. Exactly the 8 expected moves, giving agree_pdb 32,264.
- **pk:** 0 leaf-referenced NEQ. Three reach-only NEQ copies in W3 are NEQ in HEAD too (debt).
- **Re-witness:**
  - I1: control 13 of 13.
  - W3: 1 missing pair (the debt above); control 4 of 4.
  - P4: 0 missing; control 3 of 3.
