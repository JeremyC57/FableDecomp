# TREE_ERASE_3: two trees under one name: map<long, CCharString> (00451b4b) and map<int, CCharString> (00cd29f0)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00451b4b ?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBJVCCharString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pa. Landed 00466152 and 00472896 bind this tree's clear 00453607 by its full name; ~CProfileManager (IDToProfileName) and ~CCreatureActionBase (CutSceneEvents) call it directly; both members are map<long, CCharString> in Ego_r.
- 00453607 ?clear@?$_Rb_tree@JU?$pair@$$CBJVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBJVCCharString@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@2@@std@@QAEXXZ. Bound under this name by landed 00466152 and 00472896 (read).
## Rows to edit (10; symbols, drafts and opt-ins: rows.tsv)
- 00451b4b (home): explicit instantiation of the shared size-mode _M_erase (draft in src/); it calls the pair's ??_G at 004509D9, SR22's home
- 00453607 (home): explicit instantiation of the shared size-mode clear (draft in src/)
- 009f9020: local _Rb_tree gets the missing _KeyOfValue parameter (draft in src/); this also gives 0043020A its right name
- 00693ef0: replace SRbTreeNodeBase and CCutSceneEventMap by the STLport-shaped local tree (draft in src/); no code change meant
- 00cd2ddc: key long -> int in the landed text (draft in src/): the map<int, CCharString> tree
- 00cd29f0: key long -> int in the landed text (draft in src/); released by A. Its copy of the pair's ??_G then is the one of 00CD22C0
- 00cd3211: key long -> int in the landed text (draft in src/); released by A. Its caller 00CBFB7D already binds the <int> name
- 00cd22c0: compiler-generated ??_G of pair<const int, CCharString>, form of landed 004DBE39 (draft in src/); released by A
- 00cbfb7d: one opt-in before stlport/fable_map.h: `#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY`. Names are right at HEAD, but the object emits its own _M_erase<int> of 55 bytes; retail 00CD29F0 has 129 (measured from the object on disk). With the respelling that copy would be a differing copy of a landed home. Its ??_G, clear and ~_Rb_tree copies are EQUAL to 00CD22C0 00CD2DDC 00CD3211 (measured)
- 0062ebc0: add `#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY` and `#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY` (as the landed cut-scene cast-map rows do): the leaf calls neither destructor (read: its call list), but the object emits speed copies of ~map, ~_Rb_tree, clear and _M_erase that differ from the size-mode homes
## Header edits
- none
## Settled, do not decide again
- One spelling, two trees at HEAD: 00453607 / 00451B4B is <long>, 00CD2DDC / 00CD29F0 / 00CD3211 / 00CD22C0 is <int>. Decided, account A agrees and has released the three rows.
- Evidence 1 (read, retail bytes of RunCutsceneMacro 00CBFB7D): one stack object, [ebp-0Ch], goes to the constructor 00CD365E (00CBFD90), to operator[] 00CD3A16 (00CC0032, 00CC00AA), to PlayCutsceneSound 00CBF7FE (`lea ecx,[ebp-0Ch]` at 00CC070B) and to the destructor 00CD3211 (00CD1E91). 00CD3211 calls 00CD2DDC, that calls 00CD29F0, that calls 00CD22C0; none of the first three has another retail caller except the ~map thunk 00CD3677.
- Evidence 2 (PDB): ?PlayCutsceneSound@@YIXAAV?$map@HVCCharString@@U?$less@H@std@@..@std@@H@Z stands in Ego_r, Ego_d and FableWin; ~map<int, CCharString> and operator[] <int> in Ego_r and FableWin. So the object is map<int, CCharString>. The declaration in our 00CBFB7D source (line 307, `std::map<int, CCharString> sounds;`) agrees, but it is our text and not the proof.
- Evidence 3 (read): the two _M_erase bodies differ (00CD29F0 129 bytes, recursion expanded twice; 00451B4B 55 bytes). One pick-any name has one address, so they cannot share a name. The <long> name of 00CD29F0 at HEAD has no source.
- ONE KIT: all ten rows together. No smaller part is safe: 00CD2DDC without 00453607, or 00CD29F0 without 00451B4B, leaves a caller bound to the name of the other tree.
## Read or inferred, other groups
- 00CBFB7D, inferred: the leaf calls no _M_erase itself (read: only clear, ~_Rb_tree and ~set of its object do), so the opt-in should not move its bytes. Second try if it does: `#pragma inline_recursion(on)`, the pragma of 00CD29F0 and 00CD344A. PLACEMENT_2 edits other lines of the same row: whichever lands second keeps this define.
- Then GLOBALDEF_DTORS (SR22) is free: its 004543AF and 004509D9 need the <long> destructor and ??_G names that 00CD3211 and 00CD22C0 give up here. 00451B4B already calls 004509D9 by that name.
- In the three keyed drafts only type names change: int and long give the same code. The comment `Leaf` and the prose follow.
- 00CD26A0 (`push 0 ; call 00CD22C0 ; ret`, an _Destroy helper) has no landed row and no reference.
- 00CD365E (map constructor, right name bound, its own self `map_T_00cd365e`) stays with A; ask for ??0?$map@HVCCharString@@..@std@@QAE@XZ there.

STATUS: READY TO TRY (compile 10 rows in one kit; 00cbfb7d is the 74,778-byte RunCutsceneMacro)
