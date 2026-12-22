# LISTDTOR: ~list or ~_List_base for 006153C0, 00936910 (jump twin 00936A20), 006F09D0 (jump twin 006F1970)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, the source or a table; "inferred" is marked.
## The rule
The address that holds the clear + free code is `std::_List_base<T>::~_List_base`. The 5-byte `jmp` to it, standing right behind list<T>'s constructor, is `std::list<T>::~list`.
## Proofs
1. STLport 4.6 _list.h: `~list() { }` is empty; only ~_List_base has the code (read, stlport/fable_containers.h). An out-of-line ~list can then only be the code expanded or a jump to the base; when a jump exists, its target is the base.
2. Retail: 616840 = jmp 6153C0 (after ctor 616820), 936A20 = jmp 936910 (after ctor 936A00), 6F1970 = jmp 6F09D0 (read). None of the three jumps has a direct caller; the bodies have 1, 2 and 5 direct calls (read, SR14/tools/xref.py). A caller expands the empty ~list and calls the base.
3. Landed names: of the 76 landed list destructors 44 are the target of a jump; 37 of those are named ~_List_base, 7 ~list (00936910 and the six in the last section). Examples: 0042ABCA, 004AB490 (list<CThing*>, twin 004AC050), 00615540, 006F09D0. The pair 005931F5 / 00593A08 is landed exactly this way: the body is ~_List_base, the jump is ~list.
Against it: 005FBD90 "calls ~list". That comes from the sources, not from retail. The landed row has a local `struct list` whose ~list holds the code, and SR11's recipe sets inline_depth(0), which forbids expanding even the empty ~list. Neither says what retail's call names.
Limit: two full-size bodies for one list (004B8940 / 004B96F0, B_LISTSWAP_1) have no jump; the rule does not decide those.
## Names
- 006153C0 ??1?$_List_base@PAVCThingMarker@@V?$allocator@PAVCThingMarker@@@std@@@std@@QAE@XZ. T: its one caller 005FBD90 passes this list to 00617860 = GetAllLeafThings<CThingMarker, list<CThingMarker*>, HasTC> (Ego_r 0042AA60, FableWin 019004E0). It is not list<CThing*>: that base is 004AB490.
- 00936910 ??1?$_List_base@PAVCThingDeadCreature@@V?$allocator@PAVCThingDeadCreature@@@std@@@std@@QAE@XZ. T from the landed caller 00936C70, dead_things.
- 006F09D0 ??1?$_List_base@PAVCThingCreatureBase@@... : right at HEAD, no edit; four binders right. 008631A0 (~CCreatureInteraction) jumps to it, as rule 1 predicts for a class whose first member is the list.
- 00616840, 00936A20, 006F1970 have no landed row. If they are ever landed they are the three ~list.
## Rows to edit
- 006153C0: explicit instantiation `template std::_List_base<CThingMarker*, std::allocator<CThingMarker*> >::~_List_base();` in the form of landed 006F09D0, strong -> pick-any.
- 005FBD90: SR11/recipes/005fbd90.cpp, but `#pragma inline_depth(1)` in place of 0 around the early return: depth 1 expands ~list and leaves ~_List_base a call (inferred). It belongs to SR11's group ST_00617860 (home 00617860): land together.
- 00936910: same instantiation form with CThingDeadCreature*; drop FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST.
- 00936C70: replace FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST by FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE and delete the local ~list specialisation. Both retail calls go to 00936910, so one never-expanded ~_List_base fits (inferred).
## Other landed bodies the rule says are misnamed (others.tsv: every place, by address)
004DB5BB, 0053C9BC, 0090B7D0, 009C6730, 009C67D0, 00A16CB0 are landed as ~list and have a jump twin. Separate follow-up: 004DB5BB alone has 8 wrong binders and about ten rows that emit copies, so it is a kit of its own. After it, FABLE_RETAIL_STLP_LIST_DTOR_IN_LIST should have few or no users.
## Not part of this
005FD1D0 also defines the stand-in ??1?$list@PAVCThing@@@@. 19 landed rows define the stand-in ?SortTreeRecursively_00436900@@... that 006153C0 uses now; this kit removes one of them.

STATUS: READY TO TRY (compile 005FBD90 with inline_depth(1), 00936C70 with the noinline base, and the two homes; then comdat_cmp of the callers' copies against them)

NOTE from main, 2026-12-22 06:32, measured by B7: 005FBD90 with inline_depth(1) DIFFERS (266 v 258 bytes). Without a pragma and with /d2inlT65 to 70 it is RELOCATION_MATCH and calls ~list; B_STRONG_33 lands it that way, bound to ~list<CThingMarker*>. That speaks for ~list at 006153C0, while the list-destructor rule (body that frees the head node = ~_List_base) speaks for ~_List_base. Do not rename 006153C0 before this is settled.
