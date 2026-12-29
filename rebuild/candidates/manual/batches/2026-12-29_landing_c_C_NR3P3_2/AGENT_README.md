# C_NR3P3_2: names of the combined order: template functions, the CParentDefClassBase copies, CTexture and other rows by their PDB names, 47 rows

Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Left out: 0x00993B50 and the 33 rows built from its text.** The order wanted the three constructors of CMemoryDataInputStream in sources of their own; that is taken back, because C_STREAMCTOR_1 has them right in that file and rebuild/oracles/slot_copy.tsv lists its copy of 0x00485420 (it is on the list of leads that went back).
- **Four copies that differ from their home, in no use, as at HEAD.** 0x00432C70 0x00432E60 0x00434450 0x004345A0 bring a copy of `CParentDefClassBase::operator=` along (home 0x00431ED0, 49 bytes). The copy has 105 bytes because it takes in the base operator and the copy of the packed vector. HEAD's objects of the four rows hold the same 105 bytes at the same places; only the name of the vector changes. Nothing in the objects refers to it. About 20 spellings were tried. A region optimised for size around the class gives 49 bytes, but 8 of them differ from Fable.exe. Home and copy were run side by side in an emulator: the same result in 56 runs, every block run, and each of 11 mistakes put in on purpose was found (DIFFCOPY_OK.txt, logs/control/emu.txt).
- **0x00466281 and 0x009C02D0 bring no differing copy any more.** At HEAD the object of 0x00466281 held a copy of `operator new(unsigned int, void*)` (home 0x00405C10) and the object of 0x009C02D0 a copy of `std::vector<CDisplayModeDesc>::_M_insert_overflow` (home 0x004124C0) with other bytes than Fable.exe, both in no use. On the shared headers both copies have the bytes of their homes.
- **3 rows keep a test that only holds a copy of the function** (MODEL_TESTS.tsv): 0x0045C2E8 0x00465EB3 0x004E4299. Such a test is no evidence for the row. In these rows the object differs from HEAD's object only in names of things it uses.
- **Ten rows stand on the shared headers now, their own classes are gone:** 0x0067C980 (engine/CBlurredAttitudesDef.h), 0x009C8660 (engine/NGameText_CDataBank.h), 0x00E54C50 (engine/CConversation.h), 0x009FA280 (engine/CTexture.h), 0x009C02D0 and 0x009C05C0 (engine/CDisplayManager.h, stlport/fable_map.h), 0x009BE530 (engine/CDisplayManager.h), 0x009F53C0 (engine/CInputManager.h, engine/CInputEventPackage.h), 0x0046656F and 0x00466281 (engine/NSpeechGainManager_CDialogueLayerDef.h, stlport/fable_containers.h).
- **Flags of two rows** (CATALOG_EDITS.tsv): 0x00466281 and 0x00432EE9 are built with the default flags now. The text of 0x00466281 sets the size optimisation itself, as 0x0046656F does. 0x00432EE9 is built from the text of 0x008AEAC0, which has the default flags; it has the same bytes without /Gr.
- **Two shared headers change, each behind a new switch that only one row sets.** engine/CDisplayManager.h declares `IsTextureBitDepthSupported` (FABLE_RETAIL_CDISPLAYMANAGER_TEXTURE_BIT_DEPTH, row 0x009BE530). engine/CInputEventPackage.h declares the constructor from the parts and `Save` (FABLE_RETAIL_CINPUTEVENTPACKAGE_SAVE, row 0x009F53C0); its 16 layout checks keep their old line numbers. No layout changes. No other row that reads the two headers sees a difference (269 rows compared, 0 differ).
- **Classes that stay local**, with the names of the PDBs. Each was tried with the shared header:

| Class | Rows | Result of the try |
|---|---|---|
| CUIIconsDef, CFrontEndDef, CEngineVideoOptionsDef, CConfigOptionsDefaultsDef, CCombatTypeDef, CQuestCardDef | 0x00432C70 0x00432E60 0x00434450 0x004345A0 0x0045C2E8 0x004E4299 | The shared header leaves operator= to the compiler. With it the function becomes a copy that the linker may pick from any object. The rows need the function as their own. |

- **Four constructors are written as explicit specialisations** (0x0093FA30 0x00940530 0x00940750 0x00940770, TO_STRONG.tsv), so their definitions are strong and no longer pick-any. The constructor is speed code and the deleting destructor that its class table brings along is size code (home of the horn's 0x008FEACD). One size setting at the end of the unit holds for every implicit instance; only a specialisation keeps the constructor out of it. Retail had them as plain template instances, so this form stays open work.
- **10 descriptive names** (STLport template functions that stand in no PDB, lines in descriptive_names.tsv): 0x0046656F 0x009B1AA0 0x009B1B00 0x009B46B0 0x009B56F0 0x009B5920 0x009B69A0 0x009B8520 0x009B85A0 0x009CA660. The names follow from their callers. The two sort chains are 0x009B85A0, 0x009B56F0, 0x009B46B0, 0x009B1B00 for `pair<unsigned long, unsigned long>` and 0x009B8520, 0x009B69A0, 0x009B5920, 0x009B1AA0 for `pair<unsigned long, long>`. At HEAD the names of 0x009B1AA0, 0x009B1B00, 0x009B46B0 and 0x009B5920 had the two pair types the other way round.
- **0x009BE530 and 0x009E3620 name the table at its start.** At HEAD a helper name stood on the address 0x0129BA48, 8 bytes into the table 0x0129BA40. Now the object holds `GD3DFormats` plus 8 in the place that the linker fills in. The bytes in the object therefore differ from HEAD's object in this one number. The linked bytes are those of Fable.exe before and after. The two rows are therefore staged with DATA_ADDEND.tsv: each place that changes is listed and compared with Fable.exe. `?GD3DFormats@@3QBVCD3DFormatInfo@@B` stands in the names of Ego_d (egod_carved_names.tsv), not in those of the two other PDBs; HEAD binds it to 0x0129BA40 already.
- **The texts are the prepared ones of the combined order, with these changes:**
  - 0x009CA660 and the six rows 0x009B1AA0 0x009B1B00 0x009B46B0 0x009B5920 0x009B56F0 0x009B69A0 stand on the shared headers (stlport/fable_containers.h, engine/NGameText_CDataBank.h, engine/CVectorMap.h) instead of classes of their own.
  - 0x009BE530 and 0x009E3620 read the shared table `GD3DFormats` with plain loops.
  - 0x0045C2E8 takes std::vector and 0x004E4299 takes CDefString from the shared headers.
- **Left out, 4 more rows, nothing to do:** 0x00860FC0 0x008FDC43 0x00903265 0x00A42A80.

**Cures tried for the unused copies.**

Cures tried for 0x00432C70 0x00431ED0: about 20 spellings; the copy differed from its home in each. A region optimised for size around the class gives 49 bytes, but 8 of them differ from Fable.exe.
Cures tried for 0x00432E60 0x00431ED0: about 20 spellings; the copy differed from its home in each. A region optimised for size around the class gives 49 bytes, but 8 of them differ from Fable.exe.
Cures tried for 0x00434450 0x00431ED0: about 20 spellings; the copy differed from its home in each. A region optimised for size around the class gives 49 bytes, but 8 of them differ from Fable.exe.
Cures tried for 0x004345A0 0x00431ED0: about 20 spellings; the copy differed from its home in each. A region optimised for size around the class gives 49 bytes, but 8 of them differ from Fable.exe.

## 1. What changes

47 rows. 16 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NR3P3_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00466281 | `std::vector<NSpeechGainManager::CDialogueLayerDef> & std::vector<NSpeechGainManager::CD...` | `std::vector<NSpeechGainManager::CDialogueLayerDef> & std::vector<NSpeechGainManager::CDialogueLayerDef>::operator=(std::vector<NSpeechGainManager::CDialogueLayerDef> c...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0046656F | `NSpeechGainManager::CDialogueLayerDef * std::vector<NSpeechGainManager::CDialogueLayerD...` | `NSpeechGainManager::CDialogueLayerDef * std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_allocate_and_copy<NSpeechGainManager::CDialogueLayerDef const *>(unsigne...` | descriptive: one-source:caller-binding |
| 0x0082CEA0 | `void CRetailVector_CElement60_0082cac0::PushBack_CElement60_0082cac0_0082cea0(CElement6...` | `void std::vector<CMinimapData>::push_back(CMinimapData const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009B1AA0 | `void std::__unguarded_linear_insert<std::pair<unsigned long, unsigned long> *, std::pai...` | `void std::__unguarded_linear_insert<std::pair<unsigned long, long> *, std::pair<unsigned long, long>, CKeyPairCompareLess<unsigned long, long>>(std::pair<unsigned long...` | descriptive: one-source:caller-binding |
| 0x009B1B00 | `void std::__unguarded_linear_insert<std::pair<unsigned long, long> *, std::pair<unsigne...` | `void std::__unguarded_linear_insert<std::pair<unsigned long, unsigned long> *, std::pair<unsigned long, unsigned long>, CKeyPairCompareLess<unsigned long, unsigned lon...` | descriptive: one-source:caller-binding |
| 0x009B46B0 | `void std::__linear_insert<std::pair<unsigned long, long> *, std::pair<unsigned long, lo...` | `void std::__linear_insert<std::pair<unsigned long, unsigned long> *, std::pair<unsigned long, unsigned long>, CKeyPairCompareLess<unsigned long, unsigned long>>(std::p...` | descriptive: one-source:caller-binding |
| 0x009B56F0 | `void InsertionSort_SElement8_009b56f0(SElement8 *, SElement8 *, SCompare)` | `void std::__insertion_sort<std::pair<unsigned long, unsigned long> *, CKeyPairCompareLess<unsigned long, unsigned long>>(std::pair<unsigned long, unsigned long> *, std...` | descriptive: one-source:caller-binding |
| 0x009B5920 | `void std::__linear_insert<std::pair<unsigned long, unsigned long> *, std::pair<unsigned...` | `void std::__linear_insert<std::pair<unsigned long, long> *, std::pair<unsigned long, long>, CKeyPairCompareLess<unsigned long, long>>(std::pair<unsigned long, long> *,...` | descriptive: one-source:caller-binding |
| 0x009B69A0 | `void InsertionSort_SElement8_009b69a0(SElement8 *, SElement8 *, SCompare)` | `void std::__insertion_sort<std::pair<unsigned long, long> *, CKeyPairCompareLess<unsigned long, long>>(std::pair<unsigned long, long> *, std::pair<unsigned long, long>...` | descriptive: one-source:caller-binding |
| 0x009B8520 | `void Sort_SElement8_009b8520(SElement8 *, SElement8 *, SCompare)` | `void std::sort<std::pair<unsigned long, long> *, CKeyPairCompareLess<unsigned long, long>>(std::pair<unsigned long, long> *, std::pair<unsigned long, long> *, CKeyPair...` | descriptive: one-source:caller-binding |
| 0x009B85A0 | `void Sort_SElement8_009b85a0(SElement8 *, SElement8 *, SCompare)` | `void std::sort<std::pair<unsigned long, unsigned long> *, CKeyPairCompareLess<unsigned long, unsigned long>>(std::pair<unsigned long, unsigned long> *, std::pair<unsig...` | descriptive: one-source:caller-binding |
| 0x009CA660 | `NGameText::CDataBankTextEntry * Copy_DataBankTextEntry_009ca660(NGameText::CDataBankTex...` | `NGameText::CDataBankTextEntry * std::__copy<NGameText::CDataBankTextEntry *, NGameText::CDataBankTextEntry *, int>(NGameText::CDataBankTextEntry *, NGameText::CDataBan...` | descriptive: one-source:caller-binding |
| 0x009E3820 | `unsigned int CPixelFormatByteLengthView::GetColourDepth(void) const` | `unsigned long CPixelFormat::GetColourDepth(void) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009F66A0 | `std::vector<CInputEvent>::vector<CInputEvent>(std::vector<CInputEvent> const &)` | `std::vector<CInputEvent>::vector<CInputEvent>(std::vector<CInputEvent> const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009F9EE0 | `void CTexturePreallocatedView::CalcByteLength(void)` | `void CTexture::CalcByteLength(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009FA230 | `bool CTexturePreallocatedView::InitialiseFromPreallocatedTexture(FableLifecycleTexture *)` | `bool CTexture::InitialiseFromPreallocatedTexture(IDirect3DTexture9 *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00431F90 | `std::vector<std::pair<unsigned long, CDefClassBase::CSubDefInfo>> & std::vector<std::pair<unsigned long, CDefClassBas...` | 0x00432C70, 0x00432E60, 0x00434450, 0x004345A0, 0x006313A0, 0x0067C980 |
| 0x00432EE9 | `std::vector<CCharString> & std::vector<CCharString>::operator=(std::vector<CCharString> const &)` | 0x00432E60, 0x0045C2E8, 0x00465EB3, 0x00E54C50 |
| 0x00450A14 | `void std::__destroy_aux<NSpeechGainManager::CDialogueLayerDef *>(NSpeechGainManager::CDialogueLayerDef *, NSpeechGain...` | 0x00466281 |
| 0x00454886 | `std::vector<long> & std::vector<long>::operator=(std::vector<long> const &)` | 0x0045C2E8, 0x004E4299 |
| 0x0046638B | `void std::vector<NSpeechGainManager::CDialogueLayerDef>::_M_clear(void)` | 0x00466281 |
| 0x00471E44 | `std::vector<EOpinionAttitudeType> & std::vector<EOpinionAttitudeType>::operator=(std::vector<EOpinionAttitudeType> co...` | 0x0067C980 |
| 0x0082CAC0 | `CMinimapData::CMinimapData(CMinimapData const &)` | 0x0082CEA0 |
| 0x0082CD80 | `void std::vector<CMinimapData>::_M_insert_overflow(CMinimapData *, CMinimapData const &, std::__false_type const &, u...` | 0x0082CEA0 |
| 0x008AEAC0 | `void CTCAIScratchpad::AddGossipFactions(CCharString)` | 0x008AA590 |
| 0x009B2D40 | `void std::__unguarded_insertion_sort_aux<std::pair<unsigned long, long> *, std::pair<unsigned long, long>, CKeyPairCo...` | 0x009B8520 |
| 0x009B2DB0 | `void std::__unguarded_insertion_sort_aux<std::pair<unsigned long, unsigned long> *, std::pair<unsigned long, unsigned...` | 0x009B85A0 |
| 0x009B7ED0 | `void std::__introsort_loop<std::pair<unsigned long, long> *, std::pair<unsigned long, long>, int, CKeyPairCompareLess...` | 0x009B8520 |
| 0x009B7FA0 | `void std::__introsort_loop<std::pair<unsigned long, unsigned long> *, std::pair<unsigned long, unsigned long>, int, C...` | 0x009B85A0 |
| 0x009C2800 | `std::pair<std::_Rb_tree_iterator<CDisplayModeDesc, std::_Nonconst_traits<CDisplayModeDesc>>, bool> std::_Rb_tree<CDis...` | 0x009C02D0 |
| 0x009C29B0 | `std::pair<std::_Rb_tree_iterator<ESurfaceMultisampleType, std::_Nonconst_traits<ESurfaceMultisampleType>>, bool> std:...` | 0x009C05C0 |
| 0x009CA6C0 | `NGameText::CDataBankGroupEntry * std::__copy<NGameText::CDataBankGroupEntry *, NGameText::CDataBankGroupEntry *, int>...` | 0x009C8660 |
| 0x009CABC0 | `void std::__destroy_aux<NGameText::CDataBankTextEntry *>(NGameText::CDataBankTextEntry *, NGameText::CDataBankTextEnt...` | 0x009C8660 |
| 0x009E3830 | `void CPixelFormat::Initialise(_D3DFORMAT)` | 0x009F9EE0 |
| 0x0129BA40 | `CD3DFormatInfo const *const GD3DFormats` | 0x009C02D0, 0x009C05C0 |
| 0x0129BA48 | `CD3DFormatInfo const *const GD3DFormats` | 0x009E3820 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00466281 /O2 /Oy /W3 /O1 /Oy- -> /O2 /Oy /W3, 0x00432EE9 /O2 /Oy /W3 /Gr -> /O2 /Oy /W3.

**Not a plain rename.** Rows were landed with helper names or with classes of their own, so that a caller and the function it calls did not have one name. The kit has 47 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01230BA0 | `CDefPointeeBase` | 10 | - | - | 10 | 0 | 0x00466281 0x0046656F |
| 0x01231D54 | `CSubDefClassBase` | 25 | - | - | 25 | 0 | 0x00466281 0x0046656F |
| 0x0123543C | `NSpeechGainManager::CDialogueLayerDef` | 25 | - | - | 25 | 0 | 0x00466281 0x0046656F |
| 0x0127B4D8 | `CIntelligentPointer<CThingGameObject>` | 1 | 1 | 1 | 1 | 0 | 0x008BD550 0x00918170 |
| 0x0128B098 | `CIntelligentPointer<CVillageTaskSecuritySweep>` | 1 | 1 | 1 | 1 | 0 | 0x008FE9B9 0x0093FA30 |
| 0x0128B0A0 | `CIntelligentPointer<CVillageTaskPickCrops>` | 1 | 1 | 1 | 1 | 0 | 0x008FE9CB 0x00940530 |
| 0x0128B0A8 | `CIntelligentPointer<CVillageTaskHorn>` | 1 | 1 | 1 | 1 | 0 | 0x008FE9DD 0x00940750 0x00940770 |

**Renamed homes.** 16 homes change their name. 6 of the new names are in the PDBs. Not in this spelling in a PDB: 0x0046656F 0x009B1AA0 0x009B1B00 0x009B46B0 0x009B56F0 0x009B5920 0x009B69A0 0x009B8520 0x009B85A0 0x009CA660; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x009B1AA0 | `??$__unguarded_linear_insert@PAU?$pair@KK@std@@U12@V?$CKeyPairCompareLess@KK@@@std@@YIXPAU?$pair@KK@0@U10@V?$CKeyPairCompareLess@KK@@@Z` | `??$__unguarded_linear_insert@PAU?$pair@KJ@std@@U12@V?$CKeyPairCompareLess@KJ@@@std@@YIXPAU?$pair@KJ@0@U10@V?$CKeyPairCompareLess@KJ@@@Z` |
| 0x009B1B00 | `??$__unguarded_linear_insert@PAU?$pair@KJ@std@@U12@V?$CKeyPairCompareLess@KJ@@@std@@YIXPAU?$pair@KJ@0@U10@V?$CKeyPairCompareLess@KJ@@@Z` | `??$__unguarded_linear_insert@PAU?$pair@KK@std@@U12@V?$CKeyPairCompareLess@KK@@@std@@YIXPAU?$pair@KK@0@U10@V?$CKeyPairCompareLess@KK@@@Z` |
| 0x00466281 | `??4?$vector@VCDialogueLayerDef@NSpeechGainManager@@@std@@IAEAAU01@ABU01@@Z` | `??4?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAEAAV01@ABV01@@Z` |
| 0x0046656F | `?_M_allocate_and_copy@?$vector@VCDialogueLayerDef@NSpeechGainManager@@U?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@QAEPAVCDialogueLayerDef@NSpeechGainManager@@IPBV34@0@Z` | `??$_M_allocate_and_copy@PBVCDialogueLayerDef@NSpeechGainManager@@@?$vector@VCDialogueLayerDef@NSpeechGainManager@@V?$allocator@VCDialogueLayerDef@NSpeechGainManager@@@std@@@std@@IAEPAVCDialogueLayerDef@NSpeechGainManager@@IPBV23@0@Z` |
| 0x0082CEA0 | `?PushBack_CElement60_0082cac0_0082cea0@CRetailVector_CElement60_0082cac0@@QAEXABUCElement60_0082cac0@@@Z` | `?push_back@?$vector@VCMinimapData@@V?$allocator@VCMinimapData@@@std@@@std@@QAEXABVCMinimapData@@@Z` |
| 0x009B46B0 | `??$__linear_insert@PAU?$pair@KJ@std@@U12@V?$CKeyPairCompareLess@KJ@@@std@@YIXPAU?$pair@KJ@0@0U10@V?$CKeyPairCompareLess@KJ@@@Z` | `??$__linear_insert@PAU?$pair@KK@std@@U12@V?$CKeyPairCompareLess@KK@@@std@@YIXPAU?$pair@KK@0@0U10@V?$CKeyPairCompareLess@KK@@@Z` |
| 0x009B56F0 | `?InsertionSort_SElement8_009b56f0@@YIXPAUSElement8@@0USCompare@@@Z` | `??$__insertion_sort@PAU?$pair@KK@std@@V?$CKeyPairCompareLess@KK@@@std@@YIXPAU?$pair@KK@0@0V?$CKeyPairCompareLess@KK@@@Z` |
| 0x009B5920 | `??$__linear_insert@PAU?$pair@KK@std@@U12@V?$CKeyPairCompareLess@KK@@@std@@YIXPAU?$pair@KK@0@0U10@V?$CKeyPairCompareLess@KK@@@Z` | `??$__linear_insert@PAU?$pair@KJ@std@@U12@V?$CKeyPairCompareLess@KJ@@@std@@YIXPAU?$pair@KJ@0@0U10@V?$CKeyPairCompareLess@KJ@@@Z` |
| 0x009B69A0 | `?InsertionSort_SElement8_009b69a0@@YIXPAUSElement8@@0USCompare@@@Z` | `??$__insertion_sort@PAU?$pair@KJ@std@@V?$CKeyPairCompareLess@KJ@@@std@@YIXPAU?$pair@KJ@0@0V?$CKeyPairCompareLess@KJ@@@Z` |
| 0x009B8520 | `?Sort_SElement8_009b8520@@YIXPAUSElement8@@0USCompare@@@Z` | `??$sort@PAU?$pair@KJ@std@@V?$CKeyPairCompareLess@KJ@@@std@@YIXPAU?$pair@KJ@0@0V?$CKeyPairCompareLess@KJ@@@Z` |
| 0x009B85A0 | `?Sort_SElement8_009b85a0@@YIXPAUSElement8@@0USCompare@@@Z` | `??$sort@PAU?$pair@KK@std@@V?$CKeyPairCompareLess@KK@@@std@@YIXPAU?$pair@KK@0@0V?$CKeyPairCompareLess@KK@@@Z` |
| 0x009CA660 | `?Copy_DataBankTextEntry_009ca660@@YIPAVCDataBankTextEntry@NGameText@@PBV12@0PAV12@ABUrandom_access_iterator_tag@@PAH@Z` | `??$__copy@PAVCDataBankTextEntry@NGameText@@PAV12@H@std@@YIPAVCDataBankTextEntry@NGameText@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z` |
| 0x009E3820 | `?GetColourDepth@CPixelFormatByteLengthView@@QBEIXZ` | `?GetColourDepth@CPixelFormat@@QBEKXZ` |
| 0x009F66A0 | `??0?$vector@VCInputEvent@@@std@@QAE@ABV01@@Z` | `??0?$vector@VCInputEvent@@V?$allocator@VCInputEvent@@@std@@@std@@QAE@ABV01@@Z` |
| 0x009F9EE0 | `?CalcByteLength@CTexturePreallocatedView@@QAEXXZ` | `?CalcByteLength@CTexture@@AAEXXZ` |
| 0x009FA230 | `?InitialiseFromPreallocatedTexture@CTexturePreallocatedView@@QAE_NPAUFableLifecycleTexture@@@Z` | `?InitialiseFromPreallocatedTexture@CTexture@@QAE_NPAUIDirect3DTexture9@@@Z` |

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x0129BA40 | `?g_FablePixelFormatTable@@3PAUFablePixelFormatRecord@@A` | `?GD3DFormats@@3QBVCD3DFormatInfo@@B` | 0x009E3820 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00432C70 | CCharString CDefClassBase CDefPointeeBase CDefString CKeyPairCompareLess CParentDefClassBase CRetailVector CVectorMap | CUIIconsDef |
| 0x00432E60 | CCharString CDefClassBase CDefPointeeBase CDefString CKeyPairCompareLess CParentDefClassBase CRetailVector CVectorMap | CFrontEndDef |
| 0x00434450 | CDefClassBase CDefPointeeBase CDefString CKeyPairCompareLess CParentDefClassBase CRetailVector CVectorMap | CEngineVideoOptionsDef |
| 0x004345A0 | CDefClassBase CDefPointeeBase CDefString CKeyPairCompareLess CParentDefClassBase CRetailVector CVectorMap | CConfigOptionsDefaultsDef |
| 0x0045C2E8 | CLongVector CStringVector | CCombatTypeDef |
| 0x00465EB3 | CCharString CDialogueLayerVector CEngineGraphic CGlobalDef CStringVector | none |
| 0x00466281 | CDialogueLayerDef __false_type vector | none |
| 0x0046656F | CDialogueLayerDef __false_type allocator vector | none |
| 0x004E4299 | CDefString CLongVector | CQuestCardDef |
| 0x006313A0 | BaseDef CDefClassBase CKeyPairCompareLess CVectorMap | none |
| 0x0067C980 | CBlurredAttitudesDef CRetailVector_long CSubObject_00471e44 SAttitudeBlock | none |
| 0x0082CEA0 | CElement60_0082cac0 CRetailVector_CElement60_0082cac0 SScalarTag | none |
| 0x008AA590 | CCharString | none |
| 0x008BD550 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x008FE9B9 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x008FE9CB | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x008FE9DD | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x00918170 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x0093FA30 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x00940530 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x00940750 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x00940770 | CBaseIntelligentPointer CIntelligentPointer | none |
| 0x009B1AA0 | CKeyPairCompareLess less pair | none |
| 0x009B1B00 | CKeyPairCompareLess pair | none |
| 0x009B46B0 | CKeyPairCompareLess pair random_access_iterator_tag | none |
| 0x009B56F0 | SCompare SElement8 | none |
| 0x009B5920 | CKeyPairCompareLess pair random_access_iterator_tag | none |
| 0x009B69A0 | SCompare SElement8 | none |
| 0x009B8520 | SCompare SElement8 | none |
| 0x009B85A0 | SCompare SElement8 | none |
| 0x009BE530 | CDisplayManager | none |
| 0x009C02D0 | C2DExtentsI CArray CDisplayManager CDisplayModeDesc CPixelFormat CPixelFormatInfo _Identity _Rb_global _Rb_tree _Rb_tree_base _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Vector_base __false_type allocator less pair set vector | none |
| 0x009C05C0 | CArray CDisplayManager CPixelFormat CPixelFormatInfo _Identity _Rb_global _Rb_tree _Rb_tree_base _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Vector_base __false_type allocator less pair random_access_iterator_tag set vector | none |
| 0x009C8660 | CArray CDataBank CDataBankGroupEntry CDataBankTextEntry _Allocator_tag __false_type random_access_iterator_tag | none |
| 0x009CA660 | CDataBankTextEntry CIVCountedPointeeBase CIVCountedPointer random_access_iterator_tag | none |
| 0x009F53C0 | C2DVector CAFile CChecksum CCountedJoystick CInputEvent CInputEventPackage CInputManager CJoystick CJoystickVector CMouse vector | none |
| 0x009F66A0 | CInputEvent _STLP_alloc_proxy _Vector_base __false_type allocator vector | none |
| 0x009F9EE0 | FableByteLengthTexture FableTextureSurfaceDescription | none |
| 0x009FA280 | C2DExtentsI CPixelFormat CRenderSystem CSystemManager CTexture IDirect3DDevice9 IDirect3DTexture9 | none |
| 0x00E54C50 | CConversation CRetailVector_CCharString | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CDisplayManager.h | FABLE_RETAIL_CDISPLAYMANAGER_TEXTURE_BIT_DEPTH | CDisplayManager.h: declares IsTextureBitDepthSupported | 0x009BE530 |
| engine/CInputEventPackage.h | FABLE_RETAIL_CINPUTEVENTPACKAGE_SAVE | CInputEventPackage.h: declares the constructor from the parts and Save | 0x009F53C0 |

**Tests.** 44 of the 47 rows have a test that links the object of the row or includes its source. All 44 are new. The HEAD tests of 0x006313A0 and 0x008AA590 only printed PASS. Each test was run again with one error at a time in the row, in the text it is built from or in the shared header it uses. All 133 errors were caught. The other 3 tests hold a copy of the function (see on top).

**Comments.** Head comments that named a helper or a local class name the function of the PDB now. The comments of 0x009B1B00, 0x009B46B0 and 0x009B5920 had the two pair types the other way round. The lengths of 0x009C05C0 and 0x00E54C50 are right now, 699 and 75 bytes. 0x008AA590 named 0x008AE660 as its callee; Fable.exe calls 0x008AEAC0.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 10, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x008BD550, 0x008FE9B9, 0x008FE9CB, 0x008FE9DD, 0x00918170, 0x0093FA30, 0x00940530, 0x00940750, 0x00940770.
- Slot names against the homes: all 129 slots of the 7 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??4CParentDefClassBase@@QAEAAV0@ABV0@@Z` (home 0x00431ED0) in 0x00432C70, 0x00432E60, 0x00434450, 0x004345A0

## 3. Open work

- One line of HEAD in reloc_bindings.tsv is left over: `g_pixFmtTable` for 0x0129BA48 (0x009E3800). No object uses that name; 0x009E3800 names the table `GD3DFormats` already.
- The four copies of `CParentDefClassBase::operator=` (see on top).
- 3 tests hold a copy of the function (MODEL_TESTS.tsv).

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 47.
- Behaviour tests (`logs/kit_tests.log`): 47 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 47 rows pass, 0 stop.
- Call targets (step 4c): C_NR3P3_2: 152 references, 0 BAD, 0 BAD VALUE, 1 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NR3P3_2: 47 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 47 row objects, 0 clashes; 23 new self names, 5 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NR3P3_2 renamed homes 24 call sites 124 groups to look at 8
- Local classes (`local_models.py`): 44 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 415 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 6 homes, 0x0082CEA0, 0x009B56F0, 0x009B69A0, 0x009B8520, 0x009B85A0, 0x009CA660, go from strong to pick-any: 6 template functions and members of class templates (0x0082CEA0, 0x009B56F0, 0x009B69A0, 0x009B8520, 0x009B85A0, 0x009CA660). 4 homes, 0x0093FA30, 0x00940530, 0x00940750, 0x00940770, go from pick-any to strong: 4 template functions and members of class templates (0x0093FA30, 0x00940530, 0x00940750, 0x00940770).
- Full gate, all steps, on this stage: GATES_PASS on 0eaef50d18 (`logs/land_check.log`).

## Landing

- Queue subject: land: 47 rows call and are called by their PDB names: CIntelligentPointer constructors, STLport sort functions, CTCAIScratchpad gossip and more, on shared headers (47 rows)
- Body: Work of the combined order (names and wrong copies). Rows with helper names or with classes of their own stand on the shared headers and on the shared STLport templates now, and callers use the name of the function that Fable.exe calls. No function changes its bytes.
