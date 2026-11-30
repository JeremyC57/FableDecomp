# NF518 landing (2026-11-30): the AbilityButtons / GuildSeal DeleteData and Reset rows, the two std list self respells, 0x0043E420 as an Option S thin row

The hand-back is in `pending/2026-11-30_nf518_handback/`, and rulings R518-1 / R518-2 are in BRIEF_NF_BATCH.md.
- `_b1/`, `_b2/` and `_c1/` are the same landing.
- 8 rows, 0 held. agree_pdb 31,976 -> 31,982; agree_std +1.

## A1 (this batch): 4 rows, one unit each, in NF517 J1's form with HP23's preambles
- **The rows:**
  - 0x004439C0 `@OnDie@4` -> `DeleteData<CDrawAbilityButtons>`;
  - 0x004454E0 `@OnDie@4` -> `DeleteData<CDrawGuildSeal>`;
  - 0x00444980 -> `Reset<CDrawAbilityButtons>`;
  - 0x00445520 -> `Reset<CDrawGuildSeal>`.
- **Form:** the DeleteData rows call the landed `??1` (0x00441EE0 / 0x00444ED0) through the shared headers, with the `_PASS23` and
  `_IMPLICIT_DTOR` opt-ins. All four names are in Ego_r and FableWin.
- **GuildSeal's `~deque`:** RHP23-2's row-local declaration. Without it, the shared body reads NEQ 154 v 150 at 0x004432B0. llvm-nm on the
  landed 0x004454E0 object shows the name as U only.
- **Table:**
  - 2 replaces (the `Destroy_*` lines);
  - the two `Cleanup_` R495-2 hand lines are deleted (re-derived GONE);
  - HAND_TABLE_CHANGES.tsv adds `??_ECEnginePrimitiveHandle@@UAEPAXI@Z -> 0x0041C500`. The landed 0x004439C0 object's
    `??_7CEnginePrimitiveHandle@@6B@` slot 0 DIR32 is `??_E`, and retail 0x0122F598 slot 0 is 0x0041C500. 0x0041C500 stays agree_pdb
    (expected: its self is `??_G` and its RTTI name `??_E`).
- **Relabels:** 0x004439C0 and 0x004454E0 relabel to `CCountedPointer<NPlayerGui::CDraw{AbilityButtons,GuildSeal}>::DeleteData`.
- **NF518's gates:**
  - vland HEAD = new RELOCATION_MATCH 4/4; strict PASS on both sides; leaf raw-equal 4/4; `.drectve` equal; pk_all `--leaf` 0 NEQ.
  - Definers: the FAIL is exactly the gained pick-any EQ `??_7` / `??_G` copies, which R514-1 allows.
  - Definer link: 3 -> 2 duplicates (`@OnDie@4` goes); the plant adds +4.

## The coordinator's checks (all four batches)
- **Staleness:** orig/ (16 files) equals HEAD, and each head/payload.json equals a fresh recheck.py payload. No T3 line names any row.
- **UNITS.tsv:** A1, B1 and B2 came with two columns; the land copies add the `kind` column (`-`).
- **Lander:**
  - The first run landed A1 only. B1, B2 and C1 held on "open claim": their addresses were in the NF518 claim line, A1's were not.
  - After the claim was set to done, 1 + 1 + 2 landed, 0 held. Multi-target lines: 21 -> 21.
- **Old spellings:** 0 code hits for `Cleanup_00441ee0`, `Cleanup_00444ed0`, `CCountedPointer_004439c0`, `CCountedPointer_004454e0`,
  `std_list_allocate_sentinel_0x34` and the `Destroy_` names.
- **s_unit_check:** 246 checked, 0 failed. Owner 0x00438230 with member 0x0043E420 is OK. The 2 UNCHK rows are the CEngineWaterRenderer
  pair, which needs `--objdir`.
- **Tracker** against the post-HP24 base (31,976), with the relabels and hand lines applied first: exactly 7 moves, 0 new splits, as
  stated.
  - Into agree_pdb: 0x00441EE0, 0x00444980, 0x00444ED0 and 0x00445520 (from split_fixable); 0x004439C0 and 0x004454E0 (from
    split_unknown).
  - 0x00655B4E: split_unknown -> agree_std.
  - 0x00440770 stays split_unknown with 4 spellings (R518-2).
- **Re-witness** of the 8 rows plus binders 0x00440EC0, 0x004422F0, 0x006541D1, 0x00443140, 0x00646567 and 0x0064DA8A: 0 missing pairs.
  - The control reproduces 19 of 21 lines. The other 2 are vftable slot 0 bindings, which a leaf-only read cannot see (verified with
    llvm-objdump): 0x004439C0's `??_E` -> 0x0041C500, and 0x0064DA8A's ClearPrimitivesIfNecessary -> 0x00646567.
