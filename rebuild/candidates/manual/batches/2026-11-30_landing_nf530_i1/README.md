# NF530 landing (2026-11-30): four CParentDefClassBase / CIVCountedPointeeBase slot selves (I1) and 0x00458C66 (I3)

The hand-back is in `pending/2026-11-30_nf530_handback/`, and rulings NF530-1..7 are in BRIEF_NF_BATCH.md. `../2026-11-30_landing_nf530_i3/`
is the same landing.
- **Result:** 5 rows. agree_pdb 32,108 -> 32,113. Landed with `land_all.sh`.

## The rows
- **I1:**
  - 0x0042D930 `?Delete@CIVCountedPointeeBase@@UBEXXZ` (FableWin only).
    - The identity is checked: CIVCountedPointeeBase's own vftable 0x012354D0 points at 0x0042D930 in slot 1, the Delete slot.
    - 364 derived vftables inherit it.
  - 0x004303E0 `GetPSubDefInfoMap`.
  - 0x009AD4A0 / 0x009AD510 `GetPSubDefInfo` (const / non-const), on CParentDefClassBase's typed-members mode.
  - HAND: 4 slot adds witnessed by 0x00456851, plus 1 rewitness. The slot reader on fresh 0x009B0170 binds
    `?LowerBound@CSubDefInfoMap@@QAEPAUCSubDefPair@@PBK@Z` -> 0x009B20D0.
  - TABLE: 1 replace (at 0x009B2130) and 1 add (at 0x009B20D0) of `CVectorMap<...>::LowerBound` spellings.
    - Neither is in a PDB set, so both are registered in descriptive_names.tsv with their pk-EQ basis (NF530-7).
    - 0x009B2130 goes to agree_descriptive, not to the agree_std that `is_std` would have given it (GOTCHA).
- **I3:** 0x00458C66 `??1CMeleeCombatAbilityDef@@UAE@XZ` (Ego_r).
  - Its callee becomes the STLport `_Rb_tree` dtor spelling, whose copy reads pk EQ (23 bytes) at 0x00451763 (NF530-1).
  - New test in `tests/` (the HEAD test called the stand-in).

## Checks
- **land_all.sh:** pre OK; land 4 + 1, 0 held; multi-target 21 -> 21; HAND 4 adds + 1 rewitness, misses 0.
- **Tracker:** against NF528's post rec dump. Exactly 6 moves, giving agree_pdb 32,113:
  - 4 rtti_identified -> agree_pdb;
  - 0x009B2130 split_unknown -> agree_descriptive;
  - 0x00458C66 split_fixable -> agree_pdb.
- **pk:** 0 NEQ.
- **Re-witness:** I1 6 rows, 0 missing, control 13 of 13 (7 through a slot). I3 control 1 of 1.
