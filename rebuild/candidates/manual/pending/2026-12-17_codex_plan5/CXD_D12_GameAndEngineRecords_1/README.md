# CXD_D12_GameAndEngineRecords_1

Base: 4618c31bf292db07ada05cb9b42234f0198e1d81

The pending checker accepted 34 open names from the 57 retail addresses reviewed. LEFT.tsv lists the 23 unresolved copies. This kit contains decisions only. It includes no staged files or landing-gate results.

## Integration

- At 0054ff70 and 0054ff80 preserve the CText slot positions and coordinate with the shared NUISystem_CText.h model for the existing slots 94 and 95. Their common byte is Unavailable at +189h.
- The paired CMessageEvent setters correspond to the two trailing smart pointers in 00687310. Keep the CTCLightningOrb methods separate from the three node setters called by 007f26b0. The latter already have direct typed bindings at 007f39a0, 007f39f0 and 007f3a40.
- Keep the CAnimInit list type in sync with CXD_C10_GameplayContainers_1. The allocator argument here matches the _List_base constructor in CXD_C11_ListLifetime_1. The lightning vector cleanup goes through 004dfc27. Its label on the older model disagrees with the typed binder at 007f47f0. Preserve the separate 004d799a hold in CXD_C10_TreeStorage_1.
- At 007b5590 use the inline static accessor convention of 0066fa10. Confirm the COMDAT selection of any additional definition against the existing inline in 007b5680 before porting. Use the default allocator when reconciling 00440550 with the caller's local vector model.

## Evidence

Retail addresses identify code and tables in the target executable. PDB addresses support exact spellings in the named builds. For the out-of-line copies without direct references, the retail assignments rely on the adjacent typed operations, field layouts and code shapes described below. In particular 0040f560 and 00701e40 have no direct caller. STLport spellings were independently formed with the VC7.1 compiler.

### UI, map and inventory records

- **0047b590**  `void __fastcall std::_Construct<class CHeroLogBook::CQuestObjectiveDesc, class CHeroLogBook::CQuestObjectiveDesc>(class CHeroLogBook::CQuestObjectiveDesc *, class CHeroLogBook::CQuestObjectiveDesc const &)`  
  The placement copy initializes the objective ID, CCharString description and completion flag. CHeroLogBook::CQuestObjectiveDesc is a class in both symbol sets. Use the two-type STLport helper as at 00ad75d0.
- **0050b470**  `public: __thiscall CDrawMapInfo::CDrawMapInfo(void)`  
  The default constructor immediately precedes the typed copy at 0050b490. In the 32-byte Ego_r record the only nontrivial member is StaticMeshName at +8, the exact string constructed here. One-PDB spelling at FableWin 01c85f10.
- **0054ff70**  `public: virtual void __thiscall NUISystem::CText::MakeUnavailable(void)`  
  Slot 92 at 01249e3c in the CText table 01249ccc sets Unavailable at +189h. The paired ordinary clear at slot 94 is 0054ff90. FableWin places these two setters in slot order. One-PDB spelling at FableWin 0228adb0.
- **0054ff80**  `public: virtual void __thiscall NUISystem::CText::MakeUnavailableDynamically(void)`  
  Slot 93 at 01249e40 in the CText table 01249ccc sets the same +189h byte. The dynamic clear at slot 95 is 0054ffa0. CMenuEntry 0053d000 calls this slot for its text child. Spelling confirmed by Ego_r 005ca110 and FableWin 0228add0.
- **0055dee0**  `public: __thiscall CTCHeroOnlineScoreboard::CClanInfo::CClanInfo(void)`  
  Ego_r CClanInfo matches all five fields. Name, ClanID, Description, HomePageURL and NumMembers appear at +0, +4, +8, +ch and +10h. Both integer fields start at minus one. The nested type also appears in the list insertion at 00567790. One-PDB spelling at FableWin 022e11e0.
- **00613d20**  `void __fastcall std::_Construct<class CTCInventoryMap::CUIMiniMapMarker, class CTCInventoryMap::CUIMiniMapMarker>(class CTCInventoryMap::CUIMiniMapMarker *, class CTCInventoryMap::CUIMiniMapMarker const &)`  
  Placement copy of the 28-byte region, def name, location and UI marker fields. The binder at 00618860 calls the nested class copy at 00612980. Both PDBs give class key V.
- **0066c630**  `public: void __thiscall CRegionMinimap::SetRegionMapExtents(class CMap const &)`  
  0066cc40 to 0066c630. InitialiseRegionMinimapSize expands the region bounds using each CMap world rectangle here. The two PDBs specify const CMap reference, correcting the local integer declaration. Spelling confirmed by Ego_r 006a12c0 and FableWin 02185c00.
- **006d65c0**  `public: void __thiscall CTCHeroExperience::SetExperienceSpentOnStat(enum EHeroTrainableStatType, long)`  
  00572672 to 006d65c0. UpdateExternalExperienceSpendStat obtains the hero experience object and forwards the enum index and amount. The store updates ExperienceSpentOnStats at +44h. Spelling confirmed by Ego_r 00587c20 and FableWin 01eefc10.

### Gameplay objects and persistence

- **00675be0**  `public: __thiscall CPersistTraits<class CRandomAppearanceMorph>::CPersistTraits<class CRandomAppearanceMorph>(void)`  
  Ego_r gives a single DefaultVal at +0 for these traits. This delegates to the CRandomAppearanceMorph constructor at 0086c4d0. Transfer 00676740 builds the same default in the CCreatureDef unit beside the morph destructor and assignment. One-PDB spelling at FableWin 01fc4a20.
- **006a5250**  `public: float __thiscall CThingPhysical::GetMinHealth(void) const`  
  Between InitialActivate 006a5230 and SetMaxHealth 006a5260, this reads the float at [this+70h]+54h. InternalModifyHealth 006a62e0 identifies these exact retail offsets as PBaseDef and MinimumHealth. Spelling confirmed by Ego_r 00684340 and FableWin 01f20ba0.
- **006baa40**  `public: __thiscall CPersistTraits<class CFaction>::CPersistTraits<class CFaction>(void)`  
  The Ego_r traits specialization contains just CFaction DefaultVal at +0. The sole call here is CFaction construction at 006ba420. Transfer 006babd0 builds the same default before the traits transfer calls at 006ba8b0 and 006ba030. One-PDB spelling at FableWin 02446f00.
- **006ca8b0**  `public: void __thiscall CEngineTextureMorphSet::ClearAll(void)`  
  0071de80 to 006ca8b0 to 006cb2d0. UpdateTextureMorphs clears this set before invoking AddTextureMorph 006ca950. This erases the entire CEngineTextureMorph vector at +0 using its typed erase operation. Spelling confirmed by Ego_r 0056ce70 and FableWin 01e5f790.
- **00701e40**  `public: void __thiscall COpinionSet::TransferBinaryOut(class CDataOutputStream &) const`  
  The opinion group has matching TransferBinaryIn at 007020d0 and CReactionMatch_Sphere reading its Centre at 007019a2. COpinionSet consists solely of CArray<float> OpinionValues at +0. This writes its signed count followed by four bytes per entry. No direct retail caller. One-PDB spelling at FableWin 01f19d60.
- **007b5130**  `public: virtual __thiscall CTCGuard::~CTCGuard(void)`  
  007b5110 to 007b5130. The guard deleting destructor first calls this ordinary virtual destructor. It releases the +14h member and the counted pointer before CTCBase teardown. One-PDB spelling at FableWin 026db810.
- **007b5590**  `public: static class CCharString __fastcall CActivateQuestDef::StatGetTypeName(void)`  
  The CActivateQuestDef literal is constructed with length minus one. The fastcall hidden result arrives in ECX and returns in EAX. GetSubDef at 007b5680 inlines this exact operation. The same static accessor convention is landed at 0066fa10. One-PDB spelling at FableWin 026e59d0.

### Message and effect setters

- **006873d0**  `public: void __thiscall CMessageEvent::SetPOriginator(class CThing *)`  
  The preceding CMessageEvent copy 00687310 identifies POriginator at +48h and PTarget at +50h. This setter assigns the former through a temporary CIntelligentPointer<CThing>. One-PDB spelling at FableWin 020d8120.
- **00687420**  `public: void __thiscall CMessageEvent::SetPTarget(class CThing *)`  
  The second setter assigns the +50h CIntelligentPointer<CThing> following POriginator. This offset is PTarget in both the 00687310 retail copy and Ego_r layout. One-PDB spelling at FableWin 020d81a0.
- **007f3b10**  `public: void __thiscall CTCLightningOrb::SetPParent(class CThing &)`  
  Initialise 007f26b0 inlines this assignment at +ch before setting PTarget. FableWin separates the two orb setters from the node setters at retail 007f39a0, 007f39f0 and 007f3a40. Ego_r puts PParent at +ch. One-PDB spelling at FableWin 027af900.
- **007f3b60**  `public: void __thiscall CTCLightningOrb::SetPTarget(class CThing &)`  
  The second orb setter assigns PTarget at +14h through the same temporary pointer. Both orb parameters in 007f26b0 are CThing references. The separate node setter at +14h is bound at 007f39f0. One-PDB spelling at FableWin 027af980.
- **007fcd00**  `public: void __thiscall CTCKrakenTentacle::SetKraken(class CThing *)`  
  The nearby CreateTentacles 007fc210 explicitly assigns a temporary CIntelligentPointer<CThing> to the tentacle PKraken member at +10h. The same field is consumed at 007f1410 and 007f14f0. FableWin identifies the setter and its pointer parameter. One-PDB spelling at FableWin 02775c30.

### Container operations

- **0040f560**  `protected: void __thiscall std::deque<enum ETutorialCategory, class std::allocator<enum ETutorialCategory>>::_M_pop_front_aux(void)`  
  The preceding _Deque_base initializer 0040f4a0 belongs to PendingTutorialCategories at 0040cec0. The typed queue::pop 00410ed0 inlines this same 128-byte front-node release. The same group has push_back_aux at 004127e0 and the destructor 00412210. This out-of-line copy has no direct caller.
- **00440550**  `public: float * __thiscall std::vector<float, class std::allocator<float>>::erase(float *, float *)`  
  00d766c0 to 00440550. SetGuardsHealth clears GuardsHealthVector at +d0h by passing its begin and end float pointers. This shifts the tail with memmove and returns the destination. Include the default allocator omitted from the local caller model.
- **0046ffd0**  `public: void __thiscall std::vector<struct CAppearanceModifierGraphics::CEntry, class std::allocator<struct CAppearanceModifierGraphics::CEntry>>::resize(unsigned int, struct CAppearanceModifierGraphics::CEntry const &)`  
  0046fe40 to 0046fee9 to 0046ffd0. The graphics transfer loads the 24-byte CEntry records in MorphGraphics at retail +34h. This removes the tail at 00470019 or inserts missing entries at 0047005b. The second argument is the fill value.
- **004db674**  `public: __thiscall std::_List_base<class CAnimInit, class std::allocator<class CAnimInit>>::_List_base<class CAnimInit, class std::allocator<class CAnimInit>>(class std::allocator<class CAnimInit> const &)`  
  004de839 to 004db674. The allocator-taking base constructor creates the self-linked 34h-byte sentinel for QueuedAnims at +14h in CTCAnimatingObject. Its destructor 004db68f calls the matching clear at 004da3e7.
- **004e40a0**  `public: __thiscall std::vector<class CCountedPointer<class CTCLightningNode::CLightningBranch>, class std::allocator<class CCountedPointer<class CTCLightningNode::CLightningBranch>>>::~vector<class CCountedPointer<class CTCLightningNode::CLightningBranch>, class std::allocator<class CCountedPointer<class CTCLightningNode::CLightningBranch>>>(void)`  
  004e769f to 004e40a0 to 004dfc27. The ordinary node destructor first releases LightningBranches at +2ch. The constructor at 004e6d17 and Ego_r layout establish a vector of counted pointers to the nested branch type. The typed binding from 007f47f0 identifies 004dfc27 as the destroy loop for these same elements. One-PDB spelling at FableWin 01bc6c64.
- **00581132**  `public: void __thiscall std::vector<struct std::pair<class CRegion const *, class C3DVector>, class std::allocator<struct std::pair<class CRegion const *, class C3DVector>>>::push_back(struct std::pair<class CRegion const *, class C3DVector> const &)`  
  0057cb4b to 00581132 to 00580a7b. AddHousePosition constructs a 16-byte pair of const CRegion pointer and C3DVector. This appends it to HousePositions at +160h and delegates to the growth helper on overflow.
- **00758b00**  `public: __thiscall std::list<class CTCWound::CWound, class std::allocator<class CTCWound::CWound>>::~list<class CTCWound::CWound, class std::allocator<class CTCWound::CWound>>(void)`  
  00757680 to 00758b00. After withdrawing the texture decals, the component destructor frees its wound list and sentinel here. The nested class and list specialization occur in FableWin. The propagated SortTreeRecursively label belongs to another copy. One-PDB spelling at FableWin 01eb0bd0.

### Pair constructors and range copies

- **00433d75**  `class CWideString * __fastcall std::__copy_ptrs<class CWideString *, class CWideString *>(class CWideString *, class CWideString *, class CWideString *, struct std::__false_type const &)`  
  00433d75 to 00433cec. Passes the random-access tag and null distance to the typed assignment loop over mutable CWideString pointers.
- **004855f1**  `class CCharString * __fastcall std::__copy_ptrs<class CCharString *, class CCharString *>(class CCharString *, class CCharString *, class CCharString *, struct std::__false_type const &)`  
  004855f1 to 0048528f. The typed downstream loop copies mutable CCharString pointers forward. The wrapper supplies the tag and null distance.
- **00579044**  `struct CTCInventoryExperience::ExperienceSpendInfo * __fastcall std::__copy_ptrs<struct CTCInventoryExperience::ExperienceSpendInfo *, struct CTCInventoryExperience::ExperienceSpendInfo *>(struct CTCInventoryExperience::ExperienceSpendInfo *, struct CTCInventoryExperience::ExperienceSpendInfo *, struct CTCInventoryExperience::ExperienceSpendInfo *, struct std::__false_type const &)`  
  00579044 to 00578c50. The helper copies mutable 12-byte spend records forward. Use the struct key from both PDBs and the landed helper for CTCInventoryExperience::ExperienceSpendInfo.
- **0057f97d**  `class CHeroMarriageInfo * __fastcall std::__copy_backward_ptrs<class CHeroMarriageInfo *, class CHeroMarriageInfo *>(class CHeroMarriageInfo *, class CHeroMarriageInfo *, class CHeroMarriageInfo *, struct std::__false_type const &)`  
  0057f97d to 0057f338. The helper decrements the end and output pointers before assigning each 24-byte CHeroMarriageInfo record. Both ranges are mutable.
- **0071f9f0**  `public: __thiscall std::pair<long, class CDateAndTime>::pair<long, class CDateAndTime>(void)`  
  The typed tree search 0071f890 and placement copy 0071f4e0 use the CTCHeroMorph map with mapped pair<long,CDateAndTime>. This zeroes the first word and constructs its date at +4. This no-argument copy differs from 0071f3d0, which pops an extra argument. One-PDB spelling at FableWin 01e51c30.
- **00748530**  `public: __thiscall std::pair<class CIntelligentPointer<class CThing const>, class NStealth::CDangerStatus>::pair<class CIntelligentPointer<class CThing const>, class NStealth::CDangerStatus><class CThing const *, class NStealth::CDangerStatus>(struct std::pair<class CThing const *, class NStealth::CDangerStatus> const &)`  
  Neighboring searches 007485f0 and 00748690 use pair<CIntelligentPointer<const CThing>, NStealth::CDangerStatus>. This converts a raw pointer then copies the status and timer. FableWin 025959d0 makes the source pair and 02595a20 converts it. Use the STLport const-reference overload.
- **00788fe6**  `struct std::pair<class CIntelligentPointer<class CThing>, long> * __fastcall std::__copy_ptrs<struct std::pair<class CIntelligentPointer<class CThing>, long> *, struct std::pair<class CIntelligentPointer<class CThing>, long> *>(struct std::pair<class CIntelligentPointer<class CThing>, long> *, struct std::pair<class CIntelligentPointer<class CThing>, long> *, struct std::pair<class CIntelligentPointer<class CThing>, long> *, struct std::__false_type const &)`  
  00788fe6 to 00788f76 to 00788df0. The typed element assignment and 0080e4e0 binder both give pair<CIntelligentPointer<CThing>,long>. This forwards mutable ranges to the forward copy.

## Later evidence in this run

The counts above describe the original screening. The following LEFT entries have newer evidence. Use the listed folder for each current disposition.

- 0069d000, 00738780  CXD_D12_MapAndGameplay_1 (proposal only).
- 00765d00  CXD_D12_QuestData_2 (proposal only).
