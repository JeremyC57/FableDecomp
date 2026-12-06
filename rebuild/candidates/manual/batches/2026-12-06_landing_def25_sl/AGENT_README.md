# runs/sl (DEF25, BRIEF_DEF25 scope 2): 0x00555CF0 CScrollableList::ProcessEvent onto the shared headers, self `UAEXH` -> `UAEXW4EEvent@2@@Z`

Worktree HEAD 13f2ab7337. Headers (both NUISystem, my set; neither in BRIEF_BEH30.md's set): add-only opt-ins
- engine/NUISystem_CScrollableList.h `FABLE_RETAIL_CSCROLLABLELIST_PROCESSEVENT`: `virtual void ProcessEvent(EEvent);` (Ego_r + FableWin
  ?ProcessEvent@CScrollableList@NUISystem@@UAEXW4EEvent@2@@Z; override of the CObserver slot, no layout / vtable change). The size assert
  is pinned at its old line (`FABLE_STATIC_ASSERT_AT(38, ...)`).
- engine/NUISystem_CRedefinerList.h `FABLE_RETAIL_CREDEFINERLIST_CANACCEPTCHANGES`: `static bool __fastcall CanAcceptChanges();` (Ego_r +
  FableWin ?CanAcceptChanges@CRedefinerList@NUISystem@@SI_NXZ, 0x00556540).
- hdrcheck2: both CHANGED with default=same and every pre-existing macro =same (only the new macro DIFF). ppinc_all: 14 + 8 landed includers
  (src + tests) preprocess identically (evidence/PPINCLUDERS.txt). ppcheck `same` x2.

Row: the 0x00549440 CTextSlider::ProcessEvent TU form (same includes plus CScrollableList / CRedefinerList / CMainGameComponent /
CUserProfileManager headers). Replaces the row-local Component / Observer / CManager slot structs, the made-up base
`?ProcessEvent@Observer@NUISystem@@UAEXH@Z`, the made-up `?GetUserProfileManager@NUISystem@@YIPAUCUserProfileManager@1@XZ` and the
wrong-namespace `?Save@CUserProfileManager@NUISystem@@QAEXXZ`. Matched on the first compile. Test unchanged (standalone model; prints the
registered `00555cf0_TEST PASS`).

- Grades: strict RELOCATION_MATCH PASS (HEAD strict HEADER_POLICY). relsym 0 problems. vtgate: no `??_7`.
- pk: 3 NEQ pick-any COMDATs (list<NUISystem::CList*> size 0x0042B707, erase 0x0053C7B9, pop_front 0x0053C7D9), the same set HEAD's
  0x00555CF0 object emits, disassembly + relocation identical (evidence/SYMEQ_head_vs_new.txt; also identical to the landed 0x00549440
  object's, SYMEQ_vs_00549440_head.txt): RN564-2. (The strict HEAD grade stops at HEADER_POLICY with no object, so HEAD's pk was taken
  from a direct compile of orig/00555cf0.cpp; evidence/PK.txt.)
- TABLE_CHANGES: 3 deletes, witness 0x00555CF0 (its only emitter: no other landed source declares Observer::ProcessEvent,
  GetUserProfileManager, or CUserProfileManager inside NUISystem with Save). The replacements are all bound already
  (CComponent::ProcessEvent witness 0x00549440, CUserProfileManager::Get witness 0x005963DB, Save the 0x0040A740 self): no derived line.
- EXPECTED_MOVES (after rm): 0x00555CF0 agree_unverified -> agree_pdb, 0x0040A740 split_fixable -> agree_pdb.
