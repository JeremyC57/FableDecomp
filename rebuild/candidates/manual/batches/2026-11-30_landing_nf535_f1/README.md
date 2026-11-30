# NF535 landing (2026-11-30): 15 filter retypes (F1), three pick-any owner units (E2), six GetBoundingInfo callers (G1), ten renames (R4)

The hand-back is in `pending/2026-11-30_nf535_handback/`, and rulings NF535-1..5 are in BRIEF_NF_BATCH.md.
`../2026-11-30_landing_nf535_{e2,g1,r4}/` are the same landing.
- **Result:** 39 rows. agree_pdb 32,184 -> 32,214 (30 moves). Landed with `land_all.sh`.

## The rows
- **F1 (15 rows):** 14 no-header filter `operator()` / ctor retypes, from `(T*)` to the PDB's `(const T&)` const (NF533-2, R489-3).
  - The rows: 0x006A7020, 0x006A7430, 0x006A75B0, 0x006A7700, 0x006A7960, 0x006A7990, 0x006A7AD0, 0x006A8370, 0x006A8630, 0x006A8B40,
    0x006A8C00, 0x006A8C60, 0x006AF180 and 0x006AF280.
  - **0x00830320** `?IsAvailableForInteractionType@CThingAICreature@@QBE_NW4ECreatureInteractionType@@@Z` lands with unit 006a7430
    (NF535-4: R499-2's callee check needs it). It moves from split_unknown.
  - No body null-tests, reassigns or indexes its parameter.
  - 0x006AF180 / 0x006AF280 moved their event class onto `engine/CMessageEvent.h` (NF535-3).
  - Three classes are declared with the PDB spellings in shared group headers (F535-3, queued).
  - **Held:** 0x006A81F0 / 0x006A8240. 0x00744FB0 emits their selves as NEQ pick-any copies; they go to NF537.
- **E2 (8 rows, three units):** RHP5-9's EQ branch (NF535-1). Each owner emits its self as a pick-any COMDAT through an
  anonymous-namespace `inline_depth(0)` use, so the rows that inline it link with 0 added.
  - 00633be0: 0x00633BE0 GetCurrentMode; 0x00633BF0 / 0x00633CB0 UnInitActiveMode / InitActiveMode to `AAEXW4EPlayerMode@@`.
  - 009f2e20: 0x009F2E20 Uninitialise (CSurface.h's PASS26 inline body); 0x009F2E70, the unchanged Option S thin row;
    0x009F2EC0 / 0x009F2F10 leave `CSurface_Methods` for CSurface.
  - 00a5c5c0: 0x00A5C5C0 SetCapacity `QAEXI` -> `QAEXK`; 0x00A5C570's copy reads EQ at 0x00A5C5C0.
  - That retail compiled GetCurrentMode / SetCapacity inline is unproven (DEBT; F535-4 queued).
- **G1 (6 rows):** the GetBoundingInfo callers 0x00815200, 0x006698D0, 0x00669110, 0x009175E0, 0x00917A10 and 0x00917520 move off the
  pointer stand-in onto the PDB `?GetBoundingInfo@CTCPhysicsBase@@QBEXAAVC3DVector@@AAM@Z`. Their own selves are unchanged, so there
  are no tracker moves. 0x0050EF30 is the last binder of the stand-in (NF537).
- **R4 (10 rows):** made-up method names respelled to their PDB names. Every name is in Ego_r and FableWin, and another landed row
  already binds it to the same address.
  - The rows: 0x004933E6, 0x004BFF60, 0x005819F2, 0x00637A10, 0x00662040, 0x00687E70, 0x00728460, 0x007E92D0, 0x00829D20 and
    0x008DA990.
  - 0x00728460's row-local member goes `void*` -> `unsigned long`, matching Ego_r's `ulong Seed` at +0x18 (NF535-5).
  - 10 relabels.

## Checks
- **land_all.sh:** pre OK on all four runs (after setting NF535's claim to done); land 15 + 8 + 6 + 10, 0 held; multi-target 21 -> 21.
- **Tracker:** against NF534's post rec dump. Exactly the 30 expected moves, giving agree_pdb 32,214.
- **pk:** 0 leaf-referenced NEQ in all 39 objects, and no gained copy at a table address. G1 has one reach-only NEQ that HEAD's object
  also has (debt).
- **Re-witness (slot reader):** 0 missing pairs; controls 3 of 3, 2 of 2, 2 of 2, 10 of 10.
- **T3:** none pulled. T3 lines 1448 (nf312) and 1466 (nf314) name G1 rows only in their reason text, and stay open.
- **Closed:** the E2 HOLDS lines (0x00633BF0 / 0x00633CB0, 0x00A5C5C0, 0x009F2EC0 / 0x009F2F10) and HEADER_QUEUE F533-1 / NF531-3.

## Addendum (coordinator, after landing)
- **0x00830320's spellings:**
  - Before: self `?IsAvailableForInteractionType@CThingAICreature@@QAE_NJ@Z`, plus the binder 0x006A7430's
    `...@@QAE_NW4ECreatureInteractionType@@@Z`.
  - After: one spelling, `?IsAvailableForInteractionType@CThingAICreature@@QBE_NW4ECreatureInteractionType@@@Z` (Ego_r + FableWin),
    bound by 0x006A7430 and the self.
  - What ties the name to the body: the binder 0x006A7430 (CThingFilter_IsAvailableForCreatureInteraction) calls this address. R499-2's
    callee check failed it until the callee carried the PDB spelling, and both PDB sets have only this one spelling.
- **T3 read in full:** nf312 (0x006689E0, the strong OverlappingSphere self duplicating 0x00669110's pick-any copy) and nf314 (0x0082D2D0;
  0x00917A10 needs const plus `CDefPointer<const CSimBuildingDef>`) are not answered by G1's GetBoundingInfo respells. Both stay open.
