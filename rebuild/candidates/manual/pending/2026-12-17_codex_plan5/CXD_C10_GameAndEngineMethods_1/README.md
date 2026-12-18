# CXD_C10_GameAndEngineMethods_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 28 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 004dca3a (g08). The prior vftable check went from one bad line to ten. Prove the base and derived slots before a new port.
- 00710900 (g04). The prior proof gained 35 reachable pick-any copies that differed. Resolve the emitting owners before a new port.

## Original review

The same-base tracker showed all selected addresses open. Thirty proposals passed the pending checker. These are decisions only for the owners of the shared game and engine declarations. There are no staged source edits and no landing gate claim.

## Integration

- **Input recording needs a coordinated correction.** The 004189c2 CMainGameComponent::Run caller currently labels 00416268 as BeginInputLoading and 0041627f as BeginOutputSaving. The first forwards to CInputManager::StreamInputsToFile at 009f4cf0. The second calls StreamInputsFromFile at 009f5e10. Use `?BeginInputSaving@CMainGameComponent@@IAEXABVCWideString@@@Z` for 00416268 and `?BeginInputLoading@CMainGameComponent@@IAEXABVCWideString@@@Z` for 0041627f together. The symbols appear consecutively in FableWin at 018a9c17 and 018a9c3c. The first address is outside this assignment. Leave 0041627f pending to avoid a duplicated loading symbol.
- At 0041cfb2 the same-translation-unit static helper uses a private register convention. Preserve the landed stdcall spelling for the outer function and verify the caller copy as a unit. At 004bbf00 and 00802890 retain the anonymous namespace identities from the PDBs. The latter pairs with 00802b60 in MapRemainder.
- Reconcile 00543a90 with the CIconText slot sequence. At 006bf890 the actual callers check the home and workplace in the dummy villager logic. The repeated one-byte getter in the shot code has another owner. At 007022a0 use IsExclusive. The initially suggested IsCore is reserved at 00702280 and reads a different definition field.
- At 00710900 follow the C3DAnimationTransitionState table. It identifies the two state pointers released by this destructor. At 00789900 use the CTCMoneyReceiver method. The guard supplies an override.
- The static map element at 00bddb90 has two adjacent cleanup routines. Use ClearCache there and Clear at 00bddc00. Only Clear also resets the extra file block and render-update state.
- Seven unreferenced intelligent pointer helpers have multiple plausible template arguments. The direct call, jump and absolute-address searches found no owner. They remain in LEFT.tsv.

## Evidence

The witness addresses for Ego_r and FableWin refer to those builds. The call paths and vtable references are retail addresses.

- **00413120**  `public: bool __thiscall CGame::Initialise(void)`  
  004022b0 to 00413120. GFInitialise passes GGame at 013b83d0. The method initializes the base, resets game state and sets a new progress display. CGameInitialiser was a proxy. Spelling confirmed by Ego_r 0040f720 and FableWin 01878b30.
- **0041cfb2**  `class CWideString __stdcall GetTextBySymbol(class CCharString const &)`  
  0041db84 to 0041cfb2. Keep the static stdcall spelling on the landed text helper. ShowErrorMessage uses the same internal function with a different local fastcall declaration. The plain static name occurs in Ego_r at 0042d85e and FableWin at 01b0ebfe. Distinguish the CDataBank member at 009c95e0.
- **0042992b**  `public: virtual void * __thiscall NUISystem::CControllerDisconnect::'scalar deleting dtor'(unsigned int)`  
  0042982f to 0042992b to 0052ccf0. The deleting function pointer at 0122fd64 and two adjustment thunks at 0042982f and 00429837 lead to the ordinary destructor at 0052ccf0. One-PDB spelling at FableWin 01ae7a9d.
- **004bbf00**  `class C3DVector __fastcall 'anonymous namespace'::GetRenderPositionForThing(class CThing const &, float)`  
  004c1060 to 004bbf00. The focal-position caller requests the interpolated render position. Both PDB builds use the same anonymous namespace hash for this free function. Spelling confirmed by Ego_r 004bf820 and FableWin 01d05b20.
- **004dca3a**  `public: __thiscall NThingShot::CTCShotDefinitionSpreadShotProjectile::CTCShotDefinitionSpreadShotProjectile(class CThing &)`  
  007bcf67 to 004dca3a. The QueenHornetShot constructor calls this base with a CThing reference. The separate call at 004deaa8 agrees with the class. One-PDB spelling at FableWin 01bb2ec5.
- **00543a90**  `public: virtual void __thiscall NUISystem::CIconText::MakeUnavailableDynamically(void)`  
  The CIconText interface table at 012470cc uses 01247240 for slot 93. This sets the dynamic flag at +16ch. Adjacent MakeAvailable and MakeAvailableDynamically are 00543aa0 and 00543ab0. One-PDB spelling at FableWin 02262790.
- **006380c0**  `protected: void __thiscall NThingMap::CThingMapManager::Clear(void)`  
  00638540 to 006380c0. The initialization path clears maps and lookups, then resets dimensions before loading the new world. Spelling confirmed by Ego_r 00679090 and FableWin 0221f4f0.
- **00643fe4**  `public: void __thiscall NPlayerGui::CDrawQuickAccessIcons::ToggleFlash(enum EXboxControllerButton, bool)`  
  00437a30 to 00643fe4. The 00437a30 wrapper jumps to a member that selects either the button or zero according to the bool. The FlashButton field follows the charge timer in the Ego_r class. Spelling confirmed by Ego_r 00686ec9 and FableWin 020fb33d.
- **006bf890**  `public: bool __thiscall CTCBuyableHouse::GetIsInitiallyEmpty(void) const`  
  0072f9e0 to 006bf890. CanBeRecreated calls this twice for home and work via buyable-house interface d5h. The getter reads the definition byte at +26h. The melee label belongs to a different copy at 007befa0. Spelling confirmed by Ego_r 006f7a30 and FableWin 024b30a0.
- **006d6340**  `public: void __thiscall CTCHeroExperience::ApplyPenaltyForDeath(void)`  
  008977f0 to 006d6340. The script interface applies the experience penalty to CTCHeroExperience. Use the experience receiver instead of the distinct stats method. Spelling confirmed by Ego_r 00587a50 and FableWin 01ef1070.
- **006f3000**  `public: __thiscall CCombatDebugInfo::CCombatDebugInfo(class CCombatDebugInfo const &)`  
  The copy matches Ego_r Zone, Attacker, AttackerNumber, Defender, MovingByAction and CurrentSequenceName. Calls at 006f3037 and 006f3043 to 006f0810 copy PlacementVectors and AttackerPos. No direct caller. One-PDB spelling at FableWin 0241c5c0.
- **006f9240**  `private: void __thiscall NAnimationEvents::CManager::GetEmbeddedEventNames(unsigned long, class std::vector<class CCharString, class std::allocator<class CCharString>> &) const`  
  006f9b20 to 006f9240. GetEventNames requests embedded events before adding extra events. The bank and animation stats lookups populate the string vector. Spelling confirmed by Ego_r 0071e8c0 and FableWin 023f71f0.
- **007022a0**  `public: bool __thiscall CTCQuestCard::IsExclusive(void) const`  
  004b0540 to 007022a0. The exclusive quest name lookup tests the definition byte at +5ah. IsCore at 00702280 uses +58h. Ego_r likewise puts IsExclusive two bytes after IsCore. Repeated predicate calls at 004b0515 and 004b0595 use the same code. Spelling confirmed by Ego_r 00723dc0 and FableWin 02554800.
- **00710900**  `public: virtual __thiscall C3DAnimationTransitionState::~C3DAnimationTransitionState(void)`  
  007108e0 to 00710900. The table at 01265144 is bound by 00a3be70 as C3DAnimationTransitionState. Slot zero calls this destructor through 007108e0. The +0c and +08 releases match EndState and StartState in Ego_r. CHitLocation has incompatible fields. One-PDB spelling at FableWin 01e96070.
- **00789900**  `public: long __thiscall CTCMoneyReceiver::GetAmountOfMoneyWanted(void) const`  
  007ed560 to 00789900. The gold bag use path queries interface 80h and uses the guard bribe override or the default amount at +0c. Ego_r CTCMoneyReceiver::AmountOfMoneyWanted and the adjacent default getter at 007898f0 identify the owner. Spelling confirmed by Ego_r 00790930 and FableWin 026726b0.
- **007bee10**  `public: virtual float __thiscall NThingShot::CTCShotDefinitionBase::GetShotDamage(void) const`  
  007bdcfc to 007bee10. The MultiArrow override directly calls this inherited implementation before adjusting damage. Its address occupies the same slot across multiple shot tables including 0123ce40 and 0123cf18. Spelling confirmed by Ego_r 007bdce0 and FableWin 026fb920.
- **007bf3d0**  `protected: bool __thiscall NThingShot::CTCShotDefinitionBase::HasPassedTarget(void) const`  
  007bbc47 to 007bf3d0. Projectile movement tests whether the last step crossed the target. The call at 007c21ad confirms the receiver and the PDBs give the protected const signature. Spelling confirmed by Ego_r 007be1d0 and FableWin 026fbb20.
- **00802890**  `float __fastcall 'anonymous namespace'::GetTargetingRange(class CTargetingDef const &, enum ETargetingType)`  
  00802b60 to 00802890. GetTargetingRangeForTarget and the target-type helper both call this free function. Use the same anonymous namespace hash as the PDB decision for 00802b60. Spelling confirmed by Ego_r 007fd880 and FableWin 024cb720.
- **00992510**  `public: __thiscall CASoundManager::CRegisteredBank::~CRegisteredBank(void)`  
  009919c0 to 00992510. RegisterSoundBanks and engine/CASoundManager.h agree on the nested record. Its destruction covers four strings and two counted pointers. The enclosing vector entries add a four-byte key.
- **009eb220**  `private: class CConsoleInputBase * __thiscall CConsole::GetRegisteredConsoleInput(class CCharString const &)`  
  009eb2c0 to 009eb220. The help bar resolves the first command token to a CConsoleInputBase pointer through a registered input lookup. Spelling confirmed by Ego_r 00b3e840 and FableWin 030b0100.
- **00a75340**  `public: float __thiscall CContainmentVolume::PeekRoughProportionOfSphereContained(class C3DVector const &, float) const`  
  The C3DMeshVolume wrapper at 00a2e703 forwards through its contained volume pointer. The const reference and float radius match the containment overload. The three entry points return a proportion, full containment and partial containment respectively. Spelling confirmed by Ego_r 00c0e200 and FableWin 033d2230.
- **00a75460**  `public: bool __thiscall CContainmentVolume::IsContainingSphere(class C3DVector const &, float) const`  
  The C3DMeshVolume wrapper at 00a2e723 forwards through its contained volume pointer. The const reference and float radius match the containment overload. The three entry points return a proportion, full containment and partial containment respectively. Spelling confirmed by Ego_r 00c0e340 and FableWin 033d23a0.
- **00a754a0**  `public: bool __thiscall CContainmentVolume::IsContainingPartOfSphere(class C3DVector const &, float) const`  
  The C3DMeshVolume wrapper at 00a2e733 forwards through its contained volume pointer. The const reference and float radius match the containment overload. The three entry points return a proportion, full containment and partial containment respectively. Spelling confirmed by Ego_r 00c0e380 and FableWin 033d2410.
- **00aad020**  `public: __thiscall CSoundReceiverLH::CSoundReceiverLH(class CSoundManagerLH *)`  
  00a3ef00 to 00aad020. CSoundManagerLH constructs this receiver with its own this pointer. The constructor installs 0129e76c and records the manager. Keep the type from the caller.
- **00ac1160**  `public: class CCountedPointer<class C3DMeshFileMapChunk const> __thiscall C3DMeshFileMaterialChunk::GetMap(enum EMaterialMapType) const`  
  The lookup selects an MMAP child by EMaterialMapType. The const receiver and conversion to a counted pointer of const map chunk distinguish it from the mutable overload. No direct caller. Spelling confirmed by Ego_r 00c3dca0 and FableWin 0347c630.
- **00b991d0**  `public: void __thiscall CEnginePrimitiveManagerRepeatedStaticMeshes::UpdateRepeatedStaticMesh(class CEnginePrimitiveHandle const &, struct NEnginePrimitiveManagerRepeatedStaticMeshes::CAddMeshDesc const &)`  
  00b9ab30 to 00b991d0. CreatePrimitive calls the repeated mesh manager implementation. The renderer forwards to it at 00b31fe6 and has a separate symbol. Spelling confirmed by Ego_r 00a513c0 and FableWin 02ecf4d0.
- **00baa780**  `public: void __thiscall CEnginePrimitiveManagerRepeatedZSprites::UpdateRepeatedZSprite(class CEnginePrimitiveHandle const &, struct NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc const &)`  
  00baba70 to 00baa780. CreatePrimitive calls the repeated sprite manager implementation. The renderer forwards to it at 00b32006. The add descriptor belongs to the sprite manager namespace. Spelling confirmed by Ego_r 00a60fb0 and FableWin 02ed4f80.
- **00bddb90**  `public: void __thiscall CLocalDetailCacheMap::CQuadTreeElement::ClearCache(class CEngineStaticMapFileBlockManager *)`  
  00bdf0d0 to 00bddb90. The cache reset releases a pending request and destroys children and collections. The narrower cleanup precedes Clear in the two symbol sets. Spelling confirmed by Ego_r 00a8f1d0 and FableWin 02e3a530.
- **00bddc00**  `public: void __thiscall CLocalDetailCacheMap::CQuadTreeElement::Clear(class CEngineStaticMapFileBlockManager *)`  
  00bddd50 to 00bddc00. CloseStaticMap calls the full reset. It additionally clears render-update and block state. Both PDBs place this separate method immediately after ClearCache. Spelling confirmed by Ego_r 00a8f240 and FableWin 02e3a600.
- **00ed43d0**  `public: float __thiscall NScript::CV_StatueMasterScript::GetAngleBasedOnTimeOfDay(void)`  
  00ed41d0 to 00ed43d0. The nested statue Main queries its parent script. Reading HHMM from interface slot 647 and scaling minutes and hours supplies the angle. The next function computes the pointing position. One-PDB spelling at FableWin 03aaac70.
