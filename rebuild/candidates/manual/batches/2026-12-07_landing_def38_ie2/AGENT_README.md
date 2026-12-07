# runs/ie2 (DEF38 scope 4): 0x0057832D CTCInventoryExperience ctor -- the four maps typed, CBase slot 0 named -- READY after runs/mt (R37-2 narrow)

| row | self (unchanged) | form | grade |
|---|---|---|---|
| 0x0057832D (322 B) | `??0CTCInventoryExperience@@QAE@AAVCThing@@@Z` | narrow port (R37-2): the row-local class models stay | strict leaf RELOCATION_MATCH PASS; strict headers HEADER_POLICY with the same warnings as HEAD; non-strict RM PASS |

- **Maps:** TutorialSoundHandles / UndoableStatBuys / UndoableAbilityBuys / UpgradableStats become their Ego_r.pdb STLport map types, each
  constructor an explicit-specialization declaration (no COMDAT in this object; the selves are runs/mt's rows); the made-up CTutorialSoundMap /
  CStatUndoMap / CAbilityUndoMap / CStatComponentMap types and the row-local `class CCharString` are gone (fable_string.h's CCharString;
  SExpSpendUndo is named only: the map ctors are declarations). The leaf is byte-identical; only the four relocation names change
  (x/ie2 compare, evidence/LEAF_RELOCS.txt).
- **CBase slot 0:** the row-local CBase model declares `GetScreenName() const` (slot 0, pure in NHeroInformationScreens_CBase.h) and the
  class overrides it, so the CBase-at-+0x130 vftable 0x0124F108 slot 0 is `?GetScreenName@CTCInventoryExperience@@UBE?AVCWideString@@XZ`, the
  Ego_r + FableWin self of 0x0056EEF6 (vtmi: the slot-0 line was BAD with the made-up thunk `?v00@CTCInventoryExperience@@WBDA@AEXXZ`
  and now resolves; the table still reads BAD at table level, as at HEAD, because the row-local CBase model declares 1 slot where retail's
  table has 4 (RETAIL_LONGER): the full CBase port is the R37-2 debt). pk_all: the thunk copy is gone, nothing gained. The primary
  table's slot 0 (`?v00@CTCInventoryExperience@@UAEXXZ` v the ??_E 0x0057A28B) is unchanged HEAD debt (the primary-base port, as nf308).
- **TABLE_CHANGES.tsv:** deletes the four made-up member-type ctor lines (witness 0057832d) and adds the four map spellings at their targets
  (witness 0057832d): each equals that target's self after runs/mt, so **land after runs/mt**.
- **EXPECTED_MOVES** (measured with runs/mt applied first): the four map ctors split_fixable -> agree_pdb.
- The list member stays the row-local CAnimatorList (its ctor 0x005792BF HELD).
