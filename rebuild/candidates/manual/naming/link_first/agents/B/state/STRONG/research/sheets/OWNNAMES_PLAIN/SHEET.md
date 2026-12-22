# OWNNAMES_PLAIN: own names for single functions that sit on another function's name (blocks 12)

Written for HEAD 5af3fec296. No other sheet edits these rows. 12 edited rows (one optional), four shared headers get one add-only opt-in each (header.patch). Nothing was compiled.
The rows are independent of each other: a row that does not come out can be dropped without touching the rest. Order = cheapest first.

## Names
1. 006405b0 and 006404b0: CEngineManager::RemoveEngine(CIEngine&) (Ego_r.pdb, FableWin.pdb) and the list<CIEngine*>::remove it calls. 006405b0 is a pure respell of the element class.
2. 006a81f0: CThingFilter_NoiseCameFromThing::operator()(const CThing&) const, both PDBs; only the parameter and the member change from pointer to reference.
3. 004853bd and 00485125: copy constructor and converting constructor of std::pair<const CWideString, bool>. Read from their callers: 00485a46 (tree node) and 0047ed0a / 005957d9 (make_pair insert).
4. 00471c9a: copy constructor of COpinionTransientOffset (Ego_r.pdb). 00471c79: _M_create_node of its list. 0065d750 keeps CNearestBuildingWithProperty.
5. 0041c150 and 0041c700: ~CGraphicFrame and CGraphicFrame::ReleaseData. FableWin.pdb has both, in this order, in the sprite unit; retail has two equal uncalled bodies there. Order is the only
   evidence for which is which: two lines in placement_guesses.tsv. 00a00b90 keeps UnInitialise (it is the called one).
6. 005813a0: std::copy of CHeroMarriageInfo* into a back_insert_iterator of the list; its caller 0057e2f1 binds this name already.
7. 00c5d550: CSalMutex::CSalMutex of the GameCODA SDK (SalMutex.obj). 004e0a05 is the real CFireEffectCreationSet constructor and stays. 00c5d5b0 is the deleting destructor of the same class (optional).

## Deleting destructor 00c5d5b0: the three facts
One reference in the exe, slot 0 of 012b8fc8, and no call; ~CSalMutex (00c5d570) is expanded in it; candidate parent for an include row: 00c5d550 as edited here. The class name has one source, the
SDK, so the standing permission does not cover an include row unless a descriptive CSalMutex row has landed first. The draft is a unit of its own.

## Settled: do not decide again
- 00485125: if VC7.1 does not take the explicit instantiation of the member-template constructor, keep the includes and construct one with placement new in a scaffolding function after the size pragma.
- 0041c150 / 0041c700 use the shared CGraphicFrame. If ~CGraphicFrameData is not expanded there, keep the local data class of the present 0041c700 and change only the method.
- 005813a0: `__copy_aux` stays declared only. 00581266 and 005810da carry stand-in names of their own; nothing in the list needs them. A later kit can take both with this row's text.
- 00c5d550: the header opt-in shows ~CSalMutex inline, so that the ??_G copy in this unit has the 41 bytes of 00c5d5b0. 00c5d570 is in A's lane: do not touch it.
- 004354c0, 00471c40, 00479449, 00485a46, 004e284b bind private stand-ins: alias, leave.
- 00682810 and 00684610 define copies of the names of 00471c79 and 00471c9a: no edit; look at comdat_cmp only.

## Order against other sheets
- LIBPK_RETURNEVENT gives 00c21f30 its name; it and this sheet can land in either order.
- FILTER_SHOTFIRED renames 00809210; until then 00809210 alone keeps the pointer form of 006a81f0's name. Either order.
- HDR_MISC / LISTBASE_1 edit 00479449: no common row with this sheet.
- The new opt-in in CTCCreatureOpinionOfHero.h touches no line of another header patch of this researcher.

STATUS: READY TO TRY (12 drafts must be compiled). Weakest: 00485125 (instantiation syntax), 0041c150 / 0041c700 (which is which rests on the order only), 00c5d5b0 (optional).
