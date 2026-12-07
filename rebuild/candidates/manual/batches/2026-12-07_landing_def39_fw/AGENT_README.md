# runs/fw (DEF39 scope 1, F38-2): the outside binders of 0x005BC66F / 0x005BF4ED / 0x005BFB01 -- READY

Six rows, all full ports onto the shared headers (strict headers + strict leaf RELOCATION_MATCH PASS; at HEAD five failed strict headers,
HEADER_POLICY, and 0x005CBDFA strict leaf). No narrow port.

| row | old self | new self | binders changed |
|---|---|---|---|
| 0x005FD0B0 CTCInventoryMap::ProcessButtonBReleased (54) | `?ProcessButtonBReleased@CTCInventoryMap@@UAEXXZ` (PDB, unchanged) | same | base: `?ProcessButtonBReleased@CTCInventoryBase_Retail@@QAEXXZ` -> PDB `...@CTCInventoryBase@NInventory@@UAEXXZ` |
| 0x0061B5F0 CTCInventoryQuests::ProcessButtonBReleased (26) | `?CTCInventoryQuests_ProcessButtonBReleased@@YIXPAVCTCInventoryQuests@@@Z` | `?ProcessButtonBReleased@CTCInventoryQuests@@UAEXXZ` (Ego_r + FableWin) | base: made-up `?CTCInventoryQuests_HelperB@@...` -> PDB |
| 0x00576C39 CTCInventoryExperience::ProcessButtonBReleased (22) | `@ProcessButtonBReleased@4` | `?ProcessButtonBReleased@CTCInventoryExperience@@UAEXXZ` (Ego_r + FableWin) | `@Tail_005bc66f@4` -> PDB base; `@Helper_00576c0b@4` -> `?ProcessExperienceActionAssign@CTCInventoryExperience@@QAEXXZ` (the target's self) |
| 0x005C2E82 CTCInventoryWeapons slot 83 (89) | `?vfunc_83@CTCInventoryWeapons@@QAEXPAVCThing@@@Z` | `?OnItemReturnedToInventory@CTCInventoryWeapons@@MAEXAAVCThing@@@Z` (Ego_r + FableWin) | `?vfunc_83@CTCInventoryBase_Retail@@...` -> PDB base; made-up `?IsThing@CTCInventoryWeapons@@SI_N...PAUCIntelligentPointer@@@Z` -> operator==<CThing> (below) |
| 0x005C99FD CTCInventoryWeapons::ConfiscateItems (152) | `?ConfiscateItems@CTCInventoryWeapons@@QAEXABUCItemVector@@@Z` | `?ConfiscateItems@CTCInventoryWeapons@@MAEXABV?$vector@VCItem@NInventory@@...@Z` (Ego_r + FableWin) | `?ConfiscateItems@CTCInventoryBase_Retail@@QAEXABUCItemVector@@@Z` -> PDB base |
| 0x005CBDFA (21) | `@Is_94b330@8` (extern "C" stand-in; catalog label CVillageTaskCarryCrate::IsCreatureAssignedToTask, propagated) | `??$?8VCThing@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThing@@@@@Z` (FableWin.pdb, one PDB) | none |

0x005CBDFA's name: FableWin.pdb `operator==<CThing>(const CBaseObject*, const CIntelligentPointer<CThing>&)` (0x02064A20). Evidence: the body
(ecx = the raw item, edx = the pointer, GetPItem, `sete`) is byte-identical to the landed operator==<CThingPlayerCreature> 0x00933250 (FableWin,
the same header opt-in `_EQUAL_RAW_ITEM_FIRST_BODY`); retail's previous function 0x005CBDD2 is its `!=` twin, landed as FableWin
`??$?9VCThing@@@@YI_NPBVCBaseObject@@...`; both callers pass a CThing and a CIntelligentPointer<CThing> member (0x005C2E82; 0x0095EF80, whose
landed object already emits this exact symbol at the call to 0x005CBDFA: evidence/WITNESS_0095ef80.txt). One PDB: used as proven, no
descriptive line.

- **Headers (HEADERS/ + four .diff):** add-only opt-ins, declarations only, no layout change: CTCInventoryQuests.h
  `FABLE_RETAIL_CTCINVENTORYQUESTS_PROCESSBUTTONBRELEASED` (the override + DeactivateSelectedTestQuest), CTCInventoryExperience.h
  `FABLE_RETAIL_CTCINVENTORYEXPERIENCE_PROCESSBUTTONBRELEASED`, CTCInventoryMap.h `FABLE_RETAIL_CTCINVENTORYMAP_PROCESSBUTTONBRELEASED`,
  CTCInventoryWeapons.h `FABLE_RETAIL_CTCINVENTORYWEAPONS_ONITEMRETURNED` / `_CONFISCATEITEMS` (both protected, as both PDBs). Every vtable slot
  cited was read from retail (slot 59 of 0x012585B4 / 0x0124F11C / 0x01257A9C, slots 83 / 85 of 0x01253FF4). None of the four headers is in
  BRIEF_BEH47's set. hdrcheck2 (evidence/HDRCHECK2.txt): default and every pre-existing macro `=same`; the four new macros DIFF (new);
  CTCInventoryWeapons.h shows `(cpp-err)` on both sides for every macro (pre-existing, unchanged). Preprocess compare of the 240 landed
  includers (direct + through CTCInventoryClothing.h, evidence/INCLUDERS.txt): same x240. The overlay bases equal the repo's headers.
- **TABLE_CHANGES.tsv:** 7 deletes (the old stand-in / made-up binders, all witnessed by rows of this run) and 2 adds (the new
  ProcessExperienceActionAssign and operator==<CThing> pairs; the base-slot pairs already exist under witness 0x005F3BCF).
- No HAND_TABLE_CHANGES: the landed 0x0095EF80 object also emits the operator==<CThing> relocation (evidence/WITNESS_0095ef80.txt), but the table
  keeps one line per (symbol, target) and apply_table refuses a duplicate pair, so this run's 0x005C2E82 line is the only one.
- **relabel.tsv** (headerless): 0x005CBDFA -> `_global operator==<CThing>` (as 0x00933250 / 0x005CBDD2), 0x005C2E82 -> `CTCInventoryWeapons
  OnItemReturnedToInventory`.
- **Tests:** 0x0061B5F0's test declared the old free stand-in; rewritten as a standalone behaviour mirror (registered `PROCESSB_OK` kept). The
  others are standalone mirrors, unchanged.
- **Gates:** relsym 6 objects, 0 problems, no vftable emitted; pk_all: no NEQ; 0x005C99FD gains three NOADDR pick-any copies (the inline
  `CIntelligentPointer<CThing>::operator->` / `Get` and `CThing::GetDefGlobalIndex` COMDATs, no retail address; HEAD had one NOADDR);
  ppcheck same x7; land_check pre PASS after the claim check (rerun after the HAND file was dropped). apply_table --dry: 7 deletes + 2 adds, 0 misses.
- **EXPECTED_MOVES (trkrun, 9; remeasured without the hand line: evidence/TRACKER_MOVES_fw_qa_nohand.txt):** 0x005BC66F / 0x005BF4ED / 0x005BFB01 / 0x00576C0B split_fixable -> agree_pdb; 0x0061B5F0 / 0x00576C39 /
  0x005C2E82 / 0x005C99FD agree_unverified -> agree_pdb; 0x005CBDFA split_unknown -> agree_pdb.
