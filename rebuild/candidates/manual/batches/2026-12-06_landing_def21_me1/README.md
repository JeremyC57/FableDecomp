# Landing DEF21 (2026-12-06): the CComponent ctor / dtor unit with its /Os map owners (me1, me2, cc), fc, tp

| record | rows | kind |
|---|---|---|
| this (me1) | 0x0042A1B6 made-up `?BuildTreeArray@Tree@@QAEXPAUNode@@@Z` -> STLport `?_M_erase@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@...` (fable_map.h + NUISystem_CUIState.h, explicit instantiation, `optimize("s")`, 45 bytes = retail); TABLE_CHANGES 1 delete | respell |
| `..._def21_me2` | 0x0042ABE1 clear, 0x0042B755 ~_Rb_tree, 0x0042BF35 `map()` onto the STLport spellings landed callers already bind there; TABLE_CHANGES 2 made-up binder deletes + the `_Rb_tree(comp, alloc)` binding of 0x0042B72B (witness 0x0042BF35) | respell x3 |
| `..._def21_cc` | DEF20's 0x00532D90 ~CComponent, 0x005334A0 CComponent(long), 0x00533720 CComponent(const CComponent&) off the VPAD placeholder models onto engine/NUISystem_CComponent.h (4 add-only opt-ins incl. `FABLE_RETAIL_NUISYSTEM_CUIINTERFACE_INLINE_DTOR`); TABLE_CHANGES deletes the three row-local `CRetailTree` eraser binders; HAND_TABLE_CHANGES 7 slot adds; R-LINKORDER-1 for template copies, DEBT.tsv | port x3 |
| `..._def21_fc` | 0x0052F140 `?RemoveChild@CComponent@@QAEXH@Z` -> `?FakeChildDying@CComponent@NUISystem@@UAEXPAV12@@Z` (slot 89), 0x0052E710 ChangeState UAEXK (slot 48), 0x0052E840 ProcessChangeState (slot 58); Ego_r + FableWin | respell x3 |
| `..._def21_tp` | 0x0052EEC0 GetTargetRelativeRenderPosition off its `_quarantine` / member-pointer-union model onto NUISystem_CComponent.h, QBE -> UBE (slot 122) | port |

Coordinator checks: NUISystem_CComponent.h base unchanged since DEF20 / DEF21's worktree (6f1b1ad560); the diff adds 35 lines inside new `#ifdef`s
(hdrcheck2 default and every macro `=same`; DEF20's 736-includer preprocess compare, re-checked by DEF21). land_check pre PASS x5. Land:
me1 1, me2 3, fc 3, tp 1; cc first landed 0, because its RESULTS.tsv still carried DEF20's `HELD` verdicts (kept as RESULTS_agent_HELD.tsv);
DEF21's re-grade (evidence/grade_new_st.txt: strict RELOCATION_MATCH PASS x3) was checked and the verdicts set to ACCEPT, then cc landed 3.
pk 0 NEQ for me1 / me2 / fc / tp. cc: 25 findings (24 NF532-4 gained copies at a table address, 1 R524-1 reachable), every one of them one of
the 11 DEBT.tsv symbols (each with its /Os owner row and the EQ definers in the build). Witness OK x5. Derived lines applied: the me2 / cc
NF501 `_M_erase` binding of 0x0042A1B6 and 5 CComponent slot lines for this landing's own selves (0x0052E710, 0x0052E840, 0x0052EEC0,
0x0052F140, 0x00533B30 GetCurrentState), each manifest name checked, `??_E` skipped. Hand step: tp carried no relabel.tsv, so 0x0052EEC0's
manifest module read `_global`; relabelled to NUISystem::CComponent. Tracker exactly the 8 expected moves (agree_pdb 33,608, agree_std 5,472).

## The cc ruling (landing_def20_cp) satisfied
1. Owner: 0x0042A1B6 landed under its STLport spelling at retail's 45 bytes (me1), with clear / ~_Rb_tree / map() (me2); folding check: the
   only retail callers are itself, clear 0x0042ABE1 and ~CComponent (call at 0x005330EA), each typing `map<unsigned long, CUIState>`.
2. Record (cc/AGENT_README.md, evidence/): retail's ~CComponent calls 0x0042A1B6, in the 0x0042xxxx /Os block outside the CComponent unit;
   census over 296 landed rows (me1/evidence/CENSUS.tsv: 0x0041E6D3 already defines all five symbols symeq-identical to retail's /Os bytes,
   so DEF20's "4 new copies" was wrong); a real VC7.1 3077 link (cc/evidence/LINK.txt) in retail object order keeps the owners' 45 / 41 / 23 /
   25-byte copies, and the reversed order (control) keeps cc's; one DEBT line per NEQ copy. The one leaf-referenced NEQ (the dtor's 51-byte
   `_M_erase`) is that DEBT line; the linked image keeps the owner's 45-byte copy.

## Open (`PRIORITY def22`)
0x0042B72B `_Rb_tree(comp, alloc)` self (made-up `?CTexture_InitEmpty_56bytes@...`, NAME_FIXES; its respell pulls 0x0042AC52's binder);
0x0042B755 stays split_unknown until 0x0053CB7F's made-up binder is respelt; 0x00531BA0 AddPositionChild, 0x00531EC0 Update; DEF19's held
0x00530F30 / 0x00531000 / 0x0054E980 (the same /Os-owner recipe); 0x0043F230; 0x0067CF40; campaign run 3; the Ego_d default path in
NUISystem_CScrollingViewport.h; 0x0062A180.

Worktree HEAD at hand-back 6f1b1ad560; landed on a97a0180b1.
