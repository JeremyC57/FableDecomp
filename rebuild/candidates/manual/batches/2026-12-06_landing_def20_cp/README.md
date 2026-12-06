# Landing DEF20 (2026-12-06): cp (0x00537956 CList::ChangePosition with DEF19's held cp); cc held

| record | rows | kind |
|---|---|---|
| this (cp) | 0x00537956 `?ChangePosition@CList@NUISystem@@...` off its row-local model onto NUISystem_CList.h / NUISystem_CUIDef.h / CDefPointer.h (slot names LoadAndReturnDef 108, CanMove 110, ComputeChildrenVisibility 185, ComputeScrollBarPosition 186, ComputeScrollBarZoom 187 from CList vftable 0x012462E4; `CUIDef::UseViewArea` +0x220), its base call now the virtual `CComponent::ChangePosition`; 0x0052E9C0 QAE -> `?ChangePosition@CComponent@NUISystem@@UAEXABVC2DVector@@M_N@Z` and 0x0055B9F0 QAE -> UAE (Ego_r + FableWin; DEF19's cp, ruling 1 there). TABLE_CHANGES deletes the QAE binder (no other emitter); HAND_TABLE_CHANGES adds the slot-31 line (witness 0x0053E950) | port + respell x2 |

Coordinator checks: no header changed. land_check pre PASS; land 3, 0 held; the HAND line applied. pk 0 NEQ; witness OK (no new derived
line: the leaf-call pair from 0x00537956 / 0x0055B9F0 is the HAND line). Tracker exactly the 2 expected moves (0x0052E9C0 split_unknown ->
agree_pdb, 0x0055B9F0 agree_unverified -> agree_pdb; agree_pdb 33,589). 0x0052E9C0 went straight to agree_pdb as DEF19 ruling 1 wanted.

## Ruling on RULINGS_NEEDED.tsv (cc: 0x00532D90 ~CComponent, 0x005334A0 / 0x00533720 CComponent ctors)
**Held; not debt.** Of the 10 gained STLport `map<unsigned long, CUIState>` copies, 6 are symeq-identical to copies landed rows already emit
(NF532-4 waiver holds), but 4 are new, and `_M_erase` (0x0042A1B6: 51 bytes v retail's 45) is called directly by ~CComponent, so the
leaf-referenced NEQ rule (RN-W2B-1) holds the unit. The recipe, as R-LINKORDER-1 for template copies:
1. Land the retail owner of 0x0042A1B6 first, under its STLport spelling (`_Rb_tree<unsigned long, pair<const unsigned long, CUIState>,
   ...>::_M_erase`, from the matched leaf relocation, NAME_FIXES), graded with the catalog's /Os flags so its copy equals retail's 45 bytes;
   check the address carries no second map instantiation (identical-code folding) by the table's multi-target lines and a retail call scan.
2. Then cc with a record of: retail's ~CComponent calls 0x0042A1B6, which lies in that earlier /Os unit and not in the CComponent unit's span;
   the definer census of the 4 new copies; a real VC7.1 link in retail object order that picks the /Os copy; the post-land pk. One DEBT line
   per NEQ copy that remains, with its owner row.
If the /Os owner cannot match, cc stays held.

## Name fixes
0x0052F140's landed self `?RemoveChild@CComponent@@QAEXH@Z` -> `?FakeChildDying@CComponent@NUISystem@@UAEXPAV12@@Z` (slot 89; Ego_r +
FableWin) and 0x0042A1B6's made-up `?BuildTreeArray@Tree@@QAEXPAUNode@@@Z` (recipe step 1) are queued `PRIORITY def21`.

Worktree HEAD at hand-back 3b0b513016; landed on 47dbacaa66.
