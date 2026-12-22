# TREE_ERASE_4: seventeen homes of the shared STLport headers: eight _Rb_tree chains and four list members
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 0042fe07 ?_M_erase@?$_Rb_tree@KU?$pair@$$CBKK@std@@U?$_Select1st@U?$pair@$$CBKK@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKK@std@@@2@@Z. bound so by landed 004317d0 005541e0 009cda70 00a8b990 00aca0c0.
- 00430046 ?clear@?$_Rb_tree@KU?$pair@$$CBKK@std@@U?$_Select1st@U?$pair@$$CBKK@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@QAEXXZ. bound so by landed 004312b4 00432a35.
- 004301f3 ??1?$_Rb_tree@KU?$pair@$$CBKK@std@@U?$_Select1st@U?$pair@$$CBKK@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@QAE@XZ. same tree: calls clear 00430046 and frees the header (read).
- 004857e0 ?_M_erase@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCWideString@@_N@std@@@2@@Z. same tree as 00485aef, whose _M_erase it is (read); destroys the key with ~CWideString 0099b510.
- 00485aef ?clear@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@QAEXXZ. bound so by landed 004804de 004830a1 00485e45 005958f5.
- 004e35d4 ?_M_erase@?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@Z. same tree as 004e4108; destroys the value with the landed ~pair 004dd728.
- 004e4108 ?clear@?$_Rb_tree@JU?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@U?$_Select1st@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@2@@std@@QAEXXZ. bound so by landed 005b6a2d.
- 004506c0 ?_M_erase@?$_Rb_tree@W4EHeroTrainableStatType@@U?$pair@$$CBW4EHeroTrainableStatType@@J@std@@U?$_Select1st@U?$pair@$$CBW4EHeroTrainableStatType@@J@std@@@3@U?$less@W4EHeroTrainableStatType@@@3@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@J@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EHeroTrainableStatType@@J@std@@@2@@Z. bound so by landed 00450e92.
- 004dba86 ?clear@?$_Rb_tree@W4EOpinionAttitudeType@@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@U?$less@W4EOpinionAttitudeType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@@std@@QAEXXZ. bound so by landed 004e99ae 004ecdac; its callee 004da360 is landed as this tree's _M_erase.
- 004dd3ee ??1?$_Rb_tree@W4EOpinionAttitudeType@@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@U?$less@W4EOpinionAttitudeType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionAttitudeType@@M@std@@@3@@std@@QAE@XZ. same tree: calls clear 004dba86; its caller 004e26f1 is ~CShopDef, members AttitudeBuyPriceMultiplier and AttitudeSellPriceMultiplier (Ego_r).
- 00cd3699 ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ. bound so by landed 00cbfb7d; its callee 00cd344a is landed as this tree's _M_erase.
- 005cc0cb ?erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@J@std@@@4@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@J@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@J@std@@@2@@2@@Z. bound so by landed 005cc292.
- 005d8417 ?erase@?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$_Select1st@U?$pair@$$CBKJ@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBKJ@std@@U?$_Nonconst_traits@U?$pair@$$CBKJ@std@@@2@@2@@Z. bound so by landed 005d8561.
- 004cc220 ??1?$_List_base@PAVCTCBase@@V?$allocator@PAVCTCBase@@@std@@@std@@QAE@XZ. T from its caller 01229260, the atexit destructor of CTCBase::GlobalUpdateTCs. ~_List_base, not ~list: the 62-byte body is the base destructor (proofs in LISTDTOR/SHEET.md).
- 007e6dc0 ??1?$_List_base@W4EOracleMinigameInput@@V?$allocator@W4EOracleMinigameInput@@@std@@@std@@QAE@XZ. T from its caller 007e7030 ~CTCOracleMinigame. ~_List_base for the same reason.
- 0053caa0 ??$_M_insert_dispatch@U?$_List_iterator@U?$pair@JJ@std@@U?$_Const_traits@U?$pair@JJ@std@@@2@@std@@@?$list@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEXU?$_List_iterator@U?$pair@JJ@std@@U?$_Nonconst_traits@U?$pair@JJ@std@@@2@@1@U?$_List_iterator@U?$pair@JJ@std@@U?$_Const_traits@U?$pair@JJ@std@@@2@@1@1ABU__false_type@1@@Z. element pair<long,long>: 0053852b calls the same insert 0053ca7b by its pair<long,long> name, and the caller 0053cb02 is only used by the copy constructor 0053cb20 of list<pair<long,long> >.
- 005794c3 ??$_M_insert_dispatch@U?$_List_iterator@JU?$_Const_traits@J@std@@@std@@@?$list@JV?$allocator@J@std@@@std@@QAEXU?$_List_iterator@JU?$_Nonconst_traits@J@std@@@1@U?$_List_iterator@JU?$_Const_traits@J@std@@@1@1ABU__false_type@1@@Z. element long: callee 0042ab33 is landed as list<long>::insert, and the caller 00706b50 uses list<long>.
## Rows to edit (17, all homes; symbols and opt-ins: rows.tsv; drafts: src/<address>.cpp, NOT compiled)
- 0042fe07: explicit instantiation of the shared size-mode _M_erase (draft in src/, form of landed 004507a1 / 00578fa1); strong -> pick-any. 10 blocks of the link list
- 00430046: explicit instantiation of the size-mode clear (draft in src/, form of landed 004db748 / 005bac05); strong -> pick-any
- 004301f3: explicit instantiation of the size-mode ~_Rb_tree (draft in src/, form of landed 005bb090); strong -> pick-any. only reached from unwind code behind 0043024e
- 004857e0: explicit instantiation of the shared size-mode _M_erase (draft in src/, form of landed 004507a1 / 00578fa1); strong -> pick-any. the value destructor must stay the direct call ~CWideString 0099b510 on node +0x10 (read)
- 00485aef: explicit instantiation of the size-mode clear (draft in src/, form of landed 004db748 / 005bac05); strong -> pick-any
- 004e35d4: explicit instantiation of the shared size-mode _M_erase (draft in src/, form of landed 004507a1 / 00578fa1); strong -> pick-any. retail calls ~pair 004dd728 (read), which landed 005bbfd6 also does with these opt-ins
- 004e4108: explicit instantiation of the size-mode clear (draft in src/, form of landed 004db748 / 005bac05); strong -> pick-any
- 004506c0: explicit instantiation of the shared size-mode _M_erase (draft in src/, form of landed 004507a1 / 00578fa1); strong -> pick-any. not in the link list, one respell; it carries the same stand-in self as 004857e0 and 004e35d4
- 004dba86: explicit instantiation of the size-mode clear (draft in src/, form of landed 004db748 / 005bac05); strong -> pick-any. _M_erase 004da360 is landed under the right name
- 004dd3ee: explicit instantiation of the size-mode ~_Rb_tree (draft in src/, form of landed 005bb090); strong -> pick-any. the maps are CShopDef::AttitudeBuyPriceMultiplier / AttitudeSellPriceMultiplier (Ego_r), read at caller 004e26f1
- 00cd3699: explicit instantiation of the size-mode clear (draft in src/, form of landed 004db748 / 005bac05); strong -> pick-any. _M_erase 00cd344a is landed under the right name and must not be emitted here (its body needs inline_recursion)
- 005cc0cb: explicit instantiation of erase(iterator) with the visible body (draft in src/; same text as landed 005bbaf9 / 00579d55); strong -> pick-any
- 005d8417: explicit instantiation of erase(iterator) with the visible body (draft in src/; same text as landed 005bbaf9 / 00579d55); strong -> pick-any
- 004cc220: explicit instantiation of the shared ~_List_base (draft in src/, form of the LISTBASE_1 homes); strong -> pick-any. taken over from HDR_MISC, see SHEET.md
- 007e6dc0: explicit instantiation of the shared ~_List_base (draft in src/, form of the LISTBASE_1 homes); strong -> pick-any
- 0053caa0: explicit instantiation of the shared _M_insert_dispatch (draft in src/, form of landed 0042b4c3, whose 48 bytes are equal but for the call); strong -> pick-any. element pair<long,long>: caller 0053cb02 is the range insert of the list copy constructor 0053cb20, and 0053852b calls the same insert 0053ca7b by its pair<long,long> name
- 005794c3: explicit instantiation of the shared _M_insert_dispatch (draft in src/, form of landed 0042b4c3, whose 48 bytes are equal but for the call); strong -> pick-any. ONLY AFTER TREE_BUILDING: until that kit lands, 00513b60 has this name as its self
## Callers: none is edited
- bind the right name already: 004312b4 004317d0 00432a35 00450e92 004804de 004830a1 00485e45 004e99ae 004ecdac 005541e0 005958f5 005b6a2d 005cc292 005d8561 009cda70 00a8b990 00aca0c0 00cbfb7d
- alias, leave (their stand-in name belongs to no other row and no object defines it): 006301a0 (of 0042fe07) 004e6df5 (of 004e4108) 004e26f1 (of 004dd3ee) 00e2a900 (of 00cd3699) 007e7030 (of 007e6dc0) 0053cb02 (of 0053caa0) 00579786 (of 005794c3) 00706b50 (of 005794c3)
- 00cff9a0 (of 00cd3699) and 01229260 (of 004cc220) bind a map::clear / ~list spelling that other landed objects define. They link to that copy. Leave them.
## Order and dependencies
- 005794c3 WAITS FOR TREE_BUILDING. At this commit 00513b60 still has the wanted name as its self; TREE_BUILDING renames 00513b60 to the CThingAICreature* instance. If TREE_BUILDING has not landed, build the other 16 rows and leave this one out.
- Inside the kit: _M_erase, then clear, then ~_Rb_tree. No other outside dependency.
- 0042fe07 and 00430046 are taken out of HDR_QUADRIC, 004cc220 out of HDR_MISC (notes are in both sheets). 006301a0 stays with HDR_QUADRIC; it does not have to change for this kit.
- 00e2a900 stays with MAP_CLEAR_CUTSCENE and 00cbfb7d with TREE_ERASE_3. Neither is needed here.
## Fallbacks
- 005cc0cb, 005d8417: if the instantiation differs, take the text of landed 005bbaf9 and change only the key and value types.
- 004e35d4: if ~pair is expanded instead of called, declare the pair destructor only, by the way landed 005bbfd6 gets its call.
- 0053caa0, 005794c3: if `y` off is not wanted by the bytes, compare with landed 0042b4c3 first; retail has the same frame (read).
## Settled, do not decide again
- An explicit instantiation of a shared-header template is pick-any and outside rule 3.
- Definers of the new names: compare.tsv. Copies that differ do not block the link. The size-mode copies these homes emit are their own bodies.
- A self name only makes the alias table work when one address has it, so every home of a stand-in family needs its own. 004506c0 is here for that reason: it shares its present self with 004857e0 and 004e35d4.
## Read or inferred
- Read: call sites, bindings, retail bytes of the two inserts (48 bytes, equal to 0042b4c3 but for the call), object indexes of 05:42. Inferred: that the drafts give the landed siblings' bytes; the alias rule is taken from the brief.

STATUS: READY TO TRY (compile the 17 drafts; 005794c3 only after TREE_BUILDING)
CHECKED AT 5af3fec296
