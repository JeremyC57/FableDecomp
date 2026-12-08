# 007d75a0 CTCTavernGameCardPairs::GetRandomCard -- B12A 2026-12-08
Lessons applied: (1) primary already exact (park50 card); work is the companion copy. (2) Pick-any rules EXTRA_RULES 2026-11-20/21/24,
size-pragma scaffolding conditions 1-3 + nf398 extension. (3) All three PDBs: CCardDef ctor/copy/dtor compiler-generated.

## Measurements (today's headers, overlay = park50 card patches + SIZE_IMPLICIT probe opt-in)
- card.cpp (PASS29 user ctor + size pragma): RELOCATION_MATCH 465 (as recorded).
- implicit.cpp (no PASS29: stock implicit ctor): RELOCATION_MATCH 465. pk_all (--row-length=465, --addrs v/addrs.tsv):
  ??0CCardDef 51 EQ 007d7a00, ??1CCardDef 33 EQ 007d7950, ??4CCardDef 63 EQ 007d79c0, all base companions EQ, except
  ??_GCCardDef 54 NEQ 004ec0d4 (retail 28: push esi; call ~CParentDefClassBase 0x430300; ...; pop ecx = size mode) and the known
  ??4CDefClassBase 102 v 77 debt (identical to landed 00431ed0's copy, park50 WITNESSES).
- v4_classwrap.cpp (implicit ctor, class definition wrapped in optimize("s")): RELOCATION_MATCH, ??_G still 54.
- v3_rowend.cpp (implicit ctor, row-end optimize("s")): RELOCATION_MATCH, ??_G still 54.
=> The implicit ??_G takes the optimize mode of the function that first uses the implicit ctor (GetRandomCard itself). Size mode
   on GetRandomCard gives DIFFER(223v465) (park50 ORDINARY_COMPILER_MODE.tsv). Retail's own pairs object
   (Ego_r tc_tavern_game_card_pairs.obj) therefore emitted the same 54-byte copy; the linker kept tc_register.obj's size-mode copy
   (Ego_r 00468e77, 28 bytes). No faithful row spelling emits the 28-byte copy: needs a ruling (see BLOCKED.md).
## Final (5 grades): blocked, see BLOCKED.md
- Clean source 007d75a0.cpp on stock CCardDef.h: RELOCATION_MATCH; pk_all only ??_GCCardDef 54v28 + ??4CDefClassBase debt NEQ.
- vtable slot 0 -> ??_ECCardDef (objdump -r .rdata): the ??_G is reached, not dead.
- Doubt (not filed as NAME_FIXES: ICF may fold both): 007d79c0 landed as ??4CRegionScriptDef; our ??4CCardDef is EQ there, sits in the
  pairs TU between ~CCardDef 007d7950 and ??0CCardDef 007d7a00 (retail GetRandomCard does NOT call it: no 7d79c0 in dis_all.txt;
  the assignment is expanded; our ??4CCardDef copy is unreferenced, leaf=n). FableWin has both names.
- Measured witnesses (tools/cc.py + cmpcopy.py in 00d2d1a0/tools): ??_GCCardDef: 004fa0a9 emits 31 B (NEQ, differs from our 54);
  007d7950, 007d7a00 and 00431ed0 emit none => no landed 54-byte copy. ??4CDefClassBase 102: SAME as today's 00431ed0 object.
