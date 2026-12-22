# TREE_ERASE_2: tree members whose clear / destructor / callers are free: weapon trails, date map, front-end screens, trainable stats
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 004da306 ?_M_erase@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std. T: CWeaponDef::WeaponTrails (Ego_r layout); landed 004E9156 binds this tree's clear 004DB9EC by its full name; the clear calls this address.
- 004db9ec ?clear@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@. Landed 004E9156 binds exactly this name here (read).
- 00593795 ?_M_erase@?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVC. Landed ~_Rb_tree 005940D5 binds clear 00593B99 by its full name; that calls this address.
- 00593b99 ?clear@?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDat. Landed 005940D5 binds exactly this name (read).
- 0059271d public: void * __thiscall std::pair<class CDateAndTime const, class CWideString>::`scalar deleting dtor'(unsigned int). 0x1C bytes, then a CWideString destroyed by ~CWideString 0099B510 (read); called by 00593795 on the node value.
- 0059ad64 ?_M_erase@?$_Rb_tree@W4FRONTEND_SCREEN@@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4FRONTEND_. Only caller, landed clear 0059AF2A, already binds this name (CFrontEndManager::m_mapScreens, Ego_r).
- 004506ed ?_M_erase@?$_Rb_tree@W4EHeroTrainableStatType@@U?$pair@$$CBW4EHeroTrainableStatType@@M@std@@U?$_Select1st@U?$pair@$$CBW4EHeroTrainableStatType@@M@std@@@3@U?$less@W4EHeroTrainableStatType@@@3@V?$alloca. Landed ~CCreatureDef 006768F0 already binds this name; 0046230E and 00466889 bind its clear 00450EDF by name.
- 00450edf ?clear@ of the same stats tree as 004506ed. Landed 0046230E and 00466889 bind exactly this name here (read).
## Rows to edit (14; symbols, drafts and opt-ins: rows.tsv)
- 004da306 (home): explicit instantiation of the shared size-mode _M_erase (draft in src/, form of landed 004507A1 / 00578FA1); strong -> pick-any
- 004db9ec (home): explicit instantiation of the shared size-mode clear (draft in src/, form of landed 005BAC05); strong -> pick-any
- 00593795 (home): explicit instantiation of the shared size-mode _M_erase (draft in src/, form of landed 004507A1 / 00578FA1); strong -> pick-any; needs the pair name at 0059271D (same kit)
- 00593b99 (home): explicit instantiation of the shared size-mode clear (draft in src/, form of landed 005BAC05); strong -> pick-any
- 0059271d (home): pair<const CDateAndTime, CWideString> scalar deleting destructor, forced as in landed 005799FD by an explicit std::_Destroy instantiation (draft in src/); the local SWideRecord class and its helper leave
- 0059ad64 (home): explicit instantiation of the shared size-mode _M_erase (draft in src/, form of landed 004507A1 / 00578FA1); strong -> pick-any
- 004506ed (home): explicit instantiation of the shared size-mode _M_erase (draft in src/, form of landed 004507A1 / 00578FA1); strong -> pick-any
- 004dd36c: becomes the explicit instantiation of the size-mode ~_Rb_tree (draft in src/, form of landed 005BB090); self changes to that name
- 004e4aeb: replace the local CRetailTree model by the explicit instantiation of operator= (draft in src/, the form of landed 004E4C16)
- 00673dd0: keep the generated self (unreferenced in retail; map::clear is NOT free: 00466889 emits a 5-byte copy of that name). Only the callee changes: take the shared tree, self unchanged (draft in src/)
- 004e4b5e: same tree's _M_copy: explicit instantiation (draft in src/, the form of landed 004E4C89; it keeps optimize("y", off))
- 00450edf (home, caller of 004506ed): explicit instantiation of the size-mode clear (draft in src/); strong -> pick-any
- 004e3d4a (~CWeaponDef) and 004e493e (CWeaponDef::operator=): their stand-in struct CWeaponTrailMap (and CArrowTrailMap in the first) becomes the real std::map typedef, so the calls of 004dd36c, 004dd3ad and 004e4aeb take the tree members' names (rows.tsv)
## Header edits
- none; header text used as it is: stlport/fable_map.h _M_erase (no opt-in; the size pragma stands BELOW the includes, as in landed 005BAC05 and 0042A8BD)
## Settled, do not decide again
- Four independent parts (weapon trails 004da306 004db9ec 004dd36c 004e4aeb 004e4b5e 004e3d4a 004e493e; dates 00593795 00593b99 0059271d; screens 0059ad64; stats 004506ed 00450edf 00673dd0). Any part can be dropped alone.
- The clear, erase and destructor instantiations also emit each other as pick-any copies; all are size mode, so compare them with the homes built in this same kit (compare.tsv).
## Read or inferred, other groups
- Read: bytes, callers, bindings, landed twin sources. 005954AD (// Flags: /Os) is a size-mode row, so its copies of clear and _M_erase should be equal: compare only.
- CWeaponTrailGraphicSet: class spelling (V) and its opt-in FABLE_RETAIL_CWEAPONTRAILGRAPHICSET_CLASS come from landed 004E9156.

STATUS: READY TO TRY (compile 12 drafts and the two CWeaponDef rows)
CHECKED AT 5af3fec296 (SR23): sources of the edited rows unchanged; 00450edf is free now; 004dd3ad has landed, so 004e3d4a can be done; 004e493e was missing. 004517a4 (~_Rb_tree of the stats tree) stays with SR25.
