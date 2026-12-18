# CXD_D12_QuestData_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

Nineteen decisions across 22 records. The tracker has 20 standin and two split_unknown. Three records remain unresolved. Pending check passed against 1102 ledger lines and kit reservation passed. The 59-address reference and evidence scan includes producer and parked contacts. No source changes, header claims, builds or measured moves.

## Symbols and layouts

FableWin public symbols in section 2 use the executable's 0178f000 text base. The quoted addresses are virtual addresses in that build. Names marked one-pdb come from FableWin. The layouts used to match those names to the retail compiler bodies come from ghidra_out/struct_layouts_egor.tsv and the retail calls documented per decision. Many compiler bodies have no direct retail reference. Their matches rely on member offsets, callee identities and the associated template specializations in this CWorld and quest manager group.

CTestQuest is 1ch bytes with six strings around ColourIndex. Its established destructor at 004a7750 and copy at 004a89d0 identify the deleting wrapper and vector push. The duplicate destruction shape at 004aa750 lacks any distinct signature evidence. The default constructed quest persistence value at 004aebc0 is followed by a two-string copy at 004aebe0. FableWin 01c5f6f0 and 01c5ed20 give these two CPersistInfo signatures and the same two fields. CBoast at 004aecf0 follows the eight-argument constructor at 004aec90 and leaves Evil unchanged. Its Failed and Completed fields are cleared before GroupIndex.

The CMusicManager deletion at 004ae510 calls 004ae040 on its RegisteredMusic vector, then releases PSoundDef. The same offsets distinguish the plain and deleting destructors at 004ae3e0 and 004ae450. A registered music value has two wide names at +0 and +4 followed by scalar fields. Its long-keyed pair shifts the names to +4 and +8. The faction pair has an unsigned long key and a counted pointer. The FableWin deleting symbols for CTestQuest, the registered music pair and the faction pair occur consecutively at 01b6c540, 01b6c580 and 01b6c5c0. The game time and thing search managers also occur together at 01b611a0 and 01b61200 with their characteristic set at +2ch and vector at +0ch.

## Four earlier LEFT entries

- CXD_C11_TreeIterators_1 at 004ae490 and 004ae7b0 lacked a key and owner. The landed 004ae810 boost::checked_delete<CScriptConversationManager> calls 004ae490 at 004ae826. Its CWorld destruction and initialization sites are 004a6c55 and 004a7458. The map at manager +0 uses long keys and CScriptConversation values. Erase recursively processes the right subtree, destroys the value at node +14h through 004ae0e0 and continues down the left. The deleting wrapper at 004ae7b0 is the counterpart of FableWin 01b61590.
- CXD_C10_CountedPointerOperations_1 at 004ac700 lacked a retail caller. The FableWin pair deleting destructor at 01b6a410 specifically has a const CCharString key and a counted C3DSkeletalMorphTarget. It is the sole matching deleting form in this group and agrees with the map construction and erase at 004ae1c0 and 004ad690. The two similar plain destructors stay unresolved.
- CXD_C10_ListAndTreeOperations_1 at 004ab470 retained the outer list constructor at 004ac030. The two base pairs 004ab470 / 004ab490 and 004ab4d0 / 004ab4f0 each have a 0ch sentinel. The two outer pairs 004ac030 / 004ac050 and 004ac060 / 004ac080 inline that constructor and tail jump to the corresponding base destructor. The LevitatingItems field in 004de6b6 supplies CThing*. CWorld::UpdateRegionLoad at 004a3740 identifies the two distinct lists. Preserve the outer spellings and coordinate both bases with P3.

## Contacts

P3 holds 004a89d0, 004a9cb0, 004a9cf0, 004ab490, 004ab4f0, 004ac030, 004ad690, 004ad9e0, 004adb50 and 004ae0e0. P2 holds 004ae040 and 004b73a0. The CWorld destructor at 004a6ab0 is shared by B and C. D6 holds 004ae550, 004ae6c0, 004ae710 and 004ae760, all direct erase callers. Refresh the tracker, pending decisions and reservations before source work. Recheck the caller models and typed STLport overloads as a group.

## Additional address references

- 004a90f0  `??_GCTestQuest@@QAEPAXI@Z`  
  one-pdb:FableWin. FableWin 01b6c540. The six CCharString fields at offsets 0, 4, 0ch, 10h, 14h and 18h match CTestQuest around its ColourIndex and the existing 004a7750 destructor.
- 004a9140  `??1CRegisteredMusicEntry@CMusicManager@@QAE@XZ`  
  one-pdb:FableWin. FableWin 01b6c680. Destroys DstFileName then SrcFileName at +4 and +0. The pair at 004abde0 shifts each offset by four, as in the registered music vector at 004ae040.
- 004a98c0  `?Reset@?$CCountedPointer@VCAProgressDisplay@@@@QAEXPAVCAProgressDisplay@@@Z`  
  one-pdb:FableWin. FableWin 01b55740. The new count block stores 00403600, the landed CCountedPointer<CAProgressDisplay>::DeleteData.
- 004aa7f0  `??_GCConversationLine@CScriptConversation@@QAEPAXI@Z`  
  one-pdb:FableWin. FableWin 01b6ce50. One CCharString at +8 is LineToSay after two long speaker indices. CScriptConversation destruction at 004ae0e0 handles the same 10h-byte records.
- 004abde0  `??_G?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@QAEPAXI@Z`  
  one-pdb:FableWin. FableWin 01b6c580. The pair has a long key and wide file names at +4 and +8. RegisteredMusic destruction at 004ae040 consumes exactly this record shape.
- 004ac780  `??_G?$pair@KV?$CCountedPointer@VCFaction@@@@@std@@QAEPAXI@Z`  
  one-pdb:FableWin. FableWin 01b6c5c0. The faction vector helpers 004ad9e0 and 004ae0d0 destroy pairs with unsigned long key and a counted faction at +4. This wrapper releases only the latter before testing the flag.
- 004ad650  `??_GCMessageEventManager@@QAEPAXI@Z`  
  one-pdb:FableWin. FableWin 01b5a6d0. The World pointer precedes Messages at +4. The deleting path and 004adc40 CCountedPointer<CMessageEventManager>::DeleteData both call message list clear at 004a9cf0.
- 004ad8d0  `??_GCGameTimeManager@@QAEPAXI@Z`  
  one-pdb:FableWin. FableWin 01b611a0. StopTimeIndexes is the set<long> at +2ch. This deleting wrapper clears it through 004a9cb0 before freeing the tree header.
- 004ad930  `??_GCThingSearchTools@@QAEPAXI@Z`  
  one-pdb:FableWin. FableWin 01b61200 immediately follows the game time manager family. AreaMaps is the pointer vector at +0ch after WorldMap, PThingMapManager and ThingManager. Only its allocated block needs freeing.
- 004adf40  `?push_back@?$vector@VCTestQuest@@V?$allocator@VCTestQuest@@@std@@@std@@QAEXABVCTestQuest@@@Z`  
  pdb. Ego_r 004b3b00 and FableWin 01b54590. Copies a 1ch CTestQuest through 004a89d0 at the vector end or calls the insert overflow body at 004adb50.
