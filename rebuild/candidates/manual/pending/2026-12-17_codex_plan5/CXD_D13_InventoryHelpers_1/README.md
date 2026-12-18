# CXD_D13_InventoryHelpers_1

Base: 5fc203b12f477b261d371ed4047b6007dff2ca87

## Scope

Twenty STLport name proposals. No row, header or oracle edits. No verified moves. All 20 passed decisions_check.py --pending against 319 ledger lines with 32 addresses in scope. LEFT.tsv records 21 unresolved cases. The module includes the three LTextTreeWalkThrough lookalikes because all three implement the same tree erasure template for separate maps.

## Evidence

The exact decorated spellings come from VC7.1 using the branch STLport declarations. The retail call chains, typed relocation records and field offsets are in DECISIONS.tsv. The probes check spelling only. The name of a preexisting untyped wrapper is not treated as evidence of its owner.

- The date map has separate tree and tree-base constructors. Its destructor visits the root, destroys the stored pair, then releases storage. The matching FRONTEND_SCREEN constructor chain has a different key and value type.
- The two list wrappers pass the sentinel as the insert position. Insertion before end appends. The typed 0058af10 bindings distinguish the string pairs from the component pointer pairs.
- The three forward-copy helpers pass a temporary dispatch tag and null distance argument to separately named random-access copies. The backward copy at 00592e2b remains open because the target has conflicting types.
- The 00594697 loop reaches 005930f3. The pair destructor binding from 00593924 agrees with the element layout and both callers.

## Dependencies

Rows reserved to P3 are 00450ff9, 00579ecc, 005939ee, 00593b03, 00593b1a, 005940d5, 00594803, 00594be8, 00594c10 and 0059b32a. The deleting destructor 00592701 is parked. Coordinate those callers before respelling. The proposals change neither their models nor the common STLport declarations.

## Additional address references

- 00450774  `?_M_erase@?$_Rb_tree@W4ECombatCreatureType@@U?$pair@$$CBW4ECombatCreatureType@@J@std@@U?$_Select1st@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@3@U?$less@W4ECombatCreatureType@@@3@V?$allocator@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@2@@Z`  
  std. 0046fa94 binds clear at 00450ff9. Its subtree erase for ECombatCreatureType to long takes a node pointer. VC7.1 spelling probe.
- 00579dce  `?_M_erase@?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EHeroAbility@@USExpSpendUndo@@@std@@@2@@Z`  
  std. 00577216 binds the tree clear at 00579ecc. It delegates subtree erase to this address for EHeroAbility to SExpSpendUndo. VC7.1 spelling probe.
- 00591f62  `??1?$pair@VCCharString@@V1@@std@@QAE@XZ`  
  std. 0058af10 -> 00593b03 -> 00593764 calls here at 00593778 to destroy the two CCharString fields at +4 then +0. VC7.1 spelling probe.
- 0059271d  `??_G?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@QAEPAXI@Z`  
  std. 005940d5 -> 00593b99 -> 00593795. The tree passes its pair at node +0x10 with scalar deletion flags. Wide string follows CDateAndTime at pair +0x1c. VC7.1 spelling probe.
- 0059299d  `??E?$_Rb_tree_iterator@U?$pair@$$CBJJ@std@@U?$_Nonconst_traits@U?$pair@$$CBJJ@std@@@2@@std@@QAEAAU01@XZ`  
  std. 006e75c0 walks CGameScriptInterface ScriptTimers at +0x3c. The mutable map<long,long> iterator is incremented in place at 006e7616. VC7.1 spelling probe.
- 00592d0a  `??$__copy_ptrs@PAUCContextSensitiveItem@@PAU1@@std@@YIPAUCContextSensitiveItem@@PAU1@00ABU__false_type@0@@Z`  
  std. The typed __copy at 0059266b matches the STLport fastcall overload for CContextSensitiveItem. Forwards pointers with a temporary random-access tag and null distance pointer. VC7.1 spelling probe.
- 00592d22  `??$__copy_ptrs@PAU?$pair@JJ@std@@PAU12@@std@@YIPAU?$pair@JJ@0@PAU10@00ABU__false_type@0@@Z`  
  std. The typed __copy at 0059269b matches the STLport fastcall overload for pair<long,long>. Forwards pointers with a temporary random-access tag and null distance pointer. VC7.1 spelling probe.
- 00592d68  `??$__copy_ptrs@PAVCFadeInFadeOutBase@@PAV1@@std@@YIPAVCFadeInFadeOutBase@@PAV1@00ABU__false_type@0@@Z`  
  std. The typed __copy at 005926ce matches the STLport fastcall overload for CFadeInFadeOutBase. Forwards pointers with a temporary random-access tag and null distance pointer. VC7.1 spelling probe.
- 005931b5  `?insert@?$list@PAVCEditBox@NUISystem@@V?$allocator@PAVCEditBox@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCEditBox@NUISystem@@U?$_Nonconst_traits@PAVCEditBox@NUISystem@@@std@@@2@U32@ABQAVCEditBox@NUISystem@@@Z`  
  std. 0058301a binds list<NUISystem::CEditBox*>::push_back at 005939ee. It delegates single insertion at 005939ff and supplies iterator result storage. VC7.1 spelling probe.
- 0059332f  `?_M_create_node@?$list@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@IAEPAU?$_List_node@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@ABU?$pair@PAVCComponent@NUISystem@@PAV12@@2@@Z`  
  std. Typed 00593b1a insert from 0058af10 delegates node construction at 00593b1e. A pair of NUISystem::CComponent pointers follows the two links. VC7.1 spelling probe.
- 00593351  `??0?$_Rb_tree_base@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@1@@Z`  
  std. 00594803 -> 00593b3f -> 00593351. Date/time and CWideString map. Tree base allocates its sentinel before the tree sets the links. VC7.1 spelling probe.
- 00593764  `?clear@?$_List_base@U?$pair@VCCharString@@V1@@std@@V?$allocator@U?$pair@VCCharString@@V1@@std@@@2@@std@@QAEXXZ`  
  std. 0058af10 binds the list base destructor at 00593b03. It calls here to destroy each pair of CCharString before releasing the sentinel. VC7.1 spelling probe.
- 00593795  `?_M_erase@?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@2@@Z`  
  std. Typed date/time tree destructor 005940d5 -> clear 00593b99 -> this subtree erase. Payload destruction at 0059271d. VC7.1 spelling probe.
- 00593b3f  `??0?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@@std@@QAE@ABU?$less@VCDateAndTime@@@1@ABV?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@1@@Z`  
  std. 0058f9bc binds the map<CDateAndTime,CWideString> constructor at 00594803. It calls its tree constructor here at 00594812. VC7.1 spelling probe.
- 00593b99  `?clear@?$_Rb_tree@VCDateAndTime@@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@U?$_Select1st@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@U?$less@VCDateAndTime@@@3@V?$allocator@U?$pair@$$CBVCDateAndTime@@VCWideString@@@std@@@3@@std@@QAEXXZ`  
  std. The typed date/time to wide string tree destructor 005940d5 calls here at 005940d8. Erase the root at 00593795 and reset sentinel links. VC7.1 spelling probe.
- 00593f00  `?push_back@?$list@U?$pair@VCCharString@@V1@@std@@V?$allocator@U?$pair@VCCharString@@V1@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@V1@@2@@Z`  
  std. Inserts before the sentinel itself via 00593ade. Its typed insert binding from 0058af10 uses pair<CCharString,CCharString>. VC7.1 spelling probe.
- 00593f1f  `?push_back@?$list@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@PAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAEXABU?$pair@PAVCComponent@NUISystem@@PAV12@@2@@Z`  
  std. Insert position is the sentinel, not its next node. 0058af10 binds 00593b1a as list insert for a pair of NUISystem::CComponent pointers. VC7.1 spelling probe.
- 0059af5f  `??0?$_Rb_tree_base@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@1@@Z`  
  std. 005953e2 -> 0059b32a -> 0059b06e -> here. Tree base acquires the 24-byte sentinel for the m_mapScreens specialization. VC7.1 spelling probe.
- 0059b06e  `??0?$_Rb_tree@W4FRONTEND_SCREEN@@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4FRONTEND_SCREEN@@@3@V?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAE@ABU?$less@W4FRONTEND_SCREEN@@@1@ABV?$allocator@U?$pair@$$CBW4FRONTEND_SCREEN@@PAVCComponent@NUISystem@@@std@@@1@@Z`  
  std. 005953e2 binds 0059b32a. Its call at 0059b339 constructs the tree of CFrontEndManager.h m_mapScreens, FRONTEND_SCREEN to NUISystem::CComponent*. VC7.1 spelling probe.
