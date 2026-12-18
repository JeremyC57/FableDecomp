# CXD_C11_TreeIterators_1

Base: e418378613351e2c54cee2ad86bd103e35be612e

The pending check accepted 25 decisions. All 42 reviewed addresses were open in the base tracker. This decision set requires the shared STLport model and coordinated edits to its game callers. There are no source changes or gate claims.

## Integration

Use the pre-decrement signature at 006235f0 for the ten uniqueness tests. The remaining iterator at 00adac30 finds the successor. Its returned reference is visible in the retail body despite the old void proxy. The hint overload takes a non-const iterator. The linked 0056d5c0 insertion must agree with 0056ccc0 on the menu-entry key and component value.

Use the existing private tree helper declarations at 0042a1b6, 0042cb90, 0042ad91 and 00616f90. Replace each proxy in its callers and all recursive references together. In particular, 00527860 and 00529230 share 0052a070. The hero crowd destructor and erase function share a retail call from 00783ff0 to 00782fe0, also verified in the executable. Retain the const overload for the UI state query.

## Decisions

- **0046ec57**  `?_M_copy@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@2@PAU32@0@Z`  
  0046ce2d to 0046ebe4 to 0046ec57. The tree assignment names the CCharString key and EGameAction value and recurses through the subtree copy.
- **004e4b5e**  `?_M_copy@?$_Rb_tree@W4EObjectAugmentationType@@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@U?$_Select1st@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@3@U?$less@W4EObjectAugmentationType@@@3@V?$allocator@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@3@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CBW4EObjectAugmentationType@@VCWeaponTrailGraphicSet@@@std@@@2@PAU32@0@Z`  
  004e493e to 004e4aeb to 004e4b5e. The weapon trail map assignment supplies the augmentation enum and graphic set as in Ego_r 00500b83.
- **00527860**  `?_M_erase@?$_Rb_tree@_KU?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@U?$_Select1st@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@@Z`  
  00524290 to 0052a070 to 00527860. The typed assignment names the nested CPersistedDeadEntity value and 64-bit unsigned key. The same tree is cleared by 005236f0.
- **00528610**  `?_M_lower_bound@?$_Rb_tree@_KU?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@U?$_Select1st@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CB_KU?$pair@VCCharString@@VCWideString@@@std@@@std@@@2@AB_K@Z`  
  00521a90 to 0052b8b0 to 00528610. The map subscript names a pair of narrow and wide strings indexed by unsigned 64-bit ID. Lower bound accepts that key by const reference.
- **00529230**  `?_M_copy@?$_Rb_tree@_KU?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@U?$_Select1st@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@@std@@AAEPAU?$_Rb_tree_node@U?$pair@$$CB_KVCPersistedDeadEntity@CEntityRuntimePersistence@NThingManager@@@std@@@2@PAU32@0@Z`  
  00524290 to 0052a070 to 00529230. The typed assignment names the nested CPersistedDeadEntity value and 64-bit unsigned key. The same tree is cleared by 005236f0.
- **0052d6b0**  `?find@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QBE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Const_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@ABK@Z`  
  0053e4e0 to 0052cee0 to 0052d6b0. The const GetState overload at slot 134 queries the map at +0x24. Use the const iterator for the const find. Its non-const twin is 0042b402.
- **00566110**  `?_M_erase@?$_Rb_tree@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@U?$_Select1st@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@U?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@4@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@2@@Z`  
  00562ff0 to 00566110. LocalScoreboard at +0x1c holds a float by nested activity enum per the 00562ec0 layout, Ego_r 005df8d0 and the tree find at 00566f50.
- **0056cc50**  `??F?$_Rb_tree_iterator@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@U?$_Nonconst_traits@U?$pair@QAVCMenuEntry@NUISystem@@VCBoast@CQuestManager@@@std@@@2@@std@@QAEAAU01@XZ`  
  0056ad40 to 0056d930 to 0056cc50. The insert_unique result names this exact iterator. It is decremented for the final uniqueness test.
- **0056ccc0**  `??F?$_Rb_tree_iterator@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@@2@@std@@QAEAAU01@XZ`  
  0056ad40 to 0056d9f0 to 0056ccc0. The insert_unique result names this exact iterator. It is decremented for the final uniqueness test.
- **0056d5c0**  `?_M_insert@?$_Rb_tree@PAVCMenuEntry@NUISystem@@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@U?$_Select1st@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@@4@U?$less@PAVCMenuEntry@NUISystem@@@4@V?$allocator@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@@4@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@QAVCMenuEntry@NUISystem@@PAVCComponent@2@@2@0@Z`  
  0056ad40 to 0056d9f0 to 0056d5c0. The CMenuEntry pointer to CComponent pointer map has the same non-const iterator as 0056ccc0. Model the private insertion helper on 00616f90.
- **00613f00**  `??F?$_Rb_tree_iterator@U?$pair@$$CBJVCRegion@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCRegion@@@std@@@2@@std@@QAEAAU01@XZ`  
  0060c900 to 00619d50 to 00613f00. The insert_unique result names this exact iterator. It is decremented for the final uniqueness test.
- **006e6650**  `??F?$_Rb_tree_iterator@U?$pair@$$CBJVCScriptConversation@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCScriptConversation@@@std@@@2@@std@@QAEAAU01@XZ`  
  006e61a0 to 006e6f70 to 006e6650. MakeNewConversation inserts the pair of const long and CScriptConversation. Use the non-const iterator of the tree insertion, as at 006235f0.
- **006efc30**  `?_M_erase@?$_Rb_tree@KU?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@U?$_Select1st@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@Z`  
  006ed480 to 006f2f60 to 006efc30. SpeechGroupInfoMap at offset zero uses the unsigned long and TSpeechGroupInfo pair of typed find 008aef20.
- **006effe0**  `??F?$_Rb_tree_iterator@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@U?$_Nonconst_traits@U?$pair@QAVCThingCreatureBase@@PAVCAttackingCombatantInfo@@@std@@@2@@std@@QAEAAU01@XZ`  
  006ec850 to 006f2a40 to 006effe0. The insert_unique result names this exact iterator. It is decremented for the final uniqueness test.
- **006f51f0**  `??F?$_Rb_tree_iterator@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@@2@@std@@QAEAAU01@XZ`  
  006f5c10 to 006f5400 to 006f51f0. The insert_unique result names this exact iterator. It is decremented for the final uniqueness test.
- **00756ab0**  `??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@U?$pair@JJ@std@@@std@@@3@@std@@QAE@XZ`  
  00756cc0 to 00756ab0. CTCHeroRememberCrimes destroys the map at +0x0c. Constructor 007555f0 allocates its 0x1c-byte sentinel. OnSerialise 007556b0 transfers CCharString keys to pairs of duration and fine.
- **00782fe0**  `?_M_erase@?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@Z`  
  007832b0 to 00782fe0 identifies CHeroCrowdMap as unsigned 64-bit key to CIntelligentPointer<CThing>. The cleanup 00783ff0 to 00782fe0 (retail call) releases that same tree and frees its header.
- **00783ff0**  `??1?$_Rb_tree@_KU?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@U?$_Select1st@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@U?$less@_K@2@V?$allocator@U?$pair@$$CB_KV?$CIntelligentPointer@VCThing@@@@@std@@@2@@std@@QAE@XZ`  
  007832b0 to 00782fe0 identifies CHeroCrowdMap as unsigned 64-bit key to CIntelligentPointer<CThing>. The cleanup 00783ff0 to 00782fe0 (retail call) releases that same tree and frees its header.
- **0079eec0**  `?_M_erase@?$_Rb_tree@PAVCThing@@PAV1@U?$_Identity@PAVCThing@@@std@@U?$less@PAVCThing@@@3@V?$allocator@PAVCThing@@@3@@std@@AAEXPAU?$_Rb_tree_node@PAVCThing@@@2@@Z`  
  0079e990 to 0079eec0. CTCPhysicalShieldSpell destroys AllowReactionAttackers at +0x48, a set of CThing pointers. Use the identity extractor.
- **00835010**  `??F?$_Rb_tree_iterator@PAXU?$_Nonconst_traits@PAX@std@@@std@@QAEAAU01@XZ`  
  00834530 to 00835560 to 00835010. The insert_unique result names this exact iterator. It is decremented for the final uniqueness test.
- **009d3420**  `??4?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@K@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@K@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEAAV01@ABV01@@Z`  
  009ccc00 to 009d3420. ClearEntries assigns the symbol index tree. The CBankFile layout gives CCharString keys and unsigned long indices. Use the tree constructor at 00579599 for the specialization.
- **00a20fe0**  `??F?$_Rb_tree_iterator@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCAStarState@CNavigatorAStar@@@std@@@2@@std@@QAEAAU01@XZ`  
  00a1ceb0 to 00a221b0 to 00a20fe0. The insert_unique result names this exact iterator. It is decremented for the final uniqueness test.
- **00a7e730**  `??F?$_Rb_tree_iterator@U?$pair@QBVCANavQuadTreeNode@@J@std@@U?$_Nonconst_traits@U?$pair@QBVCANavQuadTreeNode@@J@std@@@2@@std@@QAEAAU01@XZ`  
  00a78b20 to 00a819b0 to 00a7e730. The insert_unique result names this exact iterator. It is decremented for the final uniqueness test.
- **00adac30**  `??E?$_Rb_tree_iterator@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCGroupInfo@CVertexGroupBlockOptimiser@@@std@@@2@@std@@QAEAAU01@XZ`  
  00adbff0 to 00adba40 to 00adac30. The hint overload names CGroupInfo from CVertexGroupBlockOptimiser and the unsigned long key. This path walks to the successor and returns the iterator by reference.
- **00be0310**  `??F?$_Rb_tree_iterator@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJUCFileBlock@CEngineStaticMapFileBlockManager@@@std@@@2@@std@@QAEAAU01@XZ`  
  00be06b0 to 00be0bf0 to 00be0310. The insert_unique result names this exact iterator. It is decremented for the final uniqueness test.

## LEFT

The 17 remaining records lack a complete type or a proven anonymous namespace. LEFT.tsv records the evidence for each.

## Later evidence in this run

The counts above describe the original screening. The following LEFT entries have newer evidence. Use the listed folder for each current disposition.

- 004ae490, 004ae7b0  CXD_D12_QuestData_1 (proposal only).
