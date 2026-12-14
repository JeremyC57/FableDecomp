# 00589402

MASKED_EQUAL 1582/87/0

TEST_COMPILED

0 extra strong, 2 split operands, 6 pick-any findings, 26 full-index fixture owner names (10 frozen-registry names)

## Test definitions already present in the compiled-source index

- ??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z
- ??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z
- ??0CAction@NUISystem@@QAE@XZ
- ??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z
- ??0CCharString@@QAE@PBDJ@Z
- ??0CWideString@@QAE@PBG@Z
- ??0CWideString@@QAE@XZ
- ??1CCharString@@QAE@XZ
- ??1CWideString@@QAE@XZ
- ??4CWideString@@QAEABV0@ABV0@@Z
- ??YCWideString@@QAEABV0@ABV0@@Z
- ?AddParam@CAction@NUISystem@@QAEXPAVCActionParam@2@AAV?$CCountedPointer@VCAction@NUISystem@@@@@Z
- ?CreateComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCCharString@@_N@Z
- ?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z
- ?GFIntToWideString@@YI?AVCWideString@@J@Z
- ?GetAllItems@CTCInventoryBase@NInventory@@QBEXAAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@@Z
- ?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ
- ?GetDescription@CTCInventoryItem@@SI?AVCWideString@@J@Z
- ?GetHairCardDef@CTCInventoryItem@@SI?AV?$CDefPointer@$$CBVCHairCardDef@@@@J@Z
- ?GetInstance@CManager@NUISystem@@SIPAV12@XZ
- ?GetTattooCardDef@CTCInventoryItem@@SI?AV?$CDefPointer@$$CBVCTattooDef@@@@J@Z
- ?GetUIInventoryCategory@CTCInventoryItem@@SI?AW4EUIInventoryCategory@@J@Z
- ?GetXString@CTCInventoryStats@@SI?AVCWideString@@XZ
- ?IsBook@CTCInventoryItem@@SI_NJ@Z
- ?IsExpression@CTCInventoryItem@@SI_NJ@Z
- ?IsInvalidCustomTattoo@CTattooDef@@QBE_NXZ

## Test definitions already in the frozen registry

- ??0CActionParamString@NUISystem@@QAE@AAVCWideString@@@Z
- ??0CCharString@@QAE@PBDJ@Z
- ??0CWideString@@QAE@PBG@Z
- ??1CCharString@@QAE@XZ
- ??4CWideString@@QAEABV0@ABV0@@Z
- ??YCWideString@@QAEABV0@ABV0@@Z
- ?CreateMenuEntryComponent@CManager@NUISystem@@QAEPAVCComponent@2@ABVCWideString@@MMABVCCharString@@MV5@MV5@@Z
- ?IsBook@CTCInventoryItem@@SI_NJ@Z
- ?IsExpression@CTCInventoryItem@@SI_NJ@Z
- ?IsInvalidCustomTattoo@CTattooDef@@QBE_NXZ

## Leaf operand splits

- 009ad9e0 ?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z => ?GetPDefFromGlobalIndex_b@CDefinitionManager@@QAE?AUCDefPointer_CDefClassBase@@J@Z
- 009ad9e0 ?GetPDefFromGlobalIndex@CDefinitionManager@@QBE?AV?$CDefPointer@$$CBVCDefClassBase@@@@J@Z => ?GetPDefFromGlobalIndex_b@CDefinitionManager@@QAE?AUCDefPointer_CDefClassBase@@J@Z

## Pick-any non-EQ output

- NEQ 0059269b 40 ??$__copy@PAU?$pair@JJ@std@@PAU12@H@std@@YIPAU?$pair@JJ@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z not referenced by the leaf
- NEQ 00429c6f 62 ?Reset@?$CCountedPointer@VCComponent@NUISystem@@@@QAEXPAVCComponent@NUISystem@@@Z not referenced by the leaf
- NEQ 00429fbe 29 ?_M_create_node@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@IAEPAU?$_List_node@PAVCActionParam@NUISystem@@@2@ABQAVCActionParam@NUISystem@@@Z not referenced by the leaf
- NEQ 0042aadc 38 ?insert@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCActionParam@NUISystem@@U?$_Nonconst_traits@PAVCActionParam@NUISystem@@@std@@@2@U32@ABQAVCActionParam@NUISystem@@@Z not referenced by the leaf
- NEQ 0059400c 184 ?_M_insert_overflow@?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@IAEXPAU?$pair@JJ@2@ABU32@ABU__false_type@2@I_N@Z not referenced by the leaf
- NEQ 005947b6 55 ?push_back@?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@QAEXABU?$pair@JJ@2@@Z LEAF-REFERENCED
