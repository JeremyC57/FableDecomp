# runs/rsV (agent BEH21): 0x005299C0 CThingVillage::CThingVillage on the headers (PRIORITY beh21; **T3 nf374's port**, QUEUE line `nf374 0x005296B0`)
**Status: READY after rsG.** 4 RELOCATION_MATCH + 1 MATCH (5 rows), test PASS, strict headers + strict leaf, no RELOC_IDENTITY; pk_all 0 NEQ;
vtgate2 GATE2 OK x5 (??_7CThingGameObject 71 slots, ??_7CThingVillage 71 slots, ??_7CIntelligentPointer<CThing> 1 slot; VTG_EXTRA = rsG + rsV
SELF_SYMBOLS); land_check pre: claim-only FAIL, no-claim PASS. relabel.tsv: 0x005298E0 `_unattributed` / AssignTarget_005298e0 ->
CThingGameObject / SetThingStandingOn; 0x004C73B0 `_global` / DeleteArray_004c73b0 -> CThing / `operator delete` (the landed NParticleEngine operator delete rows' catalog form) (new_payload carries it; head/payload.json stays HEAD's).

| address | old self | new self | how |
|---|---|---|---|
| 0x005299C0 | ??0CThingVillage@@QAE@XZ | (same) | local models -> CThingVillage.h `_CTOR` + `_OVERRIDES` + `_CURRENTGRAPHIC`, CThingGameObject.h `_CTOR` + `_OVERRIDES`, CEngineGraphic.h `_CTOR`, CThing.h `_OPERATORDELETE`; base call binds ??0CThingPhysical@@QAE@K@Z (0x005296B0's self; was ??0CThing@@QAE@J@Z): TABLE_CHANGES replace. EQ 79 first try. |
| 0x005298C0 | ?ScalarDeletingDestructor@CThingGameObject@@QAEPAXI@Z (made-up) | ??_GCThingGameObject@@UAEPAXI@Z | the Option S thin row: `#include` of 0x005299C0's row (runs/rsV/src/ holds a grading copy; at landing the include resolves to the landed new source). Calls ??1CThingGameObject@@UAE@XZ 0x00838A00 (already bound) and ??3CThing@@KIXPAX@Z 0x004C73B0 (TABLE_CHANGES add; this run respells that self). Test prints its registered `VECDELDTOR_OK`. |
| 0x005298E0 | ?AssignTarget_005298e0@CClass_005298e0@@QAEXPAVCBaseObject@@@Z (made-up) | ?SetThingStandingOn@CThingGameObject@@UAEXPAVCThing@@@Z | Ego_r + FableWin; `PThingStandingOn = CIntelligentPointer<CThing>(thing)` (the same expression as 0x00838A40's reset); vftable slot 37 |
| 0x004C73B0 | ?DeleteArray_004c73b0@@YIXPAX@Z (made-up) | ??3CThing@@KIXPAX@Z | Ego_r + FableWin (protected static __fastcall) on CThing.h `_OPERATORDELETE`; `::operator delete[](p)` under /Os, EQ 8. Its HEAD test now calls the class member (it named the made-up function). Brought in so the thin row's new binding equals the self (advisor; the rsPC objection). The other 8 binders keep their made-up spellings (NAME_FIXES). |
| 0x00529A20 | ?ModifyHealth@CThingVillage@@QAEXHH@Z | ?ModifyHealth@CThingVillage@@UAEXM_N@Z | FableWin (one PDB set); empty `ret 8` override, slot 59. Test prints its registered `PASS_00529a20`. |

- BEH20's "+0x24 PThingStandingOn DIFF" was the missing CurrentGraphic zeroing (+0x24 = 0x005299E4 `xor eax,eax`), closed by `_CURRENTGRAPHIC`
  + CENGINEGRAPHIC_CTOR; the GameObject inline ctor needed no change.
- The ctor's object also emits ??_GCThingVillage (bytes EQ 0x00529A40, NOADDR: 0x00529A40's self is still made-up) calling
  ??1CThingVillage@@UAE@XZ. Its thin row and the ~CThingVillage respell 0x0083B390 are held (runs/held_rsVd, RULINGS_NEEDED 1).
- TABLE_CHANGES: the ??1CThingGameObject@@UAE@XZ -> 0x00838A00 binding is not listed: the table already holds that (symbol, target) pair
  (apply_table rejects it as a dup add).
- Headers (runs/rsV/HEADERS): CThing.h = HEAD + BEH20's `_OPERATORDELETE` block only (8 lines inside an #ifdef nothing defines; no
  `_NOTHINGS`, no fable_containers.h: those stay rsC's); CThingGameObject.h / CThingVillage.h = rsG's. hdrcheck2 logs/hdrcheck2.txt;
  includer proof logs/incproof.txt (with rsG).
- EXPECTED_MOVES (trksim after rsG, relabel and TABLE_CHANGES applied): 0x004C73B0 split_unknown -> split_fixable, 0x005296B0 split_fixable ->
  agree_pdb (nf374's subject), 0x005298C0 / 0x00529A20 agree_unverified -> agree_pdb, 0x005298E0 standin -> agree_pdb.
- NOTE for rsPC (BEH20): its EXPECTED_MOVES line `004c73b0 split_unknown split_fixable` goes stale once rsV lands (this run makes that move);
  re-measure rsPC at its landing with rsC. Its TABLE_CHANGES (2 replaces) still apply after rsG + rsV (apply_table on a copy: 0 misses).
- Landing takes runs/rsV/HEADERS (and rsG's runs/rsG/HEADERS), NOT $A/HEADERS, which still carries rsC's `_NOTHINGS` and fable_containers.h.
- Checks also run: NF532-4 identity (no new self symbol is bound at any other address or is another landed row's leaf; only
  ?OnCreate@CThingGameObject@@MAE_NXZ was already bound, at 0x00838A40 itself: symeq not needed); no landed row includes any re-landed
  source. ppcheck not run: no Alloc row (BEH15 / 18 / 19 / 20 precedent for ports). Relocation-symbol check: vland's (no RELOC_IDENTITY);
  the two WARNs on 0x005298C0 are naming notices (0x004C73B0's catalog label, which the relabel fixes, and STANDIN_LEAF).
