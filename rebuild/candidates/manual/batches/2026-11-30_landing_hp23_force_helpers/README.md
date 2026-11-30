# HP23 landing (2026-11-30): the CTCPhysicsStandard force helpers, the CDrawAbilityButtons and CDrawGuildSeal destructor pairs

The hand-back is in `pending/2026-11-30_hp23_handback/`, and rulings RHP23-1 / RHP23-2 are in BRIEF_NF_BATCH.md.
- `_hp23_ab_dtor/` and `_hp23_gs_dtor/` are the same landing.
- 6 rows in 3 units, plus three headers; 0 held.
- agree_pdb 31,961 -> 31,966 by the units, then 31,964 after two R495-2 lines (below).

## hp23_force_helpers (this batch): 0x008E5F00, 0x008E5FB0 + engine/CTCPhysicsStandard.h
- **Header:** a new add-only opt-in `FABLE_RETAIL_CTCPHYSICSSTANDARD_FORCE_HELPERS` declares the two protected members. equiv_check: 0
  of 54 includers differ.
- **The new selves (FableWin, one PDB; the mapping proven by three sources, HP22 evidence/i3/IDENTITY.tsv):**
  - 0x008E5F00: `?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ`;
  - 0x008E5FB0: `?ApplyEnvironmentalForces@CTCPhysicsStandard@@IAEXXZ`.
- **Checks:**
  - Both functions are byte-equal to HEAD, and the self is the only symbol change. pk 0 NEQ. Strict HEADER_POLICY -> PASS.
  - The HEAD definer-link duplicate `AddToRenderList` (0x008E5FB0 v 0x004C7AC0) is gone.
  - Catalog relabelled (0x008E5FB0 no longer reads `CThing::AddToRenderList`). Neither address had a descriptive line.
- **Holds:** research HOLDS lines 65 (F513-2) and 86 (F514-5) close.

## The coordinator's checks (all three units)
- **Claim and staleness:**
  - The claim is closed, and all 6 locks were released.
  - orig/ (12 files) equals HEAD, and each unit's head/payload.json equals a fresh recheck.py payload.
  - The three landed headers equal HEADERS.diff line for line.
- **Includer proof** (the AbilityButtons and GuildSeal headers are body changes): the 6 includers were compiled on HEAD before the
  headers landed and again after: 0x0064528A, 0x0064AE80, 0x0064B1AC, 0x0064DB2B, 0x00437800, 0x0064A639.
  - All six: RELOCATION_MATCH PASS both times, and objeq SYMS_EQUAL SECTIONS_EQUAL.
  - That also proves `FABLE_STATIC_ASSERT_AT` resolves in the repo tree (fable_definition_table.h uses it).
- **UNITS.tsv:** rewritten to `address / unit / kind` in the lander copies. 2 + 2 + 2 landed, 0 held.
- **T3 nf374** (0x004432B0, naming 0x00444ED0 in column 3): pulled before the lander, then closed by hand into
  `_hp23_gs_dtor/T3_CLOSED.tsv` once the tracker showed 0x004432B0 agree_pdb.
- **Tracker** against the post-NF516 base: exactly 5 moves, 0 new splits.
  - 0x008E5F00: agree_unverified -> agree_pdb.
  - 0x00441EE0: split_unknown -> agree_pdb.
  - 0x00442F00 and 0x00445390: standin -> agree_pdb.
  - 0x004432B0: split_fixable -> agree_pdb.
- **Re-witness** of the 6 rows plus the DeleteData rows 0x004439C0 / 0x004454E0 (RHP23-1): 8 RELOCATION_MATCH, and the control
  reproduces 3 of 3.
  - Two pairs are missing: each DeleteData row calls its drawer's `??1` through a local stand-in (`?Cleanup_00441ee0@T@@QAEXXZ`,
    `?Cleanup_00444ed0@T@@QAEXXZ`) that the table never recorded.
  - Both were added (R495-2, `_hp23_ab_dtor/R495_2_REWITNESS.tsv`), so 0x00441EE0 and 0x00444ED0 show split_fixable (31,966 ->
    31,964) until NF518 lands those DeleteData rows (HOLDS).
