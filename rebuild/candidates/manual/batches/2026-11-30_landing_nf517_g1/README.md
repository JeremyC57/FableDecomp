# NF517 landing (2026-11-30): 0x008C74F0's GetTrollBattle copy (route b) and its Option S letters, the CDraw2DText ctor, the 2DText / QuickAccessIcons DeleteData and Reset rows

The hand-back is in `pending/2026-11-30_nf517_handback/`, and ruling R517-1 is in BRIEF_NF_BATCH.md.
- `_k1/` and `_j1/` are the same landing.
- 6 rows, 0 held. agree_pdb 31,964 -> 31,973.
- RHP18-4's hold on 0x008C74F0 is lifted: its copy now reads EQ.

## G1 (this batch): 0x008C74F0 + its thin row 0x008C7D30, one Option S unit
- **The copy (R516-1, route b):** the copy and its manager call move onto engine/CDefPointer.h's `CDefPointer<CDefClassBase>` and
  `CDefinitionManager::GetPDefFromGlobalIndex`, in 0x008C78F0's landed converting-copy form.
- **Gate:** pk_all `--leaf` on both landed objects. The leaf-referenced `?GetTrollBattle@CDefLookup@@...` copy reads EQ 182 v 182 at
  0x008C78F0 (`strong`), with 0 NEQ in either object.
- **The letters:** NF515's E3_hold letters, unchanged. The vftable slots now bind MAE OnAnimationLoaded (slot 68), MAE
  InitialiseActionMovement (slot 61) and MBE GetActionStartRunningTimeSeconds (slot 64).
- **s_unit_check:** owner 0x008C74F0, member 0x008C7D30 (implicit), OK. The run had 245 checked and 0 failed. Its 2 UNCHK rows are the
  CEngineWaterRenderer pair, which needs `--objdir` and is not NF517's.
- **Table:** 3 deletes (the UAE / UBE witness-0x008C74F0 lines, re-derived GONE).
  - HAND_TABLE_CHANGES.tsv adds the MBE pair `-> 0x006923A0` (R495-2, the R515 vftable form; retail 0x0128154C slot 64).
  - The two MAE pairs were already recorded.
- **R517-1 (debt):** 0x008C74F0 gains one strict `SHARED_HEADER_AVAILABLE CDefinitionManager` line: the row-local declaration
  0x008C78F0 already carries. Strict HEADER_POLICY holds on both sides, and name_gate stays at 35. It is booked in DEBT_BY_CLASS and
  retires with the GetSubDef family respell (F517-1).

## The coordinator's checks (all three batches)
- **Claim and staleness:**
  - The claim is closed, and all locks were released.
  - orig/ (12 files) equals HEAD, and each head/payload.json equals a fresh recheck.py payload. rebuild/include has no diff.
  - T3: nf303 line 943 (0x008C78F0) and nf295 line 366 (0x0064CC65) name no NF517 row, so neither held a row. The queue is unchanged.
- **Lander:** 2 + 1 + 3 landed, 0 held. Multi-target lines: 21 -> 21.
- **Old spellings:** 0 code hits for the three UAE / UBE names, `Destroy_00444d70`, `Destroy_00443890`, `CCountedPointer_00443890`
  and `CCountedPointer_00444d70`.
- **Tracker** against the post-HP23 base (31,964): exactly 9 moves, 0 new splits.
  - Into agree_pdb: 0x00443890 (from split_unknown), 0x0125A5D0 (from agree_std), and 0x00444750, 0x00444D70, 0x00445120,
    0x00646567, 0x0064DA8A, 0x006923A0 and 0x00856240 (from split_fixable).
- **Re-witness** of the 6 rows: 0 missing pairs.
  - The control reproduces 6 of 8 lines. The other 2 are vftable bindings, which a leaf-only read cannot see (verified with
    llvm-objdump `.rdata` DIR32):
    - 0x008C74F0 slot 64 -> 0x006923A0;
    - 0x0064DA8A slot 0 -> 0x00646567.
