# Landing DEF25 (2026-12-06): rm (COpinionReactionManagerDef::operator= unit) and sl (CScrollableList::ProcessEvent)

| record | rows | kind |
|---|---|---|
| this (rm) | 0x0067CE50 COpinionReactionManagerDef::operator= fully onto engine/COpinionReactionManagerDef.h (compiler-generated assignment, the 0x004F914A / 0x00631720 form; STLP vector / list assignment declared only), as landing_def24_p5 ruling 2 required; its three map trees 0x0067D030 / 0x0067D190 / 0x0067D2F0 respelt from `CRetailTree_*` stand-ins to STLport `_Rb_tree<EOpinionReactionType,...>::operator=` (0x004E99AE's explicit-instantiation form, 75 / 75 each); TABLE_CHANGES 11 deletes incl. the 0x0067CF40 `??4CReactionMatchList` binder; relabel x3 | port + respell x3 |
| `..._def25_sl` | 0x00555CF0 CScrollableList::ProcessEvent onto the shared headers (0x00549440's form), self `UAEXH` -> `?ProcessEvent@CScrollableList@NUISystem@@UAEXW4EEvent@2@@Z` (Ego_r + FableWin); add-only `FABLE_RETAIL_CSCROLLABLELIST_PROCESSEVENT` (size assert pinned) and `FABLE_RETAIL_CREDEFINERLIST_CANACCEPTCHANGES`; TABLE_CHANGES deletes the made-up `?ProcessEvent@Observer@NUISystem@@UAEXH@Z` binder of 0x0052E830, a made-up GetUserProfileManager line and the wrong-namespace `?Save@CUserProfileManager@NUISystem@@QAEXXZ` | port |

Coordinator checks: header bases unchanged since the agent's worktree (13f2ab7337); diffs add-only in new `#ifdef`s; hdrcheck2 `=same`; includer
proofs 14 + 8, 0 differ. land_check pre PASS x2; land 4 + 1, 0 held. pk: rm 0 NEQ; sl's 3 NEQ list copies (size 0x0042B707, erase 0x0053C7B9,
pop_front 0x0053C7D9) are identical in HEAD's object (RN564-2 debt). Witness OK x2; derived: rm's 5 NF501 adds (the three `_Rb_tree`
operator=, the list operator= -> 0x0067CF40, the vector operator= -> 0x0067D450; witness 0x0067CE50), each the target's own spelling. Tracker
exactly the 10 expected moves (agree_pdb 33,640, agree_std 5,484). No rulings were needed.

## Header request
**Granted to DEF26: engine/C2DVector.h, add-only**, for 0x00531BA0's last sum (an operator+ / named member form that computes Y first and X
without the RHS copy, usable with FABLE_RETAIL_C2DVECTOR_ADD_COPY_RHS_X_PASS23 in one TU). It is in no lane's set and not in BRIEF_BEH31's.

## Open (`PRIORITY def26`)
0x00531BA0 (with the C2DVector.h grant); campaign run 3's `g_ListRegistry` cascade (0x00536A30 / 0x0053B7F0 with 0x0053C8D0 std::find and
0x0053C7B9 list erase respelt in the same unit); 0x00556540 CanAcceptChanges and the 0x013B8AC4 static `?PRedefinerList@CRedefinerList@NUISystem@@1PAV12@A`
(Ego_d, one PDB set; three made-up emitters); run 4's 0x0047E07F; run 5's 0x0056BE00 / 0x00625ED0; 0x0062A180 and the CWorld rows.

Worktree HEAD at hand-back 13f2ab7337; landed on 1447a89755.
