# CXD_C10_GameAndEngineHelpers_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

The tracker on this base lists all 40 targets as open. The pending checker passed 37 proposals and three remain in LEFT.tsv. This is a decisions-only kit for shared game and engine types. It includes no staged source changes or landing gate results.

## Integration

- Check the CYesNo secondary tables together. The +4 and +24 adjustments are separate compiler thunks that enter the same deleting destructor.
- Keep the two holy-site helper copies separate. CWorld at 004a0940 and CPlayer at 00488b20 bind the same local CopyHolySites declaration to different addresses. The proposal at 004adcb0 keeps its existing descriptive name and adopts the iterator types from 0048d5c0. The checker classifies the specialization as std because of the iterator types. The operation name remains descriptive. The CPlayer row is outside this group.
- The first spelling check found two existing names. The caller chain at 005dd670 and the typed companion insertion at 005e07f0 resolve 005e0a00 as an animation operation. The const CanUnload traversal at 00a25a70 identifies 00a29e70 as the const iterator increment. Keep the existing context-sensitive item operation at 005930c4 and the mutable increment at 00a29da0.
- Reconcile the deque destruction path at 00913cc0 and 009137c0 with the allocator and element types at 009137f0 and 00913930. Both call the protected member at 00913690.
- At 00a96810 preserve the existing DestructArray helper but restore N3DPrimitive scope and the class tag on the block type. The evidence identifies the block layout and the operation. It does not establish the original helper name.

## Evidence

The witness addresses for Ego_r and FableWin refer to those builds. The call paths and vtable references are retail addresses.

- **0040f390**  `public: char * __thiscall std::vector<char, class std::allocator<char>>::erase(char *, char *)`  
  008f8440 to 0040f390. LSocket::TryToSendDataFromQueue removes the transmitted byte range using the char vector and returns the first remaining position.
- **0042983f**  `[thunk]: public: virtual void * __thiscall NUISystem::CYesNo::'vector deleting dtor''adjustor{4}'(unsigned int)`  
  The secondary CYesNo table 0122f85c selects this deleting thunk. It subtracts 4 from this and jumps to 004298f3. The primary table is 0122f884 and FableWin 01ae772c gives the deleting destructor. Use the adjustor form as at 0053ce87. FableWin publics 01b31538 and the carved PUB32 record confirm this spelling.
- **00429847**  `[thunk]: public: virtual void * __thiscall NUISystem::CYesNo::'vector deleting dtor''adjustor{24}'(unsigned int)`  
  The secondary CYesNo table 0122f854 selects this deleting thunk. It subtracts 24 from this and jumps to 004298f3. The primary table is 0122f884 and FableWin 01ae772c gives the deleting destructor. Use the adjustor form as at 0053ce87.
- **004437e0**  `public: static void __fastcall CCountedPointer<class NPlayerGui::CDrawAutoPickups>::DeleteData(void *)`  
  0043b570 to 00444600 to 004437e0. The CPlayerGui constructor calls the typed Reset for NPlayerGui::CDrawAutoPickups. It installs this function as the control block deletion callback. The repeated Catch label does not describe the operation. One-PDB spelling at FableWin 01a8b0d0.
- **004438b0**  `public: static void __fastcall CCountedPointer<class NPlayerGui::CDrawScriptScreenText>::DeleteData(void *)`  
  0043b570 to 004447c0 to 004438b0. The CPlayerGui constructor calls the typed Reset for NPlayerGui::CDrawScriptScreenText. It installs this function as the control block deletion callback. The repeated Catch label does not describe the operation. One-PDB spelling at FableWin 01a8b2b0.
- **00443980**  `public: static void __fastcall CCountedPointer<class NPlayerGui::CDrawWorldTime>::DeleteData(void *)`  
  0043b570 to 00444910 to 00443980. The CPlayerGui constructor calls the typed Reset for NPlayerGui::CDrawWorldTime. It installs this function as the control block deletion callback. The repeated Catch label does not describe the operation. One-PDB spelling at FableWin 01a8b3a0.
- **004439e0**  `public: static void __fastcall CCountedPointer<class NPlayerGui::CDrawLetterBoxBlackBars>::DeleteData(void *)`  
  0043b570 to 004449f0 to 004439e0. The CPlayerGui constructor calls the typed Reset for NPlayerGui::CDrawLetterBoxBlackBars. It installs this function as the control block deletion callback. The repeated Catch label does not describe the operation. One-PDB spelling at FableWin 01a8b440.
- **00443ac0**  `public: static void __fastcall CCountedPointer<class NPlayerGui::CDrawSpiritScores>::DeleteData(void *)`  
  0043b570 to 00444bb0 to 00443ac0. The CPlayerGui constructor calls the typed Reset for NPlayerGui::CDrawSpiritScores. It installs this function as the control block deletion callback. The repeated Catch label does not describe the operation. One-PDB spelling at FableWin 01a8b580.
- **00443b20**  `public: static void __fastcall CCountedPointer<class NPlayerGui::CDrawMouseCursor>::DeleteData(void *)`  
  0043b570 to 00444c90 to 00443b20. The CPlayerGui constructor calls the typed Reset for NPlayerGui::CDrawMouseCursor. It installs this function as the control block deletion callback. The repeated Catch label does not describe the operation. One-PDB spelling at FableWin 01a8b670.
- **00447390**  `public: void __thiscall CGamePlayerInterface::ReapplyControlScheme(void)`  
  00407370 to 00447390. ApplyValues refreshes the main player interface. The helper passes the saved scheme at +7a4h to SetControlScheme. Spelling confirmed by Ego_r 00444920 and FableWin 01a98d80.
- **0047bca0**  `void __fastcall std::_Destroy<class CHeroLogBook::CQuestObjectiveDesc *>(class CHeroLogBook::CQuestObjectiveDesc *, class CHeroLogBook::CQuestObjectiveDesc *)`  
  0047be50 to 0047bca0. Assignment destroys the excess range of 12-byte objective descriptions. The typed copy and uninitialized copy at 0047b8e0 and 0047b830 identify the nested CHeroLogBook element.
- **0048db98**  `public: bool __thiscall CSubtitleRenderer::IsThirdButtonActive(void) const`  
  0068c880 to 0048db98. ProcessInput calls this on the CPlayerGui subtitle renderer at +18h in the third-answer branch. It checks for a nonempty button label. The adjacent methods also operate on this renderer. Spelling confirmed by Ego_r 00496bfb and FableWin 01a64f1d.
- **004adcb0**  `class std::back_insert_iterator<class std::vector<class CThing *>> __fastcall CopyIfFlagSet<struct std::_List_iterator<class CThing *>, class std::back_insert_iterator<class std::vector<class CThing *>>>(struct std::_List_iterator<class CThing *>, struct std::_List_iterator<class CThing *>, class std::back_insert_iterator<class std::vector<class CThing *>>)`  
  004a0940 to 004adcb0 to 0048d0d0. TeleportHeroToHSP copies the flagged subset of HolySites into a vector of CThing pointers before matching a script name. The helper tests the +d4h byte in each list element, then calls vector overflow at 0048d0d0. Keep the existing descriptive function name with the typed input and output iterators from the parallel CPlayer implementation at 0048d5c0.
- **004b7550**  `class CRegion const ** __fastcall std::__find<class CRegion const **, class CRegion const *>(class CRegion const **, class CRegion const **, class CRegion const *const &, struct std::random_access_iterator_tag const &)`  
  004b3860 to 004b7550. CQuestManager::CActiveQuest::AddPRegion searches a pointer range before adding a region. The typed binder uses pointers to const CRegion and a random-access tag.
- **004e2763**  `public: virtual __thiscall CTCDHeroSuit::~CTCDHeroSuit(void)`  
  004e2747 to 004e2763. The deleting destructor at slot zero of 01242004 calls this body. Its vector cleanup at +10h matches CTCDHeroSuit in the Ego_r layout. Spelling confirmed by Ego_r 004fe3c1 and FableWin 01ba8ea5.
- **004fe510**  `public: void __thiscall CWorldMap::ApplyScriptedMapBrush(class CCharString const &, bool)`  
  0088f480 to 004fe510 to 00820b80. ApplyScriptBrush forwards the name to the world map. This overload delegates to CMap with the name and the flag. Spelling confirmed by Ego_r 004d17c0 and FableWin 01c847c0.
- **005e0a00**  `struct std::pair<enum EAnimComponent, class CIVCountedPointer<class CAnimComponentBase>> * __fastcall std::__copy_backward<struct std::pair<enum EAnimComponent, class CIVCountedPointer<class CAnimComponentBase>> *, struct std::pair<enum EAnimComponent, class CIVCountedPointer<class CAnimComponentBase>> *, int>(struct std::pair<enum EAnimComponent, class CIVCountedPointer<class CAnimComponentBase>> *, struct std::pair<enum EAnimComponent, class CIVCountedPointer<class CAnimComponentBase>> *, struct std::pair<enum EAnimComponent, class CIVCountedPointer<class CAnimComponentBase>> *, struct std::random_access_iterator_tag const &, int *)`  
  005dd670 to 005e3ad0 to 005e2e00 to 005e26e0 to 005e0a00. The animation sort and the companion 005e0fa0 to 005e07f0 identify pair<EAnimComponent,CIVCountedPointer<CAnimComponentBase>>. The eight-byte assignment updates the IV count. The priority comparator label in the middle of the path conflicts with both endpoints. Its item type belongs to 005930c4.
- **006c3a70**  `public: static void __fastcall CCountedPointer<class C3DSkeletalMorphTarget>::DeleteData(void *)`  
  00a45260 to 006c3ac0 to 006c3a70. PeekCombinedMorph uses the typed Reset of C3DSkeletalMorphTarget. That reset registers this callback. Spelling confirmed by Ego_r 0071bb70 and FableWin 023e4af0.
- **007701c0**  `protected: void __thiscall std::vector<struct std::pair<class CCharString, class CCharString>, class std::allocator<struct std::pair<class CCharString, class CCharString>>>::_M_clear(void)`  
  007704a0 to 007701c0. The insertion overflow releases the previous vector allocation. Its pair of two CCharString values agrees with the typed copying helper 0076f700.
- **008076d0**  `class NPlayerTargeting::CTargetPoint * __fastcall std::__copy_backward<class NPlayerTargeting::CTargetPoint *, class NPlayerTargeting::CTargetPoint *, int>(class NPlayerTargeting::CTargetPoint *, class NPlayerTargeting::CTargetPoint *, class NPlayerTargeting::CTargetPoint *, struct std::random_access_iterator_tag const &, int *)`  
  0080b050 to 0080aa60 to 008076d0. The typed target-point linear insertion shifts the existing elements backward. Use NPlayerTargeting::CTargetPoint.
- **0081d620**  `public: void __thiscall std::vector<struct std::pair<enum EHeroMorphType, class CTextureMorphEntry>, class std::allocator<struct std::pair<enum EHeroMorphType, class CTextureMorphEntry>>>::push_back(struct std::pair<enum EHeroMorphType, class CTextureMorphEntry> const &)`  
  0081b2a0 to 0081d620 to 0081c890. The morph map adds a 24-byte pair. The keyed EHeroMorphType value and texture-morph element are confirmed by the typed final insertion sort at 0081d340.
- **0084b690**  `public: virtual __thiscall NEntityEvents::CEventExpressionPerformedTo::~CEventExpressionPerformedTo(void)`  
  0084b670 to 0084b690. The slot at 01274240 selects 0084b670. The value destructor releases a counted member and the PerformedBy intelligent pointer at +8. One-PDB spelling at FableWin 01dd0460.
- **0085b090**  `public: static void __fastcall CCountedPointer<class CCombatActionBase::CStrikeEvent>::DeleteData(void *)`  
  00859a70 to 0085b250 to 0085b090. SetupCombatStrikeEvents calls the typed adopting constructor, which stores this callback for CCombatActionBase::CStrikeEvent. Spelling confirmed by Ego_r 0083afb0 and FableWin 0282d220.
- **008e6fb0**  `enum EWeaponClass * __fastcall std::__find<enum EWeaponClass *, enum EWeaponClass>(enum EWeaponClass *, enum EWeaponClass *, enum EWeaponClass const &, struct std::random_access_iterator_tag const &)`  
  008e7040 to 008e6fb0. IsAbilityValid checks the weapon class against CMeleeCombatAbilityDef::ValidWeaponClasses. Ego_r identifies an EWeaponClass range at +54h.
- **00913690**  `protected: void __thiscall std::_Deque_base<class CBezierCurve, class std::allocator<class CBezierCurve>>::_M_destroy_nodes(class CBezierCurve **, class CBezierCurve **)`  
  009130d0 to 00913cc0 to 00913690. AIAction_RandomFlyToPos destroys a local deque of CBezierCurve. Its destructor iterates over node buffers before freeing the map. The typed iterator destroy at 00913930 and map initialization at 009137f0 confirm the element and the allocator model. The base destructor at 009137c0 also uses this member.
- **00918150**  `public: virtual __thiscall CAIStateGroup_Gaze::~CAIStateGroup_Gaze(void)`  
  00918f70 to 00918150. The deleting destructors for GazeOutside, GazeAtHome and GazeAtWork converge here through 0128fe34, 0128fe7c and 0128fec4. GazeMarker at +14h is an intelligent pointer in the common base. One-PDB spelling at FableWin 02bb3b40.
- **0098d9f0**  `public: __thiscall CIndexedArray<class CCharString>::~CIndexedArray<class CCharString>(void)`  
  0098abf0 to 0098d9f0. The CShaderRenderManager destructor releases PSConstNames. Its Ego_r type is CIndexedArray<CCharString>. One-PDB spelling at FableWin 0302fcd0.
- **009922f0**  `public: __thiscall CASoundManager::CRegisteredBank::CRegisteredBank(class CASoundManager::CRegisteredBank const &)`  
  009919c0 to 009922f0. RegisterSoundBanks copies the nested bank record. The shared header and 00992510 companion destruction agree on the four strings and two counted members.
- **009d81e0**  `void __fastcall DisableVTuneCollection(void)`  
  00402510 to 009d81e0. Keep the GFMain helper spelling. The call clears the profiling byte at 013964a8, paired with the setter at 009d81c0.
- **009edfe0**  `void __fastcall std::_Construct<class CGenericVar, class CGenericVar>(class CGenericVar *, class CGenericVar const &)`  
  The placement copy installs table 0129c3e4, then copies the CGenericVar data members. The 28-byte Ego_r class matches the landed layout. No direct caller.
- **00a0a3f0**  `public: __thiscall CMeshBankManager::CMeshDataBankInfo::~CMeshDataBankInfo(void)`  
  The landed member cleanup releases the counted object at +4 then destroys the name. The neighboring placement copy at 00a0a650 identifies this nested record. No direct caller. One-PDB spelling at FableWin 03179790.
- **00a29e70**  `public: struct std::_Rb_tree_iterator<struct std::pair<unsigned long const, class CCountedPointer<class C3DAnimation2>>, struct std::_Const_traits<struct std::pair<unsigned long const, class CCountedPointer<class C3DAnimation2>>>> & __thiscall std::_Rb_tree_iterator<struct std::pair<unsigned long const, class CCountedPointer<class C3DAnimation2>>, struct std::_Const_traits<struct std::pair<unsigned long const, class CCountedPointer<class C3DAnimation2>>>>::operator++(void)`  
  00a25a70 to 00a29e70. C3DAnimationInfo::CAnimationData::CanUnload is const in Ego_r 00b61c90 and FableWin 03140ef0. The read-only traversal uses the const iterator. The insertion path at 00a2ccf0 uses the mutable increment at 00a29da0. Ego_r and the caller agree on unsigned long keys and CCountedPointer<C3DAnimation2> values.
- **00a31480**  `struct std::pair<unsigned long, class C3DHelperPoint> * __fastcall std::__copy_backward<struct std::pair<unsigned long, class C3DHelperPoint> *, struct std::pair<unsigned long, class C3DHelperPoint> *, int>(struct std::pair<unsigned long, class C3DHelperPoint> *, struct std::pair<unsigned long, class C3DHelperPoint> *, struct std::pair<unsigned long, class C3DHelperPoint> *, struct std::random_access_iterator_tag const &, int *)`  
  00a33780 to 00a31480. The linear insertion decision at 00a33780 uses an unsigned long key and C3DHelperPoint. Its backward shift agrees with the typed swap at 00a31220.
- **00a49b70**  `void __fastcall std::_Construct<class CLipSyncPhonemeSample, class CLipSyncPhonemeSample>(class CLipSyncPhonemeSample *, class CLipSyncPhonemeSample const &)`  
  The landed placement copy reconstructs CLipSyncPhonemeSample. The vector element spelling is confirmed by FableWin 03112100. No direct caller.
- **00a96810**  `void __fastcall DestructArray<class N3DPrimitive::CAnimatedBlock>(class N3DPrimitive::CAnimatedBlock *, unsigned long)`  
  00a901e0 to 00a96810. FreeData calls this with AnimatedBlocks and AnimatedBlockCount at 00a9024d. The stride is 48 bytes, with release of the counted pointer at +2ch. Retain the descriptive helper spelling and restore the class scope from the ordinary destructor in FableWin 032feea0.
- **00adc0d0**  `class CVertexGroupBlock * __fastcall std::__copy<class CVertexGroupBlock *, class CVertexGroupBlock *, int>(class CVertexGroupBlock *, class CVertexGroupBlock *, class CVertexGroupBlock *, struct std::random_access_iterator_tag const &, int *)`  
  00ad9b20 to 00adc0d0. CalcCurrentBlockSegments shifts the mutable segment-group range. Ego_r gives vector<CVertexGroupBlock> at +40h. The signed element count and destination return identify the random-access algorithm.
- **00bcd7c0**  `public: virtual __thiscall CEnginePrimitiveManagerWeaponTrails::~CEnginePrimitiveManagerWeaponTrails(void)`  
  00bcd7a0 to 00bcd7c0. The manager table at 012a6aec selects the deleting destructor at 00bcd7a0, which calls this body before testing the deallocation flag. One-PDB spelling at FableWin 02ec7f30.
