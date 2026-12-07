# runs/uFE (agent BEH40, 2026-12-07): the strike-event for_each family on a new shared header -- READY

New shared header **engine/CCombatActionBase_STLHelpers.h** (landing beh38 ruling 1, landing beh39 ruling 3; the `<Class>_STLHelpers.h` style of
CEngineTextureDecal_STLHelpers.h / NShape_STLHelpers.h): the Dinkumware SPELLING models `std::_List_val` / `std::_List_const_iterator` (one node
pointer over the STLport node, no user copy ctor), the `std::for_each` declaration, the anonymous-namespace functor
CGetActiveStrikeEventThatIsFirstToFinish (FableWin 0x0282BF40 / 0x0282BF80 / 0x0282FD70, Ego_r struct_layouts) with its operator() body behind
`FABLE_RETAIL_STRIKE_EVENT_FOR_EACH_BODY`, and the inline const `GetPActiveStrikeEvent` (Ego_r 0x008371A0 + FableWin 0x0282BE60; retail out of
line at 0x00856E10 and expanded in every const caller) behind `FABLE_RETAIL_CCOMBATACTIONBASE_GETPACTIVESTRIKEEVENT_INLINE`.
Add-only **engine/CCombatActionBase.h** `FABLE_RETAIL_COMBAT_STRIKE_EVENT_ISACTIVE`: the inline `?IsActive@CStrikeEvent@CCombatActionBase@@QBE_NJ@Z`
(Ego_r 0x008362B0 + FableWin 0x02823490). CCombatActionBase.h is in neither brief set (not BRIEF_DEF33's: NUISystem, CCountedPointer.h,
CTCHeroExperience.h, CTCInGameMenu.h, *Def*.h).

| address | change | grade |
|---|---|---|
| 0x0085A960 | self port + respell: `??$for_each@V?$CListIterator@...` (row-local) -> the FableWin 0x0282EE40 spelling `??$for_each@V?$_List_const_iterator@V?$_List_val@...CGetActiveStrikeEventThatIsFirstToFinish@?A0x...` (one PDB for this spelling; Ego_r 0x0083AD80 has the `_For_each` / `_List_unchecked_const_iterator` form). Body = STLport for_each (fable_algorithm.h `FABLE_RETAIL_STLP_FOR_EACH_BODY`) + the functor's operator() on CStrikeEvent::IsActive; every row-local model gone | MATCH PASS strict, first attempt |
| 0x00856F80 IsStrikeEvent, 0x00856FE0 IsStrikeEventActive, 0x00857070 GetWeaponUsedInStrikeAction, 0x008570D0 GetStrikeEventHelperName, 0x00857150 IsActionWithStrikeEventHelperName | binders: row-local CStrikeEvent / node / iterator / list / functor / CCombatActionBase models -> the full-PDB CCombatActionBase.h branch + the new header; the call now emits the PDB spelling instead of the made-up `?for_each@@YI?AUCGetActiveStrikeEventThatIsFirstToFinish@@UCStrikeEventIterator@@0U1@@Z`; selves unchanged | RELOCATION_MATCH PASS strict, first attempt |
| 0x00856F00 IsThingInStruckThingList | binder as above (made-up `...UCStrikeListConstIterator@@0U1@@Z`); leaf respelt from the short `IsThingInStruckThingList` to the full decorated self (unchanged symbol) | RELOCATION_MATCH PASS strict |
| 0x00857D10 GetWeaponTrailUsedInStrikeAction | its uWT row-local `_List_val` / `_List_const_iterator` / functor models moved verbatim onto the new header; body unchanged | RELOCATION_MATCH PASS strict |

- TABLE_CHANGES: two deletes, the made-up for_each lines (emitter grep of rebuild/src: CStrikeEventIterator only in the five binders above plus
  0x00857030, whose find_if is inline and emits no for_each relocation; CStrikeListConstIterator only in 0x00856F00). **No add**: the PDB
  spelling is already bound to 0x0085A960 (witness 0x00857D10, `?A0x71af0cbb`); every row's own `?A0x` token differs per build path (two grades
  of the same source gave two hashes) and merges by the anonymous-namespace rule, so an add per hash would only add noise. If the coordinator
  prefers one line per emitter (uWT's form), the hashes of the final grade are in NOTES.
- EXPECTED_MOVES (trksim2 with the deletes): 0x0085A960 split_unknown -> agree_pdb; nothing else moves.
- Gates: strict headers + strict leaf, all 8 PASS (regraded at hand-back: 8 / 8 again); witness sweep (tools/wsweep.py): every table line witnessed by a run row is still emitted (hash-merged) or is one of the two deletes; pk_all NEQ=0 on all 8 (logs/pk via PK_post.tsv); vtgate2 GATE2 OK 8/8 (vacuous, no
  vftable); relocation-symbol check (logs/relocs.txt): every other callee an existing binding line (GetPItem, LowerBound, CCharString ctors,
  IsDead inline); the for_each ?? is the hash-merged PDB line; hdrcheck2: CCombatActionBase.h CHANGED, default and all 32 pre-existing macros
  `=same`, the new header NEW; includer proof 1075 / 1075 SAME; land_check pre (no-claim) PASS; ppcheck n/a (no Alloc).
- Tests: HEAD's registered model-copy tests, unchanged (registered pass patterns).
- Not in this run (HELD.tsv at the top level): the twin 0x0085A9C0 + its only emitter 0x00856E50 (the FableWin `_List_iterator<_List_val<..> >`
  spelling cannot be declared: STLport's two-parameter `std::_List_iterator` in stlport/fable_containers.h owns the name, clang probe "too few
  template parameters in template redeclaration"); 0x00856E10 (no manifest row).
