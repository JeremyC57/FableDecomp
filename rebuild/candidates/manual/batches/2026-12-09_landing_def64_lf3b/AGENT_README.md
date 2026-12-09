# run lf3b (agent DEF64, 2026-12-09): 4 long-key find binders onto std::map / std::set and the member-template find (PRIORITY nfb21, D-NFB17-1 sub-run 2)

HAND_TABLE_CHANGES is empty. No header change, no test change, no self change. 4 rows, all ACCEPT. Independent of lf3a (no shared target line).
**The landing needs `--release-t3 nf298`** (T3_PULL.tsv carries the exact line; lcrest was run with REL=nf298).

| row | function | container now | calls (target) | opt-ins (existing) |
|---|---|---|---|---|
| 0x00698F50 | CGameCameraManager::PushSpecialCameraMode | std::map<NCameraModes::EMode, CCountedPointer<NCameraModes::CBaseInit> > | find 0x0069CF90 (self) | FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_DECL |
| 0x00801A50 | CTCIdleScheduler::ChooseNewIdle | std::map<EIdleStateGroup, long> (Period, IdleStatesWeight) | find 0x008014F0 (self); operator[] 0x00802190 | FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE |
| 0x005FB8F0 | CTCInventoryMap::SetPanMode | std::map<long, CRegion> | find 0x00615870 (self; the TU's pick-any copy, EQ) | FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE |
| 0x0052DA20 | NUISystem::CObserver::ObserveEvent | std::set<NUISystem::EEvent> | find 0x0052DF20 (self); insert_unique 0x0052E230 | FABLE_RETAIL_STLP_SET, _SET_FIND_TEMPLATE, _TREE_FIND_TEMPLATE |

- 0x005FB8F0 drops its same-TU stand-in find (and the stand-in callee FindRegionNode): the object now emits the STLport find<long> copy, EQ at 0x00615870.
- 0x00801A50: Preferred, the idle node key and `best` are typed EIdleStateGroup (the map key), bytes unchanged.
- 0x0052DA20: the row-local `namespace std` model is gone. The inline STLport set::insert calls the tree's insert_unique; retail 0x0052E230 is that
  function (the tree walk, then _M_insert 0x0052E0E0 / decrement 0x0052DD10), so the binding takes the STLport spelling. 0x0052E230 has no self line.
- T3 nf298 (0x0052da20) asked for the namespace + virtual + enum port. The row already is the PDB virtual NUISystem::CObserver::ObserveEvent(EEvent)
  (leaf `?ObserveEvent@CObserver@NUISystem@@UAEXW4EEvent@2@@Z`), and this run removes its last made-up lines, so the line is resolved.

## Tables (TABLE_CHANGES.tsv: 6 deletes, 4 adds; one add per (symbol, target), none already in main)
- 0069cf90: delete `?Find@CCameraRegisteredMap@@QAE?AUCCameraRegisteredIterator@@ABW4EMode@NCameraModes@@@Z` (witness 00698f50); add the self spelling.
  The other made-up line at 0069cf90 (`?find@CModeMap@@...`, witness 00698840) stays: that row is held (HELD.tsv, T3 nf300), so 0069cf90 does not move.
- 008014f0: delete `?find@CWeightMap@@QBE?AUCWeightMapIterator@@ABJ@Z` (witness 00801a50); the template pair is bound (witness 00801920).
- 00802190: delete `??ACWeightMap@@QAEAAJABJ@Z` (witness 00801a50); the `??A?$map@W4EIdleStateGroup@@J...` pair is bound (witness 00801920).
- 00615870: delete `?find@CRegionMap@@QAE?AUCRegionIterator@@ABJ@Z` (witness 005fb8f0); add the self spelling.
- 0052df20: delete the non-template `?find@?$set@W4EEvent@NUISystem@@...QAE?AUiterator@12@...` (witness 0052da20); add the self spelling.
- 0052e230: delete `?insert@?$set@W4EEvent@NUISystem@@...` (witness 0052da20); add `?insert_unique@?$_Rb_tree@W4EEvent@NUISystem@@W412@...`.
- SELF_SYMBOLS / relabel / CATALOG_CHANGES: none. T3_PULL: the nf298 line.

## Gates (evidence/)
- Grades, non-strict: HEAD, new, after tables: 4 RELOCATION_MATCH PASS each. Strict: 4 HEADER_POLICY at HEAD, new and after tables, line for line
  the same (R-NFB11-3: binder-only ports, strict exactly as at HEAD).
- relsym: HEAD 3 problems, after tables 2: 0x00801A50's stand-in callees LookUpDef / LookUpSubDef (HEAD's). 0x005FB8F0's FindRegionNode is gone.
- pk_all, worktree and main tables + this run: no new NEQ. 0x005FB8F0 gains the find<long> copy EQ at 0x00615870 and loses HEAD's NEQ stand-in;
  every other gained copy is NOADDR (inline STLport helpers). 0x00801A50's two NEQ (GetDef / GetSubDef stand-ins) are HEAD's.
- Post simulation: 0 holds, 4 leaf lines OK. ppcheck 4 same. vtgate2 / vtmi OK. purity genuine / genuine. passchk 0 bad (tests unchanged).
- land_check pre: screen OK, stops at the claim check. lcrest with REL=nf298: PASS.
- Witness: control 6 / 6 reproduced. The one `other_spelling` pair is 0x00698F50's AllocMain at 0x0084D270 (HEAD's; its target self is the stand-in).
- Tracker against main, fresh before, same at the worktree: 5 moves, as EXPECTED_MOVES.tsv.

## reloc_bindings lines deleted
The 6 delete lines above (full text in TABLE_CHANGES.tsv). None respelt.
