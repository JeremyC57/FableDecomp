# runs/sm (DEF38 scope 1, R37-1): 0x005FAF10 CTCInventoryMap::GetScreenName -- READY

| row | old self | new self (PDB) | form | grade |
|---|---|---|---|---|
| 0x005FAF10 (secondary vftable 0x01257A84 slot 0) | `?vfunc_0@CTCInventoryMap@@UAE?AVCWideString@@XZ` | `?GetScreenName@CTCInventoryMap@@UBE?AVCWideString@@XZ` (Ego_r + FableWin) | in-place rename: name + `const` only | strict leaf RM PASS; strict headers HEADER_POLICY, the same 3 warnings as HEAD |

- The override of NHeroInformationScreens::CBase's pure slot 0 (NHeroInformationScreens_CBase.h). The row-local CBase / CTCInventoryMap
  declare `GetScreenName() const`; the body is unchanged (PDef copied from a const `this`).
- **relabel.tsv** (headerless): `005faf10 CTCInventoryMap GetScreenName` (the catalog name was the stand-in vfunc_0). Apply after pre.
- The new self is the slot symbol the landed ctor 0x00606D20 emits (evidence/SLOT_SPELLINGS.txt: EQUAL). HAND_TABLE_CHANGES.tsv: one
  `add` line (= self, witness 00606d20, the derived add skipped at landing def37_hb); optional.
- **Gates:** relsym 0 problems; pk_all new = HEAD (5 NOADDR); ppcheck same; land_check pre PASS after the claim check.
- **EXPECTED_MOVES:** 0x005FAF10 agree_unverified -> agree_pdb.
