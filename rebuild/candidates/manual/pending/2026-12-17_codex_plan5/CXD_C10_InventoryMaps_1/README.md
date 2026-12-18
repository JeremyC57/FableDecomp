# CXD_C10_InventoryMaps_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

This 005b inventory module covers orders 147, 1504–1508, 1742–1745 and 2344. The pending checker accepted 23 names against 43 ledger entries. All 23 are open on this base. The six reserved binders in the 33-row scope require coordinated implementation. No source edits, headers, grades or tracker moves are included.

## Evidence and port order

First use CTCInventoryTrade.h and the member positions in 0059eb0c and 0059ec48. Four different maps keyed by NUISystem::CComponent* each call their own comparator/allocator tree constructor and tree-base allocator. The shared fable_map.h generates all twelve decorated spellings with VC7.1. P3 owns the constructor at 0059eb0c.

For 005b76d1, the typed fixedParts local and both outgoing constructor and destructor bindings specify map<EClothingSuitPart, bool>. Follow 005bb3d1 into 005bb066 and its base initializer 005bac2e. The destructor 005bb090 clears the tree at 005bac05 through the recursive right-subtree erase 005ba7cc. Both intervening callers belong to P3.

The existing 005b43a2 local calls 005bba94 to push a SuitPart, then searches the same range. The fastcall target at 005ba7f9 forwards to the typed STLport __find at 005ba30d. The vector growth helper at 005bb4e6 uses two mutable pointer ranges of that same enum and the false type tag. Spelling probes used fable_algorithm.h and fable_containers.h. P2 owns 005b43a2 and P3 owns 005bb4e6.

The inventory trade interface at 00773b20 is TCI_INVENTORY_TRADE, value 23. The +0xb8 setter matches both debug builds and the neighboring getter 005bc4c4. Replace the provisional CTCShoppingComponent::SetCurrentShop with NInventory::CTCInventoryBase::SetBuildingThing. The quick-assignment flag accessor uses protected access in both PDBs and the shared base declaration.

The three adjacent CItem methods have lengths 31, 29 and 14 bytes in both retail and Ego_r. The middle one reads the counter, the last only checks the flag. Preserve the two distinct const predicates. The pipeline spelling trial at 005bc729 required an owner change, so it remains a port. Include P2's category caller 005bc7ee. DECISIONS.tsv records the individual addresses and evidence.

The proof exclusions in LEFT.tsv preserve the failed attempts. Their proposed spellings remain in DECISIONS.tsv for producer review. There are no staged changes or verified moves for those addresses.

## Additional address references

- 005b1c79  `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@1@@Z`  
  std. 0059eb0c -> 005b2706 -> 005b20f5 -> 005b1c79. CTCInventoryTrade.h ItemsToBuy and ItemsToSell at +144 and +150, pair<long,long> for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005b1c9d  `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@1@@Z`  
  std. 0059eb0c -> 005b2724 -> 005b2136 -> 005b1c9d. CTCInventoryTrade.h Sell, Buy and WantedListsByCategory at +180/+18c/+198, NUISystem::CList* for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005b1cc1  `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@1@@Z`  
  std. 0059eb0c -> 005b2e6c -> 005b2177 -> 005b1cc1. CTCInventoryTrade.h NumBuyable, Sellable and WantedThings at +1b0/+1bc/+1c8, pair<CWideString,long> for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005b1ce5  `??0?$_Rb_tree_base@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@2@@std@@QAE@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@1@@Z`  
  std. 0059eb0c -> 005b2747 -> 005b21ca -> 005b1ce5. CTCInventoryTrade.h ItemBuyLists and ItemSellLists at +200/+20c, NUISystem::CComponent* for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005b20f5  `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@1@@Z`  
  std. 0059eb0c -> 005b2706 -> 005b20f5 -> 005b1c79. CTCInventoryTrade.h ItemsToBuy and ItemsToSell at +144 and +150, pair<long,long> for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005b2136  `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@1@@Z`  
  std. 0059eb0c -> 005b2724 -> 005b2136 -> 005b1c9d. CTCInventoryTrade.h Sell, Buy and WantedListsByCategory at +180/+18c/+198, NUISystem::CList* for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005b2177  `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@1@@Z`  
  std. 0059eb0c -> 005b2e6c -> 005b2177 -> 005b1cc1. CTCInventoryTrade.h NumBuyable, Sellable and WantedThings at +1b0/+1bc/+1c8, pair<CWideString,long> for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005b21ca  `??0?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@QAE@ABU?$less@PAVCComponent@NUISystem@@@1@ABV?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@1@@Z`  
  std. 0059eb0c -> 005b2747 -> 005b21ca -> 005b1ce5. CTCInventoryTrade.h ItemBuyLists and ItemSellLists at +200/+20c, NUISystem::CComponent* for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005b2706  `??0?$map@PAVCComponent@NUISystem@@U?$pair@JJ@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAE@XZ`  
  std. 0059eb0c -> 005b2706 -> 005b20f5 -> 005b1c79. CTCInventoryTrade.h ItemsToBuy and ItemsToSell at +144 and +150, pair<long,long> for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005b2724  `??0?$map@PAVCComponent@NUISystem@@PAVCList@2@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@5@@std@@QAE@XZ`  
  std. 0059eb0c -> 005b2724 -> 005b2136 -> 005b1c9d. CTCInventoryTrade.h Sell, Buy and WantedListsByCategory at +180/+18c/+198, NUISystem::CList* for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005b2747  `??0?$map@PAVCComponent@NUISystem@@PAV12@U?$less@PAVCComponent@NUISystem@@@std@@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAV12@@std@@@4@@std@@QAE@XZ`  
  std. 0059eb0c -> 005b2747 -> 005b21ca -> 005b1ce5. CTCInventoryTrade.h ItemBuyLists and ItemSellLists at +200/+20c, NUISystem::CComponent* for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005b2e6c  `??0?$map@PAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@4@@std@@QAE@XZ`  
  std. 0059eb0c -> 005b2e6c -> 005b2177 -> 005b1cc1. CTCInventoryTrade.h NumBuyable, Sellable and WantedThings at +1b0/+1bc/+1c8, pair<CWideString,long> for key NUISystem::CComponent*. Destructor 0059ec48 confirms placement. VC7.1 fable_map.h instantiation.
- 005ba146  `??$__uninitialized_copy@PAW4EClothingSuitPart@@PAW41@@std@@YIPAW4EClothingSuitPart@@PAW41@00ABU__false_type@0@@Z`  
  std. 005b43a2 -> 005bba94 push_back<EClothingSuitPart> -> 005bb4e6. Both vector growth copies take mutable begin/position/end pointers and a false tag. VC7.1 fable_containers.h.
- 005bc4cb  `?SetBuildingThing@CTCInventoryBase@NInventory@@QAEXPAVCThing@@@Z`  
  pdb. Ego_r 0061f351 and FableWin 02368b5d. 00773b20 passes ParentThing through TCI_INVENTORY_TRADE. Writes +b8 read by 005bc4c4 GetBuildingThing.
- 005bc501  `?GetCanItemBeQuickAssigned@CTCInventoryBase@NInventory@@IAE_NXZ`  
  pdb. symbol map P1: ref,prop. Ego_r 0061f389 and FableWin 02369fa2. Caller 00581a14 reads the +34 flag, paired with 005bc505.
- 005bc70a  `?UpdateNonQuestPersistentRefCount@CItem@NInventory@@QAEX_N@Z`  
  pdb. Ego_r 0061f57e. Same 31-byte length and item sequence in retail. Updates or clears the +1c count if the +18 flag is clear.
- 005bc746  `?IsQuestPersistentFlagSet@CItem@NInventory@@QBE_NXZ`  
  pdb. Ego_r 0061f5ba and FableWin 023601cd. The 14-byte body returns true for null +8 data and otherwise only the +18 flag. Follows 005bc729. Caller 005bc836 filters item stacks.
