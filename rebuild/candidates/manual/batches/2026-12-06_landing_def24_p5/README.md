# Landing DEF24 (2026-12-06): p5 (0x013B8A98 protected spelling), pe (CList::ProcessEvent), lc (0x0043F230 / 0x0043FCD0), vd (header); rm held

| record | rows | kind |
|---|---|---|
| this (p5) | 0x0053A0A1, 0x0053B321, 0x00549440, 0x00555CF0, 0x0041E6D3 emit the protected Ego_d `1V` spelling of 0x013B8A98 instead of the public `2V` (FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT; non-CList rows through `CList::GetPreviousSelected()`; bytes unchanged); a 179-source census shows these were the only `2V` emitters, so TABLE_CHANGES deletes the `2V` line; relabel 0x00555CF0 `vfunc_1` -> ProcessEvent | rename x5 |
| `..._def24_pe` | 0x0053673B CList::ProcessEvent off its row-local model (made-up `g_ComponentList`, made-up `EEventType` self) onto NUISystem_CList.h / CManager.h / CUIDef.h / CDefPointer.h; add-only `FABLE_RETAIL_CMANAGER_GETRESTORING` (FableWin, one PDB set); TABLE_CHANGES deletes the `g_ComponentList` line | port |
| `..._def24_lc` | 0x0043F230 -> STLport `_List_base<CIntelligentPointer<const CThing>>::clear` (explicit instantiation); 0x0043FCD0 made-up `CActiveFile_OnReadFinished` -> the same list's `~_List_base`; TABLE_CHANGES deletes the made-up binder; relabel x2 | respell x2 |
| `..._def24_vd` | engine/NUISystem_CScrollingViewport.h: the Ego_d static `?PViewportListeningToMouse@CScrollingViewport@NUISystem@@1PAV12@A` is now the default path, the made-up extern `NUISystem::g_pActiveScrollingViewport` removed (DEF18's opt-in macro still accepted, changes nothing) | header |

Coordinator checks: header bases unchanged since the agent's worktree (eea6211a71); pe's diff add-only. land_check pre PASS x3; land 5 + 1 + 2,
0 held. pk: pe / lc 0 NEQ; p5's NEQ lines are all RN564-2 / debt lines identical in HEAD's objects. Witness OK x3; derived: the NF501
`SetStaticCast<CComponent>` binding of 0x0042A2DB (witness 0x0041E6D3; manifest name checked) applied; p5's three slot lines conflicted
(not applied). vd landed by hand (no rows): hdrcheck2 reports DIFF by design (the default path changes), and in its place all 9 landed
includers compile to identical code, relocations, symbols and non-debug bytes with the old and new header (evidence/OBJCMP3.txt); the removed
extern is named only in comments and has no table line. Tracker exactly the 3 expected moves (agree_pdb 33,630, agree_std 5,478).

## Rulings on RULINGS_NEEDED.tsv
1. **vd: the object proof replaces hdrcheck2 `=same`** for a header whose default path is meant to change: every landed includer's object is
   identical (code, relocations, symbols, non-debug bytes) with the old and new header.
2. **p5 may land; rm is held.** p5's two rows that stay strict HEADER_POLICY (0x00555CF0, 0x0041E6D3) change only the static's access
   spelling (`2V` -> `1V`), bytes unchanged: an R522-7 rename at HEAD's grade, as landing_beh28_uTF ruled. rm replaces 0x0067CE50's made-up
   list struct with the shared `std::list<CReactionMatch*>`, which changes the model's member types: a port, so 0x0067CE50 goes fully onto the
   shared headers first (landing_def22_er ruling 1).

## Open (`PRIORITY def25`)
rm (0x0067CE50 full port, then the 0x0067CF40 binder delete); 0x00555CF0's self `UAEXH` -> `UAEXW4EEvent@2@@Z` and its made-up `Observer`
base binder of 0x0052E830 (NAME_FIXES); 0x00531BA0; the rest of campaign run 3 (the `g_ListRegistry` line has two emitters, 0x00536A30 and
0x0053B7F0), run 4's 0x0047E07F, run 5's 0x0056BE00 / 0x00625ED0; 0x0062A180 and the CWorld rows.

Worktree HEAD at hand-back eea6211a71; landed on 19be25b621.
