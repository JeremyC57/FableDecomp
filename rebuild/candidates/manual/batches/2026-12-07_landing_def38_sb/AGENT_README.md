# runs/sb (DEF38 scope 1, R37-1): seven NInventory::CTCInventoryBase slot owners respelt -- READY (`--release-t3 nf378`; R38-1)

| row | old self | new self (PDB) | form | grade |
|---|---|---|---|---|
| 0x0057A230 OnItemDeselected (35) | `?OnItemDeselected@CTCInventoryBase@@QAEXHH@Z` | `?OnItemDeselected@CTCInventoryBase@NInventory@@UAEXJAA_N@Z` (Ego_r + FableWin) | port onto NInventory_CTCInventoryBase.h `_VTABLE` | strict MATCH PASS |
| 0x004E7D43 ProcessTradeAction (68) | `?ProcessTradeAction@CTCInventoryBase@@QAEXXZ` | `?ProcessTradeAction@CTCInventoryBase@NInventory@@UAEXXZ` (FableWin, one PDB) | port, same header | strict MATCH PASS |
| 0x004E7D4D (76) | `?GetEmptyItemText@CTCInventoryBase_Retail@@QAE?AVCWideString@@J@Z` (made up) | `?GetCategoryNameFromAssociation@CTCInventoryBase@NInventory@@UBE?AVCWideString@@PAVCThing@@@Z` (Ego_r + FableWin) | port, same header + fable_string.h NULLSTRING | strict RM PASS |
| 0x005BC66F ProcessButtonBReleased (59) | `?CTCInventoryBase_ProcessButtonBReleased@@YIXPAUCTCInventoryBase@@@Z` (free stand-in) | `?ProcessButtonBReleased@CTCInventoryBase@NInventory@@UAEXXZ` (Ego_r + FableWin) | port, same header (slots 32 / 46 called through it) | strict MATCH PASS |
| 0x005BFB01 ConfiscateItems (85) | `...@@MAEXAAUCItemVector@@@Z` (Leaf pinned the prefix) | `?ConfiscateItems@CTCInventoryBase@NInventory@@MAEXABV?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@@Z` | narrow: the PDB const vector& parameter (fable_containers.h), read through the row-local CItemVector | strict RM PASS (HEAD failed only strict leaf) |
| 0x005BDC77 GetInventoryGuildValidity (49) | `?GetInventoryGuildValidity@CTCInventoryBase_Retail@@QAE_NXZ` | `?GetInventoryGuildValidity@CTCInventoryBase@NInventory@@UAE_NXZ` (Ego_r + FableWin) | narrow port (R37-2), T3 nf378 | strict leaf RM PASS; strict headers the same 3 warnings as HEAD |
| 0x005BF4ED OnItemReturnedToInventory (83) | `?OnItemReturnedToInventory@CTCInventoryBase_Retail@@UAEXAAVCThing@@@Z` | `?OnItemReturnedToInventory@CTCInventoryBase@NInventory@@MAEXAAVCThing@@@Z` (Ego_r + FableWin) | narrow port (R37-2): class, namespace, access | strict leaf RM PASS; strict headers the same warning as HEAD |

- Narrow ports keep every callee binder spelling (0x005C0D9D GetPFirstLeafThing, 0x005BF414 UpdateItemStatsForThing through a bodiless
  CTCInventoryBase_Retail declaration, 0x005C2013 / 0x005C2996 vector<CItem> reserve / push_back): those targets' selves are stand-ins, so
  typing the calls would give them second spellings (HELD.tsv lists them). 0x005BDC77: CTCBase declares its virtual dtor (Ego_r + FableWin
  `??1CTCBase@@UAE@XZ`, declaration only) so the vfptr sits at +0 and pBuildingThing stays +0xB8.
- **relabel.tsv** (headerless): 0x005BDC77 -> `NInventory::CTCInventoryBase GetInventoryGuildValidity`, 0x004E7D4D -> `NInventory::CTCInventoryBase
  GetCategoryNameFromAssociation` (the grade shows a STANDIN_LEAF note on 0x004E7D4D until the relabel). Apply after pre.
- **T3_PULL.tsv:** nf378's 0x005BDC77 line (its self respell is done; the full header port is R37-2 debt, R38-1). Land with `--release-t3 nf378`.
- Every new self is the slot symbol the landed ctor 0x005F3BCF's vftable emits (evidence/SLOT_SPELLINGS.txt: EQUAL x7). HAND_TABLE_CHANGES.tsv:
  seven optional `add` lines (= self, witness 005f3bcf).
- **Gates:** relsym 7 objects, 0 problems; pk_all new = HEAD for every row (0x005BF4ED's 2 NEQ are HEAD's too, nothing gained); ppcheck same x7;
  land_check pre PASS after the claim check (NOTE: nf378 released by this run).
- **EXPECTED_MOVES:** 0x004E7D43 / 0x0057A230 agree_unverified -> agree_pdb; 0x004E7D4D / 0x005BDC77 standin -> agree_pdb; 0x005BC66F /
  0x005BF4ED / 0x005BFB01 split_unknown -> split_fixable (outside stand-in binder lines remain: witnesses 0x005FD0B0 / 0x0061B5F0 / 0x00576C39,
  0x005C2E82, 0x005C99FD; their respell is separate, HELD.tsv).
