# C_NR407_2: component classes and erase functions of the shared trees, 28 rows

Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Four new copies that differ from their home, all unused:** 0x004DCD0F and 0x004DCD2B include the file of the constructor 0x004DB2E7, and with it come `CDefPointer<const CKrakenTentacleDef>::Release` and its destructor. They are the same bytes that the landed 0x004DB2E7 writes. They are accepted on the condition that nothing uses them. usedcopies.py on the 28 built objects: 4 copies that differ, all four unused, USED 0.
- **0x004DCD2B `CTCKrakenTentacle::~CTCKrakenTentacle` changes from a strong function to a pick-any one** (HOME_CHANGE.tsv): both PDBs mark the destructor as made by the compiler. Account A checked the address and put it on the list: Fable.exe destroys DummyName +48h, PRippleEffect +20h, PObstruction +18h, PKraken +10h, PTentacleDef +0Ch, then CTCBase. 0x004DCD0F has the name `??_GCTCKrakenTentacle@@UAEPAXI@Z`.
- **0x0079F210 is the const find of the tree of `std::set<CThing*>`** (`QBE`, const iterator); the prepared text had the other one. A set has only the const find, and the copy of `std::set::find` that nobody calls stands in Fable.exe at 0x0079F3F0 (22 bytes) and calls this function, as 0x00616B70 and 0x00B2EBF0 do for their trees. The bytes of both finds are the same. 0x0079DD80 and 0x0079E580 use the set without a cast now.
- **Nine names stand in no PDB** and have a line in descriptive_names.tsv: the erase functions 0x0045DEBA 0x0057926B 0x00579300 0x0057FE82 0x005B1D09 0x005B1D71 0x005BACBD 0x009F0E30 and the find 0x0079F210. They are STLport instances, which no PDB lists; key and element class come from the callers.
- **The texts are the prepared ones of ord/ready, with these changes of mine:** the three rows of the find above; 0x0076D980, 0x00771250 and 0x007BAD80 include the file of their constructor and have the PDB name of the deleting destructor (before: a made-up `ScalarDeletingDestructor`); 0x0056A980 uses `std::map<CMenuEntry*, CQuestManager::CBoast>`; 0x006C1BE0 takes CTCBase, CDefPointer and CIntelligentPointer from their shared headers; 0x00783240 and 0x00783730 take CTCBoastingCrowdControl and CThing from theirs.
- **Classes that stay in the row files although a shared header exists,** as at HEAD: 0x0045F178 keeps a small CPersistContext, because with engine/CPersistContext.h `IsBinary()` stays a call and the function gets 368 bytes instead of 370. 0x006C1BE0 keeps CTCBuyableHouse, because engine/CTCBuyableHouse.h does not declare the destructor. 0x0056A980 keeps CTCBoastUI, because engine/CTCBoastUI.h only declares Deactivate, which Fable.exe expands here; its other local classes (strings, quest manager, menu, thing, action, camera, main component, player GUI) were not tried with their headers.

## 1. What changes

28 rows. 23 functions take another name; the others keep theirs and only call by better names. No shared header is edited.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NR407_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0045DEBA | `void MapEraseState::Map_EraseNode(unsigned long)` | `void std::_Rb_tree<EOpinionReactionType, std::pair<EOpinionReactionType const, bool>, std::_Select1st<std::pair<EOpinionReactionType const, bool>>, std::less<EOpinionR...` | descriptive: one-source:caller-binding |
| 0x004DCD0F | `void * CTCKrakenTentacle_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCKrakenTentacle::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DCD2B | `CTCKrakenTentacle::~CTCKrakenTentacle(void)` | `CTCKrakenTentacle::~CTCKrakenTentacle(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0056A980 | `void CTCBoastUI::BoastTaken(CBoast const *)` | `void CTCBoastUI::BoastTaken(CQuestManager::CBoast const *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0057926B | `void MapEraseState::ListNode_RemoveByData(unsigned long)` | `void std::_Rb_tree<EHeroAbility, std::pair<EHeroAbility const, NUISystem::CComponent *>, std::_Select1st<std::pair<EHeroAbility const, NUISystem::CComponent *>>, std::...` | descriptive: one-source:caller-binding |
| 0x00579300 | `void MapEraseState::Container_EraseNode(unsigned long)` | `void std::_Rb_tree<EHeroTrainableStatType, std::pair<EHeroTrainableStatType const, NUISystem::CComponent *>, std::_Select1st<std::pair<EHeroTrainableStatType const, NU...` | descriptive: one-source:caller-binding |
| 0x0057FE82 | `void MapEraseState::Container_EraseAndFree(unsigned long)` | `void std::_Rb_tree<void *, std::pair<void *const, float>, std::_Select1st<std::pair<void *const, float>>, std::less<void *>>::erase(std::_Rb_tree_iterator<std::pair<vo...` | descriptive: one-source:caller-binding |
| 0x005B1D09 | `void MapEraseState::Container_EraseOne_And_Free(unsigned long)` | `void std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, std::pair<long, long>>, std::_Select1st<std::pair<NUISystem::CComponent *const, std...` | descriptive: one-source:caller-binding |
| 0x005B1D71 | `void MapEraseState::Container_EraseOne_And_Free2(unsigned long)` | `void std::_Rb_tree<NUISystem::CComponent *, std::pair<NUISystem::CComponent *const, NUISystem::CList *>, std::_Select1st<std::pair<NUISystem::CComponent *const, NUISys...` | descriptive: one-source:caller-binding |
| 0x005BACBD | `void MapEraseState::RBTree_EraseNode(unsigned long)` | `void std::_Rb_tree<EClothingSuitPart, EClothingSuitPart, std::_Identity<EClothingSuitPart>, std::less<EClothingSuitPart>>::erase(std::_Rb_tree_iterator<EClothingSuitPa...` | descriptive: one-source:caller-binding |
| 0x006C1BC0 | `void * CTCBuyableHouse_scalar_deleting_destructor(CTCBuyableHouse *, int, unsigned int)` | `void * CTCBuyableHouse::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x006C1BE0 | `CTCBuyableHouse::~CTCBuyableHouse(void)` | `CTCBuyableHouse::~CTCBuyableHouse(void)` | FableWin.pdb, Ego_d.pdb |
| 0x0070B680 | `void * CTCAnimationBase::ScalarDeletingDestructor(unsigned int)` | `void * CTCAnimationBase::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |
| 0x00731A00 | `void * CTCJackPillar::ScalarDeletingDestructor(unsigned int)` | `void * CTCJackPillar::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0075C950 | `void * CTCCameraPointDefinitionBase::ScalarDeletingDestructor(unsigned int)` | `void * CTCCameraPointDefinitionBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0076D980 | `void * CTCBandit::ScalarDeletingDestructor(unsigned int)` | `void * CTCBandit::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00771250 | `void * CTCDriverBase::ScalarDeletingDestructor(unsigned int)` | `void * CTCDriverBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00782B20 | `void * CTCBoastingArea::ScalarDeletingDestructor(unsigned int)` | `void * CTCBoastingArea::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0079DD80 | `long CTreeOwner_0079dd80::Contains(long)` | `bool CTCPhysicalShieldSpell::GetAllowReactionsOnHit(CThing *)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0079F210 | `std::_Rb_tree_iterator<CThing *, std::_Nonconst_traits<CThing *>> std::_Rb_tree<CThing ...` | `std::_Rb_tree_iterator<CThing *, std::_Const_traits<CThing *>> std::_Rb_tree<CThing *, CThing *, std::_Identity<CThing *>, std::less<CThing *>>::find<CThing *>(CThing ...` | descriptive: one-source:caller-binding |
| 0x007BAD80 | `void * CTCTrespassable::ScalarDeletingDestructor(unsigned int)` | `void * CTCTrespassable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007CBEA0 | `void * CTCGold::ScalarDeletingDestructor(unsigned int)` | `void * CTCGold::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009F0E30 | `unsigned long CRetailTree_009f0e30::Erase_CRetailTree_009f0e30(CRetailTree_009f0e30::SN...` | `void std::map<CCharString, unsigned long, std::less<CCharString>>::erase(std::_Rb_tree_iterator<std::pair<CCharString const, unsigned long>, std::_Nonconst_traits<std:...` | descriptive: one-source:caller-binding |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0042A34E | `std::_Rb_tree_node_base * std::_Rb_global<bool>::_Rebalance_for_erase(std::_Rb_tree_node_base *, std::_Rb_tree_node_b...` | 11 rows |
| 0x0045DEE9 | `void CPersistContext::TransferMap<bool, EOpinionReactionType>(std::map<EOpinionReactionType, bool, std::less<EOpinion...` | 0x0045DE67, 0x0045F178 |
| 0x0045F2EA | `void CPersistContext::TransferMap<float, EOpinion>(std::map<EOpinion, float, std::less<EOpinion>> &)` | 0x0045F178 |
| 0x00686830 | `CTCBase::~CTCBase(void)` | 10 rows |
| 0x00782E90 | `std::_Rb_tree_node<std::pair<unsigned __int64 const, CIntelligentPointer<CThing>>> * std::_Rb_tree<unsigned __int64, ...` | 0x00783240, 0x00783730 |
| 0x00783C50 | `void CTCBoastingCrowdControl::OnHeroBoast(CQuestManager::CBoast const *)` | 0x0056A980 |
| 0x0079F330 | `std::pair<std::_Rb_tree_iterator<CThing *, std::_Nonconst_traits<CThing *>>, bool> std::_Rb_tree<CThing *, CThing *, ...` | 0x0079E580 |
| 0x00843A80 | `CCreatureAction_PlayAnimation::CCreatureAction_PlayAnimation(CThingCreatureBase &, CCharString const &, float, CSound...` | 0x0056A980 |
| 0x00A01C10 | `CBaseIntelligentPointer::~CBaseIntelligentPointer(void)` | 0x004DCD2B, 0x006C1BE0 |

**Not a plain rename.** The rows had helper names and tree classes of their own, so that caller and callee did not have one name. The kit has 28 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01238C6C | `CIntelligentPointer<CThing>` | 1 | - | - | 1 | 0 | 0x004DCD0F 0x004DCD2B 0x006C1BC0 |
| 0x012407BC | `CTCKrakenTentacle` | 28 | - | - | 28 | 0 | 0x004DCD0F 0x004DCD2B |
| 0x0125D6A4 | `CTCBuyableHouse` | 28 | - | - | 28 | 0 | 0x006C1BC0 |
| 0x01265024 | `CTCAnimationBase` | 31 | - | - | 31 | 0 | 0x0070B680 |
| 0x012650A4 | `CTCAnimationComplex` | 32 | - | - | 32 | 0 | 0x0070B680 |
| 0x01266E84 | `CTCJackPillar` | 28 | - | - | 28 | 0 | 0x00731A00 |
| 0x01269B04 | `CTCCameraPointDefinitionBase` | 36 | - | - | 36 | 0 | 0x0075C950 |
| 0x0126A534 | `CTCBandit` | 28 | - | - | 28 | 0 | 0x0076D980 |
| 0x0126A79C | `CTCDriverBase` | 30 | - | - | 30 | 0 | 0x00771250 |
| 0x0126B314 | `CTCBoastingArea` | 28 | - | - | 28 | 0 | 0x00782B20 |
| 0x0126DD9C | `CTCTrespassable` | 28 | - | - | 28 | 0 | 0x007BAD80 |
| 0x0126ED04 | `CTCGold` | 28 | - | - | 28 | 0 | 0x007CBEA0 |

**Renamed homes.** 23 homes change their name. 14 of the new names are in the PDBs. Not in this spelling in a PDB: 0x0045DEBA 0x0057926B 0x00579300 0x0057FE82 0x005B1D09 0x005B1D71 0x005BACBD 0x0079F210 0x009F0E30; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x0045DEBA | `?Map_EraseNode@MapEraseState@@QAEXK@Z` | `?erase@?$_Rb_tree@W4EOpinionReactionType@@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@U?$_Select1st@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@U?$less@W4EOpinionReactionType@@@3@V?$allocator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EOpinionReactionType@@_N@std@@@2@@2@@Z` |
| 0x004DCD0F | `?CTCKrakenTentacle_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCKrakenTentacle@@UAEPAXI@Z` |
| 0x004DCD2B | `??1CTCKrakenTentacle@@QAE@XZ` | `??1CTCKrakenTentacle@@UAE@XZ` |
| 0x0056A980 | `?BoastTaken@CTCBoastUI@@QAEXPBUCBoast@@@Z` | `?BoastTaken@CTCBoastUI@@QAEXPBVCBoast@CQuestManager@@@Z` |
| 0x0057926B | `?ListNode_RemoveByData@MapEraseState@@QAEXK@Z` | `?erase@?$_Rb_tree@W4EHeroAbility@@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroAbility@@@3@V?$allocator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EHeroAbility@@PAVCComponent@NUISystem@@@std@@@2@@2@@Z` |
| 0x00579300 | `?Container_EraseNode@MapEraseState@@QAEXK@Z` | `?erase@?$_Rb_tree@W4EHeroTrainableStatType@@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@3@U?$less@W4EHeroTrainableStatType@@@3@V?$allocator@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4EHeroTrainableStatType@@PAVCComponent@NUISystem@@@std@@@2@@2@@Z` |
| 0x0057FE82 | `?Container_EraseAndFree@MapEraseState@@QAEXK@Z` | `?erase@?$_Rb_tree@PAXU?$pair@QAXM@std@@U?$_Select1st@U?$pair@QAXM@std@@@2@U?$less@PAX@2@V?$allocator@U?$pair@QAXM@std@@@2@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAXM@std@@U?$_Nonconst_traits@U?$pair@QAXM@std@@@2@@2@@Z` |
| 0x005B1D09 | `?Container_EraseOne_And_Free@MapEraseState@@QAEXK@Z` | `?erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@4@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@JJ@std@@@std@@@2@@2@@Z` |
| 0x005B1D71 | `?Container_EraseOne_And_Free2@MapEraseState@@QAEXK@Z` | `?erase@?$_Rb_tree@PAVCComponent@NUISystem@@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Select1st@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@U?$less@PAVCComponent@NUISystem@@@4@V?$allocator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@4@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@PAVCList@2@@std@@@2@@2@@Z` |
| 0x005BACBD | `?RBTree_EraseNode@MapEraseState@@QAEXK@Z` | `?erase@?$_Rb_tree@W4EClothingSuitPart@@W41@U?$_Identity@W4EClothingSuitPart@@@std@@U?$less@W4EClothingSuitPart@@@3@V?$allocator@W4EClothingSuitPart@@@3@@std@@QAEXU?$_Rb_tree_iterator@W4EClothingSuitPart@@U?$_Nonconst_traits@W4EClothingSuitPart@@@std@@@2@@Z` |
| 0x006C1BC0 | `?CTCBuyableHouse_scalar_deleting_destructor@@YIPAXPAVCTCBuyableHouse@@HI@Z` | `??_GCTCBuyableHouse@@UAEPAXI@Z` |
| 0x006C1BE0 | `??1CTCBuyableHouse@@QAE@XZ` | `??1CTCBuyableHouse@@UAE@XZ` |
| 0x0070B680 | `?ScalarDeletingDestructor@CTCAnimationBase@@QAEPAXI@Z` | `??_GCTCAnimationBase@@UAEPAXI@Z` |
| 0x00731A00 | `?ScalarDeletingDestructor@CTCJackPillar@@QAEPAXI@Z` | `??_GCTCJackPillar@@UAEPAXI@Z` |
| 0x0075C950 | `?ScalarDeletingDestructor@CTCCameraPointDefinitionBase@@QAEPAXI@Z` | `??_GCTCCameraPointDefinitionBase@@UAEPAXI@Z` |
| 0x0076D980 | `?ScalarDeletingDestructor@CTCBandit@@QAEPAXI@Z` | `??_GCTCBandit@@UAEPAXI@Z` |
| 0x00771250 | `?ScalarDeletingDestructor@CTCDriverBase@@QAEPAXI@Z` | `??_GCTCDriverBase@@UAEPAXI@Z` |
| 0x00782B20 | `?ScalarDeletingDestructor@CTCBoastingArea@@QAEPAXI@Z` | `??_GCTCBoastingArea@@UAEPAXI@Z` |
| 0x0079DD80 | `?Contains@CTreeOwner_0079dd80@@QAEJJ@Z` | `?GetAllowReactionsOnHit@CTCPhysicalShieldSpell@@QAE_NPAVCThing@@@Z` |
| 0x0079F210 | `?find@?$_Rb_tree@PAVCThing@@PAV1@U?$_Identity@PAVCThing@@@std@@U?$less@PAVCThing@@@3@V?$allocator@PAVCThing@@@3@@std@@QAE?AU?$_Rb_tree_iterator@PAVCThing@@U?$_Nonconst_traits@PAVCThing@@@std@@@2@ABQAVCThing@@@Z` | `??$find@PAVCThing@@@?$_Rb_tree@PAVCThing@@PAV1@U?$_Identity@PAVCThing@@@std@@U?$less@PAVCThing@@@3@V?$allocator@PAVCThing@@@3@@std@@QBE?AU?$_Rb_tree_iterator@PAVCThing@@U?$_Const_traits@PAVCThing@@@std@@@1@ABQAVCThing@@@Z` |
| 0x007BAD80 | `?ScalarDeletingDestructor@CTCTrespassable@@QAEPAXI@Z` | `??_GCTCTrespassable@@UAEPAXI@Z` |
| 0x007CBEA0 | `?ScalarDeletingDestructor@CTCGold@@QAEPAXI@Z` | `??_GCTCGold@@UAEPAXI@Z` |
| 0x009F0E30 | `?Erase_CRetailTree_009f0e30@CRetailTree_009f0e30@@QAEKPAUSNode@1@@Z` | `?erase@?$map@VCCharString@@KU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@K@std@@@3@@std@@QAEXU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@K@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@K@std@@@2@@2@@Z` |

**Deleting destructors.** 10 homes of slot 0 had a made-up name and a hand-written body. The compiler writes this function beside the class table, and the file of another row of the class, mostly the constructor's, emits it now byte for byte as in Fable.exe. So each of these rows is a thin row of that file, without code of its own: 0x004DCD0F 0x006C1BC0 0x0070B680 0x00731A00 0x0075C950 0x0076D980 0x00771250 0x00782B20 0x007BAD80 0x007CBEA0. The gate does not ask a HOME_CHANGE line for a deleting destructor.

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x0045DE67 | COpinionReactionMaskDef CPersistContext CReactionEnabledMap CReactionIterator SReactionNode | none |
| 0x0045DEBA | MapEraseState | none |
| 0x0045F178 | COpinionSet COpinionSourceDef CRetailMap SMapNode SRbNode iterator | CPersistContext |
| 0x004DCD2B | CCharString CDefPointeeBase CDefPointer CIntelligentPointer CTCBase CTCKrakenTentacle | none |
| 0x0056A980 | CBoastIterator CBoastMap SBoastNode _Rb_tree_node_base | CBoast CBoastList CCharString CChildVector CComponent CCreatureActionBase CCreatureAction_PlayAnimation CGameCameraManager CGameWorldCalls CMainGameComponent CMenuEntry CPlayerGui CQuestManager CSoundPair CTBaseSingletonNoDefaultAlloc CTCBoastUI CTCBoastingCrowdControl CThing CThingCreatureBase CWideString SChild SInterfaceEntry SListNode |
| 0x0057926B | MapEraseState | none |
| 0x00579300 | MapEraseState | none |
| 0x0057FE82 | MapEraseState | none |
| 0x005B1D09 | MapEraseState | none |
| 0x005B1D71 | MapEraseState | none |
| 0x005BACBD | MapEraseState | none |
| 0x006C1BC0 | CTCBuyableHouse | none |
| 0x006C1BE0 | CDefPointeeBase CDefPointer CIntelligentPointer CTCBase | CTCBuyableHouse |
| 0x0070B680 | CTCAnimationBase | none |
| 0x00731A00 | CTCJackPillar | none |
| 0x0075C950 | CTCCameraPointDefinitionBase | none |
| 0x0076D980 | CTCBandit | none |
| 0x00771250 | CTCDriverBase | none |
| 0x00782B20 | CTCBoastingArea | none |
| 0x00783240 | CHeroCrowdMap CTCBase CTCBoastingCrowdControl CThing _Node _Rb_global _Rb_tree_node_base pair | none |
| 0x00783730 | CBaseIntelligentPointer CHeroCrowdMap CHeroCrowdNode CIntelligentPointer CTCBase CTCBoastingCrowdControl CThing | none |
| 0x0079DD80 | CRetailTree_longkey CTreeOwner_0079dd80 iterator node | none |
| 0x0079E580 | CTCPhysicalShieldSpell CThingSet _Node _Rb_global _Rb_tree_node_base iterator pair | none |
| 0x0079F210 | _Const_traits _Identity _Nonconst_traits _Rb_tree _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less pair | none |
| 0x007BAD80 | CTCTrespassable | none |
| 0x007CBEA0 | CTCGold | none |
| 0x009F0E30 | CRetailTree_009f0e30 SNode | none |

**Tests.** All 28 rows have new tests. Each links the object of its row and does not link without it; the old tests held a copy of the function. Each new test was run again with one error at a time in the row or in the shared header it uses: 124 errors, 124 found, one of them by a crash of the test (0x00783730, a null pointer that is no longer asked for).

**Comments.** Head comments that named a helper name the real function now.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 9, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 356 slots of the 12 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?Release@?$CDefPointer@$$CBVCKrakenTentacleDef@@@@QAEXXZ` (home 0x004D6B20) in 0x004DCD0F, 0x004DCD2B
  - `??1?$CDefPointer@$$CBVCKrakenTentacleDef@@@@QAE@XZ` (home 0x004D9AC7) in 0x004DCD0F, 0x004DCD2B

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0042A34E: 42 rows; 0x00686830: 0x00702BF0, 0x007E5B10, 0x007E7ED0; 0x00A01C10: 11 rows.
- Three calls of renamed functions stand in functions without a row, so no landed text names them: 0x005794FC calls 0x0057926B, 0x00579591 calls 0x00579300, 0x0079F3FB calls 0x0079F210. callkit.py counts them as 3 groups to look at.
- 0x0056A980 keeps its own views of the game classes it uses.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 28.
- Behaviour tests (`logs/kit_tests.log`): 28 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 28 rows pass, 0 stop.
- Call targets (step 4c): C_NR407_2: 100 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NR407_2: 28 rows read, 1 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 28 row objects, 0 clashes; 26 new self names, 1 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 4; NONAME lines 1.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NR407_2 renamed homes 26 call sites 33 groups to look at 3
- Local classes (`local_models.py`): 28 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 319 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 19 homes, 0x0045DEBA, 0x004DCD0F, 0x004DCD2B, 0x0057926B, 0x00579300, 0x0057FE82, 0x005B1D09, 0x005B1D71, 0x005BACBD, 0x006C1BC0, 0x0070B680, 0x00731A00, 0x0075C950, 0x0076D980, 0x00771250, 0x00782B20, 0x007BAD80, 0x007CBEA0, 0x009F0E30, go from strong to pick-any: 10 deleting destructors, 8 template functions and members of class templates (0x0045DEBA, 0x0057926B, 0x00579300, 0x0057FE82, 0x005B1D09, 0x005B1D71, 0x005BACBD, 0x009F0E30), 1 with the reason in HOME_CHANGE.tsv (0x004DCD2B).
- Built objects compared with Fable.exe itself: 28 of 28 rows equal in all bytes and every target (exe.py), and in exception tables, strings and unwind blocks (copiesonly.py --retail).
- Full gate, all steps, on this stage: GATES_PASS on 6ca02e1645 (`logs/land_check.log`).

## Landing

- Queue subject: land: 28 rows of the component classes and tree containers stand on the shared classes and the STLport templates, under the names of the PDBs or, for template instances, of their callers (28 rows)
- Body: Work of the combined order (names and wrong copies). Ten deleting destructors and one destructor of component classes come from the file of a constructor that writes the class table; eight erase functions and the two crowd lists stand on the shared std::map and _Rb_tree; CTCPhysicalShieldSpell uses std::set and its find is the const one, as in Fable.exe. No function changes its bytes.
