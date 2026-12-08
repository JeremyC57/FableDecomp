# BEH69 run uBB (land_scripted; after uBN): 0x00668B80 ported + respelt, and its binder 0x0094BCA0 ported off the made-up N_00668b60 class
| row | old | new | sources | form |
|---|---|---|---|---|
| 0x00668B80 | Leaf `??4CIntelligentPointer@@QAEAAV0@AAV0@@Z` (local non-template class; no self_symbols line) | ??4?$CIntelligentPointer@VCThingCreatureBase@@@@QAEAAV0@ABV0@@Z | Ego_r + FableWin name sets; bound here (witness 0x0094F480); B12B copy byte-EQ; FableWin IsRunnable 0x02BC65B0 calls it 3 times | engine/CIntelligentPointer.h ASSIGN_OUTOFLINE (existing declaration) + the ASSIGN body out of line (0x004A9760's body) |
| 0x0094BCA0 | self unchanged (?IsRunnable@CAIStateGroup_MinionHawkingFromStall@@UAE_NXZ) | binder respells: `??0CIntelligentPointerConstThing@N_00668b60@@QAE@PAVCThing@@@Z` -> `??0?$CIntelligentPointer@VCThingCreatureBase@@@@QAE@PAVCThingCreatureBase@@@Z` (0x00668B60); `??4CIntelligentPointerConstThing@N_00668b60@@QAEAAU01@ABU01@@Z` -> `??4?$CIntelligentPointer@VCThingCreatureBase@@@@QAEAAV0@ABV0@@Z` (0x00668B80) | Ego_r.pdb layout: CAIStateGroup_MinionHawkingFromStall +0x18 `Customer` CIntelligentPointer<CThingCreatureBase> (+0x14 NextHawkFrame); FableWin IsRunnable calls the CThingCreatureBase (T*) ctor and operator= 3 times each | the member is `CIntelligentPointer<CThingCreatureBase> Customer` (was `PStall`) on engine/CIntelligentPointer.h CTOR_OUTOFLINE + ASSIGN_OUTOFLINE; the CIntelligentPointer macros moved before the first include (the header was already included through engine/CThing.h, so the row had compiled the non-retail branch) |
- No RENAME_MAP: 0x0094BCA0 is a port, not a pure rename. objmap.py HEAD v new (strict-leaf grades) is MAP_DIFF on the two names alone, the only extra
  difference being the external `??1` dtor name (`??1CIntelligentPointerConstThing@N_00668b60@@UAE@XZ` -> `??1?$CIntelligentPointer@VCThingCreatureBase@@@@UAE@XZ`,
  referenced from .debug$F only); with that mapped too it is MAP_EQUAL (logs/objmap_0094bca0.txt). Stage 5b needs a retail target per line, which that
  dtor has none of, so the draft map is kept as logs/RENAME_MAP_not_used.tsv.
- relabel.tsv: 0x00668B80's catalog label (the same line as uBN's; idempotent, so uBB's tracker move does not depend on uBN landing first).
- Tests: HEAD's (unchanged; 0x0094BCA0's standalone test still declares its own N_00668b60 stand-in, test-only).
## Gates
- 0x00668B80: vland --recheck-landed strict headers + strict leaf: RELOCATION_MATCH + PASS (logs/vland_new_strict.log).
- 0x0094BCA0: RELOCATION_MATCH + PASS with strict leaf on and strict headers off (logs/vland_new_strictleaf.log; HEAD the same, logs/vland_head_strictleaf.log). Strict headers: HEADER_POLICY at HEAD and new alike (R57-3
  parity): the row still models CTCShop / COpinionReactionManager / CWorld / CAIBrain locally (SHARED_HEADER_AVAILABLE x4; the same four at HEAD, grepped from both strict logs; DEBT.tsv). The
  port removes the N_00668b60 stand-in and both of its RELOC_NAME warnings.
- pk_all (PK_post.tsv): 0x00668B80 EQ 0 / NEQ 0; 0x0094BCA0 EQ 3 / NEQ 0. vtgate2 on the row objects: GATE2 OK. land_check pre (no claim): PASS. Both rows get their first SELF_SYMBOLS line (neither had one).
- Tracker: 1 move, 0x00668B80 split_fixable -> agree_pdb. 0x00668B60 stays split_fixable (the other stand-in binder `??0CIntelligentPointerConstThing@@QAE@PBVCThing@@@Z`,
  witness 0x0080FAD0: NAME_FIXES.tsv).
## TABLE_CHANGES (reloc_bindings lines deleted: 2; nothing added)
- delete `??0CIntelligentPointerConstThing@N_00668b60@@QAE@PAVCThing@@@Z` 00668b60 (witness 0094bca0);
- delete `??4CIntelligentPointerConstThing@N_00668b60@@QAEAAU01@ABU01@@Z` 00668b80 (witness 0094bca0).
The replacement pairs already exist (witnesses 0x0092FAB0 and 0x0094F480), so no add (DEF59 cb).
- Witness (witsim.sh: witness501s pre / one / derive / control, compile-only): rows with a missing pair 0; derived add lines 0 (no DERIVED_TABLE_CHANGES_proposed.tsv). wsweep: 0 missing (logs/wsweep.txt).
