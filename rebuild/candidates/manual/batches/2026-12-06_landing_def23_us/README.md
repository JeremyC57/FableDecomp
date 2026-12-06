# Landing DEF23 (2026-12-06): us (CList::Update unit), sg (SaveGame LNK2005 fix), sd (UI-state map ??_G), rt (map tree ctors)

| record | rows | kind |
|---|---|---|
| this (us) | 0x005367F3 CList::Update onto NUISystem_CList.h / NUISystem_CUIDef.h / CDefPointer.h (ChangePosition 0x00537956's form; GPreviousSelected as the Ego_d protected-static `1V` through FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT; HEAD strict HEADER_POLICY, now strict RM); DEF22's 0x0052C7E0 CChangingStateComponent::Update port and 0x0054BA20 CSlider::Update respell; TABLE_CHANGES 3 deletes; HAND slot add `?Update@CComponent@NUISystem@@UAEXM@Z` -> 0x00531EC0 (witness 0x005334A0) | port x3 |
| `..._def23_sg` | 0x0047E196 CTCInGameMenu::SaveGame no longer defines a strong `vector<CComponent*>::erase`; the call binds the shared erase owned by 0x00485468 (row bytes unchanged; at HEAD a real link gave LNK2005 x2 / LNK1169, now 0) | port |
| `..._def23_sd` | 0x0053CB7F made-up `AutoTinyScalarDestructor` -> `??_G?$map@KVCUIState...QAEPAXI@Z` (FableWin, one PDB set), from fable_map.h with FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY (as 0x004ADDF0); TABLE_CHANGES deletes the made-up binder of 0x0042B755 | respell |
| `..._def23_rt` | 0x0042B72B `_Rb_tree(comp, alloc)` and 0x0042AC52 `_Rb_tree_base(const allocator&)` for the CUIState map, explicit /Os instantiations of fable_map.h; TABLE_CHANGES deletes the made-up `?Allocator_Alloc_56bytes@@YGXK@Z` | respell x2 |

Coordinator checks: no header changed. land_check pre PASS x4; land 3 + 1 + 1 + 2, 0 held; the HAND line applied. pk: sg / sd / rt pass (sg's 2
NEQ debt lines are NEQ in HEAD's object too); us one finding, `??0_List_iterator_base@std@@...` (14 v 11, not leaf-referenced), its DEBT.tsv
line (/Os owner 0x0041C780 landed MATCH; landed 0x0053B321 / 0x005A29F4 emit the identical copy; retail-order link keeps the owner's copy,
evidence/LINK.txt). Witness OK x4; derived: rt's NF501 `_Rb_tree_base` binding of 0x0042AC52 (witness 0x0042B72B) applied; sg's only kept
slot line was a `??_E` (skipped). sg's vtgate2 BAD on the `??_E` of CActionParam / CActionParamSLONG is identical at HEAD (evidence/VTGATE2.txt).
Tracker exactly the 7 expected moves (agree_pdb 33,625, agree_std 5,476). No rulings were needed: us lands under landing_def22_er ruling 1
(CList::Update ported first) and sg under ruling 2.

## Open (`PRIORITY def24`)
0x00531BA0 AddPositionChild (held: 226 v 227, one `fxch`; agent HELD.tsv has next steps); 0x013B8A98's two wrong spellings in landed rows
(0x0053A0A1 public `2V`, 0x0053673B made-up `g_ComponentList`; right: the protected `1V`); 0x0043F230; 0x0067CF40; campaign run 3; the Ego_d
default path in NUISystem_CScrollingViewport.h; 0x0062A180.

Worktree HEAD at hand-back 09e414abce; landed on 712c26e952.
