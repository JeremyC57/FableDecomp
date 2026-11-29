# NF510 landing (2026-11-29): 0x013CAA28's last three g_pDriveManager binders (P5), the CLoadingMemoryFailureHandler ctor (C3), the vorbisfile vorbis_ftoi (F3V)

The hand-back is in `pending/2026-11-29_nf510_handback/`. Rulings R510-1..6 are in BRIEF_NF_BATCH.md. `_nf510_c3/` and `_nf510_f3v/` are
the same landing, and their READMEs hold their own checks. 9 rows in all, 0 held; agree_pdb stays 31,902.

## P5 (this batch, 3 rows, one unit)
- **Rows:** 0x00407040, 0x004A05C0 and 0x004A2D70 now read the datum through
  `CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass`, in P4's form.
  - 0x00407040's partial Leaf is completed.
  - 0x004A05C0's test links the row object, so its edited test lands with it (R490-3).
- **Table:** `?g_pDriveManager@@3UCDriveManagerPointer@@A` is deleted. All three binders landed (held 0), so R510-4's condition holds.
- **datum_witnesses:** 3 lines. Each hash was recomputed with `row_sha1` on the landed file and equals NF510's.
- **Tracker:** 0x013CAA28 narrows 3 -> 2 spellings and stays split_fixable (R510-3). `?g_DriveManager@@3V...` is still bound by
  0x009A60D0 and 0x0049E740 (F510-1, NF511 item 1).

## The coordinator's checks (all three batches)
- **Claim and staleness:** NF510's claim was closed first. orig/ (rows and tests) and head/payload.json equal HEAD for all 9 rows.
- **Lander results:**
  - P5: landed 3, held 0.
  - C3: landed 3, `s_members` 2 (strict leaf: 0x009D5EB0 `??0`, 0x009D8140 `??_G`).
  - F3V: landed 3, `s_members` 1 (0x00C89BE0 `_vorbis_ftoi@8`, MATCH).
  - Multi-target stays 21 in all three runs.
- **pk_all `--leaf`** on all 9 lander objects: each `# leaf` line names the row's self (the static `_vorbis_ftoi@8` included). 0 NEQ.
- **s_unit_check** (the extern "C" block read landed in 0e4ec501ec, with five planted cases): expected 244 (243 plus F3V's new owner),
  measured 244 checked, 0 failed, 0 unchecked (`_nf510_c3/s_unit_check.log`).
- **Tracker** against the dump after HP16: exactly 1 move, 0x00C89BE0 split_unknown -> agree_descriptive. agree_pdb 31,902.
- **Greps:** `g_pDriveManager@@3UCDriveManagerPointer` has 0 hits in rebuild/oracles and rebuild/src. `_FtoL@8` appears only in
  "was" notes. The reloc_bindings count of CRetailArray is 2 -> 2 (R510-6).
- **Re-witness** of the 9 rows: 8 RELOCATION_MATCH and 1 MATCH; 0 missing pairs; the control reproduces 11 of 11.
- **F510-2 (overlay on the HEAD side):** no revert is needed.
  - Fresh HEAD compiles of NF509 OS1's 0x00B751F0 and 0x00B7F3B0, with the overlay unset, are SYMS_EQUAL / SECTIONS_EQUAL to the
    lander's objects.
  - C3 regrades D8S's 0x009D8140 against the true HEAD.
