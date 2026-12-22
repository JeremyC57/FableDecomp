# CTXDEF_PAIR: the vector and std::sort chain of pair<long, CDefPointer<const CContextSensitiveItemDef> >, the final insertion sorts beside it and one heap helper (replaces sheet ctxdef)

## Names
- 00592dfb ??0?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@QAE@ABU01@@Z. Ruling of main (sr/SHARED.md, 00:47); nine landed callers of the sort chain bind it so. This is the row that must move: it shares its present name with 005f8578.
- 005f8578 ??0?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@QAE@ABU01@@Z (right at HEAD). Called only from CTCInventoryAbilities code (005f9132, 005f9379, 005f8c63 region). It keeps its name: no edit.
- 00593800 ??$__uninitialized_copy@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@PAU12@@std@@YIPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@PAU10@00ABU__false_type@0@@Z. STLport 4.6 name; element from the callers (sheet ctxdef, SR1 PROVEN).
- 0059382b ??$__uninitialized_fill_n@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@IU12@@std@@YIPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@PAU10@IABU10@ABU__false_type@0@@Z. STLport 4.6 name; element from the callers (sheet ctxdef, SR1 PROVEN).
- 00594d36 ?_M_insert_overflow@?$vector@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@V?$allocator@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@@2@@std@@IAEXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@2@ABU32@ABU__false_type@2@I_N@Z. STLport 4.6 name; element from the callers (sheet ctxdef, SR1 PROVEN).
- 00594e15 ?push_back@?$vector@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@V?$allocator@U?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@@2@@std@@QAEXABU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@2@@Z. Bound under this name by landed 00591b7f.
- 0059474e ??$__pop_heap_aux@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@U12@VCContextSensitivePriorityCompare@@@std@@YIXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@00VCContextSensitivePriorityCompare@@@Z. Bound under this name by landed 00594b8d (sort_heap).
- 00594b59 ??$__insertion_sort@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@VCContextSensitivePriorityCompare@@@std@@YIXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@0VCContextSensitivePriorityCompare@@@Z. Called only by 00594c33, twice; calls landed __linear_insert 00594946.
- 00594c33 ??$__final_insertion_sort@PAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@VCContextSensitivePriorityCompare@@@std@@YIXPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@0@0VCContextSensitivePriorityCompare@@@Z. Bound under this name by landed 00594ed4 (sort); NR4 PROVEN.
- 005fa03b ??$__final_insertion_sort@PAU?$pair@JW4EHeroAbility@@@std@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@0V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@Z. Bound under this name by landed 005fa3dd (sort); NR4 PROVEN.
- 005fa07f ??$__final_insertion_sort@PAU?$pair@JJ@std@@V?$CKeyPairCompareLess@JJ@@@std@@YIXPAU?$pair@JJ@0@0V?$CKeyPairCompareLess@JJ@@@Z. Bound under this name by landed 005fa41f (sort); NR4 PROVEN.
- 005f85ab ??$__unguarded_insertion_sort_aux@PAU?$pair@JW4EHeroAbility@@@std@@U12@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@00V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@Z. Called only by 005fa03b; calls landed __unguarded_linear_insert 005f7cd0 of the same element. NOT in the list, same kit so that 005fa03b names it.
- 005f85f1 ??$__unguarded_insertion_sort_aux@PAU?$pair@JJ@std@@U12@V?$CKeyPairCompareLess@JJ@@@std@@YIXPAU?$pair@JJ@0@00V?$CKeyPairCompareLess@JJ@@@Z. Called only by 005fa07f. NOT in the list, same reason.
- 004cbed0 ??$__adjust_heap@PAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@HU12@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@std@@YIXPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@0@HHU10@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@Z. Bound under this name by landed 004cc740, 004cd130, 004cd370; NR4 PROVEN. 004d04f0 shares the old name: A holds it, no edit.

## Rows to edit (13; symbols and opt-ins: rows.tsv)
- 00592dfb (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/00592dfb.cpp): explicit instantiation of the shared std::pair copy constructor over CContextSensitiveItemDef; strong -> pick-any (SR1 measured the same copy in its 00593800 trial: 26 bytes, equal to retail).
- 00593800 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/00593800.cpp): explicit instantiation (SR1 graded the text); strong -> pick-any.
- 0059382b (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/0059382b.cpp): explicit instantiation (SR1 graded the text); strong -> pick-any.
- 00594d36 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/00594d36.cpp): explicit instantiation (SR1 recipe, graded RELOCATION_MATCH); self gains the allocator and the protected letter. It then names 00592dfb, 00593800, 0059382b and _M_clear 00594c10 rightly.
- 00594e15 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/00594e15.cpp): explicit instantiation of the shared push_back (form of landed 00568850, in size mode); new self.
- 0059474e (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/0059474e.cpp): explicit instantiation of the shared __pop_heap_aux with __pop_heap out of line; new self. It then names 005946b2 and 00592dfb rightly.
- 00594b59 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/00594b59.cpp): explicit instantiation of the shared __insertion_sort; new self.
- 00594c33 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/00594c33.cpp): explicit instantiation of the shared __final_insertion_sort (form of landed 004e415d); new self.
- 005fa03b (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/005fa03b.cpp): explicit instantiation of the shared __final_insertion_sort; new self.
- 005fa07f (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/005fa07f.cpp): explicit instantiation of the shared __final_insertion_sort; new self.
- 005f85ab (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/005f85ab.cpp): explicit instantiation of the shared __unguarded_insertion_sort_aux (form of landed 004dfd60); new self.
- 005f85f1 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/005f85f1.cpp): explicit instantiation of the shared __unguarded_insertion_sort_aux; new self.
- 004cbed0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/CTXDEF_PAIR/src/004cbed0.cpp): explicit instantiation of the shared __adjust_heap body (form of landed 0071ff00, speed mode); new self.

## Settled: do not decide again
- Order: header, 00592dfb, then the others. Every home takes a name of its own, so the alias table binds what stays unedited. Nothing else has to change for the link.
- 005f8578 is not edited. The four landed rows of the CHeroAbilityDef side (005f9132 005f9379 005f9a3c 005fa1ba) bind it rightly; their copies are not the business of this kit.
- 00591b7f (UpdateContextSensitiveItems) is NOT in this kit: it already binds 00594e15 and 005930f3 rightly, and its copies of 00593800 / 0059382b (frame-pointer form) are HEAD debt. The last-line pragma of sheet ctxdef is optional and only removes copies.
- 00594c10 (_M_clear) and 00594be8 (~vector) are in SR25's list, 00594de2 (partial_sort) in SR29's, 00594697 (__destroy_aux) is in kit B_SH_RANGEHOMES_1. 00594d36 binds ?_M_clear@..@@IAEXXZ here: SR25 must use the same IAE spelling.
- 00594706 and 00594c77 name their callees as functions of std without template arguments (?__adjust_heap@std@@.., ?__pop_heap@std@@..): the alias table covers them; leave them.
- Fallbacks. 00592dfb: keep the landed text and change CHeroAbilityDef in it only if the shared form differs (then the local class CContextSensitiveItemDef is refused by local_models: ask main). 00594c33 / 00594b59: add "// Flags: /Gr" as landed 004e415d if an inline helper stays a call. 00594e15: add #pragma optimize("y", off) only if retail has a frame there (the read bytes have none).
- 004cbed0: the landed body tests while (idx < bottom) with signed long keys; the shared body is the same loop. ETCInterfaceType compares signed in VC7.1.

## Read or inferred
- Read: all sources, retail call sites (every direct call of every home), bindings at HEAD, both PDB name lists, the shared header arms.
- Inferred: that 00594e15, 0059474e, 00594b59, 00594c33, 005fa03b, 005fa07f, 005f85ab, 005f85f1 and 004cbed0 grade from the shared bodies (landed rows of the same templates do).

STATUS: READY TO TRY (compile the 13 drafts; 00593800, 0059382b and 00594d36 were graded by SR1)
