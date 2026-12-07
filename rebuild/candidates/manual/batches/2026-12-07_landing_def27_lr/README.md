# Landing DEF27 (2026-12-07): lr (campaign run 3, the g_ListRegistry cascade, one unit)

| rows | kind |
|---|---|
| 0x00536A30 NUISystem::CList::Die and 0x0053B7F0 ~CList ported onto the shared headers (existing opt-ins; ~CList destroys its action lists by the wf12 / NF423 qualified-dtor + `::operator delete` recipe) | port x2 |
| 0x0053C8D0 -> STLport `std::find<list<CList*>::iterator, CList*>`, 0x00535F38 -> `__find<CList*>` (DEF26 name fix), 0x005357E0 -> `~_List_base<CCountedPointer<CAction>>` (plain STLport instantiations, tracked agree_std; the descriptive lines first added here were removed at landing beh34), 0x0053C7B9 -> the already-bound `list<CList*>::erase`, 0x0053CD46 -> `~vector<map<unsigned long,CUIState>>` (FableWin, one PDB set); relabel x4 | respell x5 |

TABLE_CHANGES: 11 deletes (the g_ListRegistry list-form line, the made-up find / erase / Construct, CActionList, CStatesVector, OnReadFinished
binders, the three made-up `??_7CList` lines) and 4 adds (the three real `??_7CList@NUISystem@@6B...@` and ~_List_base).

## Rulings
- **R27-1 (/Gr): granted.** The six rows in FLAGS.tsv carry `CompilerFlags = '/O2 /Oy /W3 /Gr'` (precedent `2026-11-29_landing_hp1`). Retail's
  free template functions in this unit are `__fastcall` (std::find 0x0053C8D0, the range `_Destroy` that 0x0053CD46 calls), which is what /Gr
  emits; without it 0x0053CD46 grades DIFFER 30 v 35. The flag-free route would imitate /Gr with extra STLport opt-ins, which is not how
  retail was built. The coordinator ran pre on the catalog flags (the stale check compares the HEAD payload, flags included), then set the
  flags before land.
- **R27-2 (vftable debt): ~CList lands** with its 22 CONFLICT slots listed (NAME_FIXES.tsv), as ~CComponent did in `landing_def21_cc`. The
  agent's hand-derived pairs were not applied; the witness stage derived from the landed sources instead (3 hand + 65 slot lines),
  slotscreen kept 46 and held exactly the 22 CONFLICT slots, and the 46 were applied (DERIVED_TABLE_CHANGES_applied.tsv). They moved no
  status. The 22 slot owners are `PRIORITY def28`.
- **R27-3 (runs r4 / r5): held, not landed.** Their renames of the made-up 0x013B8A98 globals go through a new row-local `class CList`
  declaration while `engine/NUISystem_CList.h` exists, and replace hand-written node loops with `clear()`. That adds a shared-header warning
  and changes the model, which R522-7 (name / access / qualifiers only; landing beh32 ruling 2) does not cover. The two earlier rows with that
  form (0x005E41E0, 0x00625A20) are debt, not precedent. Runs 4-5 wait for full ports (`PRIORITY def28`); their RESULTS / TABLE_CHANGES are
  kept in `held_r4_r5/`.

## Coordinator checks
No header changed. land_check pre PASS (catalog flags), land 7, 0 held. pk: the six findings are two gained pick-any copies,
`?_M_incr@_List_iterator_base@std@@QAEXXZ` (7 v 7 at 0x0041C7A0) and `??9_List_iterator_base@std@@QBE_NABU01@@Z` (18 v 22 at 0x0041C7C0), in
0x00536A30 / 0x0053B7F0 / 0x0053C8D0, not leaf-referenced; symeq shows them identical (fcaef948326e, 032155c953b9) to the copies in HEAD's own
0x00535F38 object (evidence/SYMEQ_coord.txt) and the landed 0x0042B707 (evidence/SYMEQ_iter.txt): NF532-4 identity waiver. MI vftables
checked by hand (evidence/MIVT.txt). Witness OK. Tracker exactly the 8 expected moves before and after the derived lines (agree_pdb 33,654,
agree_std 5,489).

## Open (`PRIORITY def28`)
The 22 CONFLICT slot owners; the CList `??_G` 0x0053CFA6 and its adjustors 0x0053CE87 / 0x0053CE8F; the CList ctor 0x0053B63E port; run 3 rest
(0x0053852B, 0x00587A41, 0x0053D200, 0x0053DDD0); runs 4-5 full ports; 0x0062A180 and the CWorld rows.
