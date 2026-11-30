# NF529 landing (2026-11-30): the NCameraModes / CGenericVar `??_G` rows (I1), 0x008571A0 (I2), 15 `??_G` header ports (B1)

The hand-back is in `pending/2026-11-30_nf529_handback/`, and rulings NF529-1..3 are in BRIEF_NF_BATCH.md.
`../2026-11-30_landing_nf529_i2/` and `../2026-11-30_landing_nf529_b1/` are the same landing.
- **Result:** 19 rows. agree_pdb 32,113 -> 32,134. Landed with `land_all.sh`.

## The rows
- **I1 (3 rows):**
  - 0x0056E3E0 `??_GCSnapToPoint@NCameraModes@@UAEPAXI@Z` (Ego_d) and 0x0069DF50 `??_GCFixedDolly@NCameraModes@@UAEPAXI@Z`
    (FableWin), in the R524-3 form.
    - The row-local base stand-in `CBase_0056e2d0` becomes `NCameraModes::CCameraPointModeBase` with its protected virtual dtor
      `??1CCameraPointModeBase@NCameraModes@@MAE@XZ` (FableWin), so 0x0056E2D0 goes to agree_pdb.
    - No header defines the direct base CCameraPointModeBase (rtti_bases: it derives from `NCameraModes::CBase`, which has
      `engine/NCameraModes_CBase.h`). The rows call only its out-of-line dtor, so the local model stays.
  - 0x009EA230 `??_GCGenericVar@@UAEPAXI@Z` (FableWin), now on `engine/CGenericVar.h`. The self spelling is unchanged.
  - TABLE: 2 replaces (the base dtor; `??_7CFixedDolly@@6B@` -> the namespaced spelling), 1 delete (`??_7CSnapToPoint@@6B@`).
    - Census: every other landed `CSnapToPoint` model is namespaced. The other global `CFixedDolly` model (0x0087B6F0) has no inline
      ctor or dtor, so it emits no vftable. No landed source names `CBase_0056e2d0` outside the run.
- **Pulled at landing: 0x007650D0** `??_GCTrack@NShape@@`. Its base `NShape::CShape` is defined in
  `engine/NShape_CClosedShapeBase.h`, so a row-local CShape model breaks the shared-header rule. It goes to NF532 to port onto the
  header (HEADER_QUEUE). That also takes out its two derived moves (0x00764F70, 0x0126A288).
- **I2 (1 row):** 0x008571A0 `?GetAnimationTransitionInTime@CCombatActionBase@@UBEJXZ` (Ego_r + FableWin), on
  `engine/CCombatActionBase.h` (0x00859EF0's macro set).
  - Identity: CCombatActionBase's own vftable 0x01259E44 has 0x008571A0 at slot 8 (read from the retail image).
  - T3 nf306 (0x005E0280) was pulled for the landing and restored after the tracker: its question is unchanged.
- **B1 (15 rows):** `??_G` rows moved from stand-in functions onto their engine headers with an emission harness (NF528 B2's
  recipe).
  - Rows: 0x004582BA, 0x00459AA2, 0x00900B65, 0x00437020, 0x004371F0, 0x004664FF, 0x004C20F0, 0x004C3D10, 0x009A4E40, 0x00A73CC0,
    0x00A96000, 0x00A9D2C0, 0x00B3ACD0, 0x00B3ECA0 and 0x00B2FB10.
  - Every new spelling is in a PDB set (54 symbols checked).
  - Tests: 0x00459AA2 and 0x004664FF linked the stand-in, so their tests were edited (in `tests/`). The other HEAD tests are
    self-contained models; they pass unchanged and are DEBT.
- **Relabels:** 16 rows to the `` `scalar deleting destructor' `` leaf.

## Checks
- **land_all.sh:** pre OK on all three runs; land 3 + 1 + 15, 0 held; multi-target 21 -> 21; HAND 15 slot adds, misses 0.
- **T3:** nf285 0x0056E2D0 closes (its text, "stand-in base CBase_0056e2d0 for the protected virtual ~CCameraPointModeBase", is
  what I1 does; `T3_CLOSED.tsv`). nf306 is restored.
- **Tracker:** against NF530's post rec dump. Exactly the 22 expected moves, giving agree_pdb 32,134 and agree_std 5,338.
- **pk:** 0 leaf-referenced NEQ in all 19 objects. Gained pick-any copies read `leafref n, reach n` (R524-1).
- **Re-witness (slot reader):** 0 missing pairs in every run.
  - I1: 3 rows, control 3 of 3.
  - I2: no line to reproduce.
  - B1: 29 rows, control 100 of 100 (48 through a slot); the 15 HAND lines are in the table.
- **Derived slot adds not applied** (RHP25-5 / NF529-2): I1 6 and B1 28 other-spelling pairs. They are NF532's item 3.
