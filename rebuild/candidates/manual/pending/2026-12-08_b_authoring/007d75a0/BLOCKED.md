# 007d75a0 CTCTavernGameCardPairs::GetRandomCard -- BLOCKED (needs a ruling), B12A 2026-12-08, 5 grades (count_grades.py)
Best: $W/007d75a0.cpp (stock CCardDef.h, overlay CTCTavernGameCardPairs.h only) RELOCATION_MATCH 465; vland strict PASS, no WARN/RELOC_;
vt.py PASS (007d75a0_test.cpp); payload.json + oracle.tsv written.
Held copy: ??_GCCardDef 54 bytes v retail 28 at 004ec0d4 (retail: push esi; mov esi,ecx; call ~CParentDefClassBase 0x430300;
test [esp+8],1; je; push esi; call delete; pop ecx; ... = size mode). Reached: the leaf stores ??_7CCardDef, whose slot 0 relocates to
??_ECCardDef (alias of ??_G). Every other CCardDef companion is EQ: ??0 51 @007d7a00, ??1 33 @007d7950, ??4 63 @007d79c0 (pk_all
--addrs). ??4CDefClassBase 102 v 77 @00431f10 stays the park50-witnessed debt (identical to landed 00431ed0's copy).
Why no row spelling fixes it (measured, each RELOCATION_MATCH on the leaf, ??_G unchanged at 54):
 - class definition wrapped in optimize("s") (overlay probe) -- no effect on implicit members;
 - row-end optimize("s") -- no effect;
 - => the implicit ??_G takes the mode of the function that first uses the implicit ctor (GetRandomCard). GetRandomCard in size mode
   = DIFFER(223v465) (park50 ORDINARY_COMPILER_MODE.tsv).
So retail's own tc_tavern_game_card_pairs.obj emitted this same 54-byte copy; the linker kept tc_register.obj's size-mode copy
(Ego_r 00468e77, 28 bytes). No landed object checked emits the 54-byte copy (compiled today: 004fa0a9 emits a 31-byte ??_GCCardDef, 007d7950 / 007d7a00 /
00431ed0 none), so the 2026-11-24 identical-copy debt route does not apply.
Options for the owner / advisor:
 (a) accept the 54-byte ??_G as debt: a pick-any copy whose retail-kept twin comes from another object (link-order / object-mode
     question, like the 2026-11-24 object-grouping decision);
 (b) the park50 PASS29 form (user-declared inline empty ctor under size-pragma scaffolding): all four ??_G EQ, but ??0 becomes the
     18-byte copy (NEQ at 007d7a00) and it contradicts the three PDBs (compiler-generated ctor);
 (c) hold until object mode / a tc_register owner row emits the 28-byte copy first in link order.
Recommendation: (a) or (c); (b) contradicts PDB evidence.
