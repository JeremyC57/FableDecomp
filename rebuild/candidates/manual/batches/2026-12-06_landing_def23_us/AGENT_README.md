# runs/us (DEF23): ruling 1 of landing_def22_er -- 0x005367F3 CList::Update ported onto engine/NUISystem_CList.h, landed as one unit with
# DEF22's 0x0052C7E0 port, 0x0054BA20 respell, the three TABLE_CHANGES deletes and the 0x00531EC0 derived slot line

Worktree HEAD 09e414abce (DEF22 landed). No header changed (HEADERS/ empty; ppcheck `same` for every row and test).

- **0x005367F3 NUISystem::CList::Update (new port)**: the row-local CComponentBase / CStateHolder / CList model (made-up IsFrontList,
  RemoveState, RefreshChildren / RefreshScrollBars, the static list as g_ComponentList, base call CComponent::Update) is replaced by the shared
  engine/NUISystem_CList.h (FABLE_RETAIL_CLIST: PScrollBar +0x1D8), NUISystem_CUIDef.h (UseViewArea +0x220) and CDefPointer.h, the form of
  the landed sibling ChangePosition 0x00537956 (`optimize("y", off)` + `("s", on)`). Slots by the header: 185 ComputeChildrenVisibility,
  187 ComputeScrollBarZoom, 186 ComputeScrollBarPosition (rtti-vtables-full.tsv targets 0x005379F5 / 0x0053664C / 0x0053B0BF, as
  0x00537956 cites), GetCurrentStateIndex 86 / GetTargetStateIndex 87, ChangeState(unsigned long) 48, CObserver::IgnoreEvent (CObserver
  slot 4 through the +4 subobject, events UI_EVENT_LEFT..BACK = 2..5), ChangedStateLastUpdate 137, ExecuteActions 131. The front-list test
  reads CList::GPreviousSelected 0x013B8A98 (STLport list empty() / front()); it is spelt the protected static `1V`
  (FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT, the RN-DEF2-1 opt-in of landed 0x0048573D / 0x0054AC90; Ego_d carved name set), bound by
  reloc_bindings (witness 0x0054AC90). One operand order needed `this == GPreviousSelected.front()` (retail `cmp esi,[ecx+8]`).
  Strict RELOCATION_MATCH PASS (HEAD strict HEADER_POLICY); 176 / 176 instructions (evidence/CMP_005367f3.txt). Test: the HEAD test with
  the header names (prints `005367f3_TEST PASS`, the registered PassPattern). Self unchanged; Leaf line now the full symbol. No direct
  retail caller (vftable 0x012462E4 slot 1 only, evidence/retail_calls.txt).
- **0x0052C7E0 / 0x0054BA20**: DEF22's rows and tests unchanged (runs/us of agentDEF22), re-graded here: strict RELOCATION_MATCH PASS both
  (0x0052C7E0 40 / 40 instructions, evidence/CMP_0052c7e0.txt from this run's object).
- **TABLE_CHANGES** (3 deletes; each witness is a row of this run and its only emitter) and **HAND_TABLE_CHANGES** (1 derived add,
  ?Update@CComponent@NUISystem@@UAEXM@Z -> 0x00531EC0, witness 0x005334A0 slot 1): as DEF22; evidence/SLOTS.txt re-derived at this HEAD
  (HEAD CONFLICT x2; after the deletes NEW for 0x00531EC0 and SELF for 0x0054BA20; BOUND with the add).
- **/Os-owner record for the one gained copy** (DEBT.tsv): 1. owner: `??0_List_iterator_base@std@@QAE@PAU_List_node_base@1@@Z` is retail
  0x0041C780, landed (MATCH, Leaf = this symbol). 2. census (evidence/CENSUS.tsv, catalog flags via recheck): this row's 14-byte copy
  (symeq b9cc693a8447) is already emitted by landed 0x0053B321 CList::RemoveChild and 0x005A29F4; the owner's 11-byte form (327cce2e4227) by
  0x0041C780, 0x0053A0A1, 0x0054AC90, 0x005B6A66. 3. link (evidence/LINK.txt, VC7.1 3077 link.exe): retail order {0x0041C780, 0x005367F3,
  0x0053B321, 0x005A29F4} keeps the owner copy; reversed keeps a 14-byte one; 0 LNK2005. 4. pk (evidence/PK.txt): HEAD 0 NEQ; new 1 NEQ
  (this copy, not leaf-referenced); 0x0052C7E0 / 0x0054BA20 0 / 0.
- relsym 0 problems; no ??_7 emitted by any of the three objects (vtgate / vtgate2 nothing to check).
- Post-land sandbox (evidence/RECHECK_callers_postland.txt): worktree + runs/us + runs/sg rows/tests + the after-tables (incl. the HAND add):
  the 21 retail callers of 0x0052C7E0, 0x0052C7E0 itself, 0x00531EC0 and 0x0047E196 re-graded with catalog flags: 24 RELOCATION_MATCH PASS,
  0 RELOC_CONFLICT (at HEAD tables 0x0052C7E0 warns RELOC_CONFLICT on the line TABLE_CHANGES deletes).
- EXPECTED_MOVES (gen/mkafter.py + trk.py + moves.py, after this run's tables incl. HAND add): 0x00531EC0 split_fixable -> agree_pdb,
  0x0052C7E0 split_pdb_multi -> agree_pdb, 0x0054BA20 agree_unverified -> agree_pdb. No relabel (catalog names are right).
- land_check pre: stops only at the claim line (coordinator's); the rest (holds, results, stale) PASS (evidence/land_check_*.txt).
