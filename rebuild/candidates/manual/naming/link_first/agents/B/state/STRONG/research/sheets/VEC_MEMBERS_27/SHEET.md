# VEC_MEMBERS_27: vector members, allocators, pair members and one def destructor that share stand-in names

## Names
- 0046728d ?resize@?$vector@VCBrainBehaviour@@V?$allocator@VCBrainBehaviour@@@std@@@std@@QAEXIABVCBrainBehaviour@@@Z. NR4 PROVEN; its caller GFSerialiseVectorBinaryIn<CBrainBehaviour> 0x0046712B fixes the element.
- 0046b144 ?resize@?$vector@VCAtmosBankEntry@@V?$allocator@VCAtmosBankEntry@@@std@@@std@@QAEXIABVCAtmosBankEntry@@@Z. NR4 PROVEN; its caller GFSerialiseVectorBinaryIn<CAtmosBankEntry> 0x0046B03A fixes the element.
- 0046bf98 ?resize@?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@QAEXIABVCReverbEnvironmentEntry@@@Z. NR4 PROVEN; its caller std::vector<CReverbEnvironmentEntry>::resize(n) 0x0046BF72 fixes the element.
- 0046c430 ?resize@?$vector@VCObjectFamilyEntry@@V?$allocator@VCObjectFamilyEntry@@@std@@@std@@QAEXIABVCObjectFamilyEntry@@@Z. NR4 PROVEN; its caller GFSerialiseVectorBinaryIn<CObjectFamilyEntry> 0x0046C31C fixes the element.
- 005811f1 ?resize@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXIABVCHeroMarriageInfo@@@Z. NR4 PROVEN; its caller std::vector<CHeroMarriageInfo>::resize(n) 0x00581284 fixes the element.
- 00f26490 ?resize@?$vector@VCArenaCreatureDef@@V?$allocator@VCArenaCreatureDef@@@std@@@std@@QAEXIABVCArenaCreatureDef@@@Z. NR4 PROVEN; its caller std::vector<CArenaCreatureDef>::resize(n) 0x00F26250 fixes the element.
- 00f28870 ?resize@?$vector@VCHeroSoulsWaveDef@@V?$allocator@VCHeroSoulsWaveDef@@@std@@@std@@QAEXIABVCHeroSoulsWaveDef@@@Z. NR4 PROVEN; its caller std::vector<CHeroSoulsWaveDef>::resize(n) 0x00F28810 fixes the element.
- 00656d20 ?resize@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEXIABV?$CIntelligentPointer@VCThing@@@@@Z. NR4 PROVEN; bound under this name by landed 0064dd4d.
- 00440e00 ?erase@?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEPAVC2DVector@@PAV3@0@Z. Bound by its caller std::vector<C2DVector>::resize(n) 0x00AE7B10 (and resize(n, x) 0x00475E92).
- 00639050 ?erase@?$vector@VCThingMapInfo@CThingMapManager@NThingMap@@V?$allocator@VCThingMapInfo@CThingMapManager@NThingMap@@@std@@@std@@QAEPAVCThingMapInfo@CThingMapManager@NThingMap@@PAV345@0@Z. Bound by its caller std::vector<NThingMap::CThingMapManager::CThingMapInfo>::resize(n) 0x00639810.
- 0066e210 ?erase@?$vector@URegionMinimapCellData@CRegionMinimap@@V?$allocator@URegionMinimapCellData@CRegionMinimap@@@std@@@std@@QAEPAURegionMinimapCellData@CRegionMinimap@@PAU34@0@Z. Bound by its caller std::vector<CRegionMinimap::RegionMinimapCellData>::resize(n) 0x0066E6D0.
- 00a49f20 ?erase@?$vector@VCComplexNumber@@V?$allocator@VCComplexNumber@@@std@@@std@@QAEPAVCComplexNumber@@PAV3@0@Z. Bound by its caller CSpeechFrame::ReadFromFile 0x00A49240 (on a CArray<CComplexNumber>, whose base is this vector).
- 00569a40 ?_M_clear@?$vector@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@IAEXXZ. NR4 PROVEN; called only by _M_insert_overflow 00569e30 of the same vector (its present spelling lacks the template arguments).
- 00a73ae0 ??1?$CArray@V?$CArray@VC2DLineF@@@@@@QAE@XZ. Bound under this name by its only caller, landed 00a6d550 (~CPhysicsMesh).
- 00f25ce0 ??1?$vector@VCArenaCreatureDef@@V?$allocator@VCArenaCreatureDef@@@std@@@std@@QAE@XZ. Bound under this name by landed 00f280a0, 00f281e0, 00f28550.
- 00578bde ?allocate@?$allocator@UExperienceSpendInfo@CTCInventoryExperience@@@std@@QAEPAUExperienceSpendInfo@CTCInventoryExperience@@IPBX@Z. NR4 PROVEN. Its binder 00579a4b spells it as a member of _STLP_alloc_proxy; STLport inherits it from the allocator.
- 00592260 ?allocate@?$allocator@VCContextSensitiveItem@CTCInventory@@@std@@QAEPAVCContextSensitiveItem@CTCInventory@@IPBX@Z. NR4 PROVEN; its only caller is 00593f39.
- 00448380 ??4?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@QAEAAU01@ABU01@@Z. Bound under this name by landed 00448e90 (__linear_insert); 00448950 is the heap helper of the same vector map. It has to leave the name of 00827f80, which landed 008293b0 binds rightly.
- 00b8e880 ??$fill@PAUCOccluderFlareEntry@CEngineOcclusionManager@@U12@@std@@YIXPAUCOccluderFlareEntry@CEngineOcclusionManager@@0ABU12@@Z. NR4 PROVEN; bound under this name by its only caller, landed 00b8f4e0.
- 00454b4c ??1CThingBaseDef@@UAE@XZ. FableWin.pdb; bound under this name by landed 004594b1 and 0045c5f6. The other six callers are deleting destructors of classes whose own destructor adds nothing.
- 00695d90 ??1?$pair@$$CBW4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@QAE@XZ. FableWin.pdb; bound under this name by its only caller, landed 006f5c10 (eleven calls). It shares the old name of 00454b4c.
- 006f5260 ??1?$pair@W4EActionRegisteredType@@V?$CCountedPointer@VCCreatureActionBase@@@@@std@@QAE@XZ. FableWin.pdb; bound under this name by its only caller, landed 006f5c10 (eleven calls). It shares the old name of 00454b4c.
- 00827f80 ??4?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@QAEAAU01@ABU01@@Z (right at HEAD). No edit: bound rightly by landed 008293b0; settled as soon as 00448380 has left the name.

## Rows to edit (22; symbols and opt-ins: rows.tsv)
- 0046728d (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/0046728d.cpp): explicit instantiation in the form of landed 00466d9c; new self. Its two callees then carry their own names.
- 0046b144 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/0046b144.cpp): explicit instantiation in the form of landed 00466d9c; new self. Its two callees then carry their own names.
- 0046bf98 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/0046bf98.cpp): explicit instantiation in the form of landed 00466d9c; new self. Its two callees then carry their own names.
- 0046c430 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/0046c430.cpp): explicit instantiation in the form of landed 00466d9c; new self. Its two callees then carry their own names.
- 005811f1 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/005811f1.cpp): explicit instantiation in the form of landed 00466d9c; new self. Its two callees then carry their own names.
- 00f26490 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00f26490.cpp): explicit instantiation in the form of landed 00466d9c; new self. Its two callees then carry their own names.
- 00f28870 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00f28870.cpp): explicit instantiation in the form of landed 00466d9c; new self. Its two callees then carry their own names.
- 00656d20 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00656d20.cpp): explicit instantiation in the form of landed 00466d9c; new self.
- 00440e00 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00440e00.cpp): explicit instantiation in the form of landed 00515c20; new self.
- 00639050 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00639050.cpp): explicit instantiation in the form of landed 00515c20; new self.
- 0066e210 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/0066e210.cpp): explicit instantiation in the form of landed 00515c20; new self.
- 00a49f20 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00a49f20.cpp): explicit instantiation in the form of landed 00515c20; new self.
- 00569a40 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00569a40.cpp): explicit instantiation of the protected STLport member (form of landed 005fa018, here speed mode with the element destructor inline); new self.
- 00a73ae0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00a73ae0.cpp): the implicit destructor of the shared CArray, emitted by a scaffolding call (form of landed 004d6902); new self.
- 00f25ce0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00f25ce0.cpp): explicit instantiation on the shared header; new self.
- 00578bde (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00578bde.cpp): explicit instantiation of the shared allocator member (form of landed 005c0436); new self.
- 00592260 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00592260.cpp): explicit instantiation of the shared allocator member (form of landed 005c0436); new self.
- 00448380 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00448380.cpp): the text of landed 00a7faf0 with the other pair; new self.
- 00b8e880 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00b8e880.cpp): explicit instantiation in the form of landed 00515090 (/Gr); new self.
- 00454b4c (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00454b4c.cpp): thin row under the landed unit 0045c5f6, which tail-jumps to this destructor and emits it.
- 00695d90 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/00695d90.cpp): the implicit destructor of the shared std::pair, emitted by a scaffolding call (form of landed 004d6902); new self.
- 006f5260 (draft, NOT compiled: /opt/fable_lane/sr/sheets/VEC_MEMBERS_27/src/006f5260.cpp): the implicit destructor of the shared std::pair, emitted by a scaffolding call (form of landed 004d6902); new self.

## Settled: do not decide again
- Order: 00448380 and 00454b4c first (they unblock most), then the eight resize rows, the four erase rows, the rest.
- All callees of the eight resize rows have their right names at HEAD (0046bfe0 / 0046c022 too, the second in a spelling without the allocator: the alias table covers it).
- The stand-in names go completely from this list of rows; what keeps them: 004706f6, 00470a28, 00656f6d, 00f34c50, 00f35450, 00a96ae0, 00f3f780, 00428d80, 00f27d10 (all held by A), 00475e92, 00579ef5, 00656fab, 0046ffd0, 00abea40 (older sheets, still right).
- 00475e92 (sheet HDR_VECRESIZE) is a caller of 00440e00: any order works, both names are independent.
- 00a49f20 is an erase of the vector base, not of CArray: CArray adds no erase (engine/CArray.h).
- 00578bde / 00592260: allocate belongs to std::allocator; the proxy only inherits it.
- Fallbacks: 00454b4c: if the unit gives a different copy, instantiate from engine/CThingBaseDef.h with the same opt-ins. 00a73ae0, 00569a40, 00f25ce0: if the shared range destroy does not fold as retail, keep the HEAD loop inside a class template of the new name. 00b8e880: if C3DVector does not assign as one block (rep movs), use seven plain words. Shared element headers that need more opt-ins: take the element text of the caller row.
- Local models: 00639050, 0066e210, 00a49f20, 00578bde, 00592260, 00b8e880 each carry one nested record (text of their caller); no class is new in two rows.

## Read or inferred
- Read: all homes and callers, the direct retail calls, callees of the resize rows, both PDB name lists, the header arms.
- Inferred: that the shared bodies grade here as in the landed rows of the same form.

STATUS: READY TO TRY (compile the drafts)
