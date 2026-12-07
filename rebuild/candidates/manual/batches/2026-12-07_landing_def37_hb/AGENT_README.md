# runs/hb (DEF37 scope 3, R36-1 / T3 nf303 entry 65): the two binders of the NHeroInformationScreens::CBase ctor -- READY pending R37-1 / R37-2; land with `--release-t3 nf303`

| row | self (unchanged) | grade |
|---|---|---|
| 0x004E7CC3 CTCInventoryClothing ctor (120 B) | `??0CTCInventoryClothing@@QAE@AAVCThing@@@Z` | RELOCATION_MATCH PASS non-strict and strict leaf; strict headers HEADER_POLICY (row-local class, as at HEAD) |
| 0x00606D20 CTCInventoryMap ctor (597 B) | `??0CTCInventoryMap@@QAE@AAVCThing@@@Z` | as above |

- Port: the secondary base at +0x130 is `NHeroInformationScreens::CBase` from engine/NHeroInformationScreens_CBase.h
  (`ORIGINAL_MEMBERS_PASS22`, unchanged) instead of the made-up `CInventoryListenerBase` / `CInventoryMapListener`; each row-local class
  declares its CBase overrides in their Ego_r + FableWin spellings (Clothing: GetScreenName / GetPlayerMode / GetScreenType; Map: the same +
  IsInventoryScreen). The ctor now calls `??0CBase@NHeroInformationScreens@@QAE@XZ` and emits the secondary vftable under its retail name
  (Ego_d PUB32; already bound: Clothing witness 0x005B7049, Map witness 0x00606F80). Both Leaf lines are now the full self spelling (strict leaf).
- Gates: leaf instruction counts equal retail (31, 116); pk_all 0 NEQ (3 / 5 NOADDR); ppcheck same x2; relsym: 1 UNDEF
  `?v00@CTCInventoryMap@@UAEXXZ`, the HEAD row-local primary stand-in virtual (unchanged). vtmi: Clothing secondary 0x01243558 4/4 OK;
  Map secondary 0x01257A84 3/4 OK, slot 0 0x005FAF10 BAD only because its self is the stand-in `?vfunc_0@CTCInventoryMap@@UAE?AVCWideString@@XZ`
  (NAME_FIXES, R37-1). The primary tables (`??_7..@@6BCTCInventoryBase@@@`, one row-local slot, RETAIL_LONGER) are the HEAD source text,
  unchanged: T3 nf308 / HELD.tsv.
- TABLE_CHANGES: deletes `??0CInventoryListenerBase@@QAE@XZ` / `??_7CTCInventoryClothing@@6BCInventoryListenerBase@@@` (witness 0x004E7CC3)
  and `??0CInventoryMapListener@@QAE@XZ` / `??_7CTCInventoryMap@@6BCInventoryMapListener@@@` (witness 0x00606D20). No add: the PDB spellings
  are bound already.
- T3_PULL.tsv: both nf303 lines (each the address's only reservation; the nf308 / nf480 mentions are in the reason column).
- EXPECTED_MOVES: 0x0066E734, 0x01243558, 0x01257A84 split_fixable -> agree_pdb.
