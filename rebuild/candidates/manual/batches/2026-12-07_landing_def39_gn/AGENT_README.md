# runs/gn (DEF39 scope 1, landing def38's skipped respell): 0x005BFA44 GetAllNonEmptyInventoryItems -- READY (narrow, R37-2 form)

- Self: `?GetAllNonEmptyInventoryItems@CTCInventoryBase_Retail@@QAEXAAUCItemVector@@_N@Z` -> the Ego_r.pdb + FableWin.pdb private const
  `?GetAllNonEmptyInventoryItems@CTCInventoryBase@NInventory@@ABEXAAV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@_N@Z`,
  the spelling the landed OnSerialise 0x005BFD5E already emits (landing def38 skipped that derived add as a second spelling).
- Narrow: row-local `NInventory::CTCInventoryBase` (Categories +0x20 only) instead of the shared header, so the 0x005BF97D binder keeps its
  row-local `CCategory_Retail` spelling (that target's self is itself a stand-in; typing the call would give it a third spelling). Class,
  namespace, access, const and parameter type only; the parameter is the PDB `std::vector<NInventory::CItem>&` (fable_containers.h), passed to
  the callee through the row-local CItemVector, as the landed 0x005BFB01 does. Strict headers + strict leaf RELOCATION_MATCH PASS (HEAD failed
  strict leaf only, LEAF_MISMATCH): it fails strict headers in no way.
- **HAND_TABLE_CHANGES.tsv:** the skipped 0x005BFD5E add (= the new self). **relabel.tsv:** `NInventory::CTCInventoryBase GetAllNonEmptyInventoryItems`.
- Gates: relsym 0 problems; pk_all nothing gained; ppcheck same; land_check pre PASS after the claim check.
- **EXPECTED_MOVES:** split_unknown -> split_fixable. The remaining outside binders are 0x005BFA8E ConfiscateAllItems (its own self is the stand-in
  `?ConfiscateAllItems@CTCInventoryBase_Retail@@QAEXXZ`, PDB `?ConfiscateAllItems@CTCInventoryBase@NInventory@@QAEXXZ`; its ~CItemVector binder
  0x005C1E30 is a stand-in too) and 0x005BFB96 Copy (DEF38 NAME_FIXES). Both need ports of their own (HELD.tsv).
