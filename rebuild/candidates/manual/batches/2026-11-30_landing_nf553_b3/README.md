# NF553 landing (2026-11-30): five rename-level rows, SetLeftStickLookAround, two Start -> Open binders

The hand-back is in `pending/2026-11-30_nf553_handback/` (VERDICTS.tsv, POOL.tsv). Rulings NF553-1..3 are in BRIEF_NF_BATCH.md.
Batches: `_b3/` (this one) and `../2026-11-30_landing_nf553_{b1,b2}/`. 8 rows; agree_pdb 32,473 -> 32,481 (8 moves). Landed with
`land_all.sh` against NF551's post rec dump.

## Runs
- **B3 (5 rows, rename level):**
  - 0x00584EDC: `CComponent*` -> `NUISystem::CComponent*` (NF553-2: the type is used only as a pointer).
  - 0x00647457: the enum now comes from `engine/EStatUpdateType.h`.
  - 0x00418C3B: `__cdecl` -> `__fastcall` on a no-argument static (NF553-3).
    - The catalog flags carry `/GS`.
    - GFMain 0x00402510 already binds the `SIXXZ` spelling.
  - 0x00AF4530: CCharString moves to global scope, and its callees are respelled to GetPSCManager (0x00AEAB00) and AllocatePSC (0x00AF28C0).
    - Two table replaces; each leaves the target's PDB self.
    - That closes 0x00AEAB00 and 0x00AF28C0 as well.
    - T3 lines nf303 749 / 931 are answered and moved to `naming/T3_CLOSED_NF553.tsv`.
  - 0x00A77E80: `const` plus unsigned. Its row-local node slot 15 is `const`, as `CANavQuadTreeNode.h` declares it.
- **B1 (1 row): 0x0084CF60 -> `?SetLeftStickLookAround@CBase@NCameraModes@@QAEXABVC2DVector@@@Z`.** Two sources:
  - **NF539-1 elimination:** the only unbound CBase PDB name of that signature, and the only unproven address of that shape in the
    CBase TU span.
  - **NF539-1(b):** the proven 0x0084CF40 SetRightStickLookAround writes RightStickVector at +0x90 / +0x94. Ego_r's layout puts
    LeftStickVector immediately after RightStickVector, and this row writes +0x98 / +0x9C.
  - The catalog is relabelled, and the test is rewritten on the header.
- **B2 (2 rows): 0x0064E019 and 0x0049319C** respell the untabled stand-in `Start` to the landed self
  `?Open@CFadeInFadeOutBase@@QAEXMMVCRGBColour@@@Z` (0x00434840). No move: 0x00434840 stays split on the `_Methods` line from
  0x0066EA46 (F553-1, NF555's first row).

## Not landed
- **Held (6):**
  - 0x0082BA00 (R491-2);
  - 0x00760870 and 0x008EFA00 (class-type retypes into types the rows reach into);
  - 0x00890040, 0x00891AC0 and 0x00891BB0 (rtti_conflict, NF553-1).
- **Header lane (2):** 0x005DAD10 and 0x007C8660 (F553-2 / F553-3).
- **no_time (91):**
  - 41 go to NF555 as a probed pool;
  - 35 are the next pool;
  - 16 `_Methods` virtual class moves wait for the coordinator's slot-label control.

## Checks
- **land_all.sh:** pre OK. Land 2 + 1 + 5, 0 held; multi-target 21 -> 21; relabel 1.
- **Tracker:** exactly the 8 expected moves, giving agree_pdb 32,481.
- **pk:** 0 leaf-referenced NEQ.
  - 0x00AF4530 keeps two reach-only NEQ copies, ReleaseData and DeleteData, which are NEQ in HEAD's object too (debt).
- **Re-witness:** 0 missing pairs.
  - B3 derived one pair: Write@CBinaryFileDataWriter at the agree_descriptive 0x00418EF7, in another spelling. It stays unapplied.
- **T3:** lines 94 and 529 were pulled and restored from the saved copy. No includers. No stray cl.exe.
