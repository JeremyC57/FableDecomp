# CXD_C10_GameAndEngineOwners_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

The tracker on this base lists all 40 targets as open. The pending checker passed 38 proposals. Two remain in LEFT.tsv. This is a decisions-only kit for the owners of shared game and engine declarations. No staged source or landing gate result is included.

## Integration

- **00a6f0f0 remains a naming proposal only.** The pending N1_K6O source changes the comparator binding to 009e6530 while retaining the old heap helper. Coordinate P3 ownership of that comparator and caller 00a6fa20 before any edit. Use the struct pair declared in stlport/fable_containers.h. The local model at 00a70630 uses a class tag and requires reconciliation.
- **Coordinate the two CCombatManager corrections before landing 006e9e40.** Ego_r places SetAttackerPositionAsInvalid at 00713340, SetAttackerRingAsRotating at 00713380, SetAttackerProngAsInvalid at 00713400 and SetAttackerGetNewPosition at 00713490. The retail rows are 006e9d10, 006e9d90, 006e9e40 and 006e9ec0. The first tests eligibility and ring assignment. The third finds the attacker and victim by UID and blocks the prong on the victim's wheel. Both enter 006e9200. Review `?SetAttackerPositionAsInvalid@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z` at 006e9d10 and `?SetAttackerProngAsInvalid@CCombatManager@@QAEXAAVCThingCreatureBase@@@Z` at 006e9e40 together. The latter spelling is currently bound to the first address, which falls outside this reservation.
- Preserve the distinct COk table entries. The 24-byte retail adjustment at 00429857 differs from the 32-byte PDB variant. Preserve the existing base destructor at 0052ccf0.
- At 004fac70 the actual throw descriptor identifies CGenericException. Reconcile the local CFibreException declaration and its exception metadata in 00a44740 together.
- The view-hero caller at 00636e90 uses a misleading spirits-health label. The current shared CPlayerGui layout places PDrawSpiritsHealth at +158h and PDrawMiniMap at +160h. At 004378e0 the load is from +160h.
- For CShaderStats keep the namespace consistent across constructor, destructor and static data. The current tracker normalizes local anonymous namespace hashes. At 0098dd90 reconcile the previous descriptive entry when updating the deleting and exit callers. The NoneStr datum is the constant static string used to initialize both names.
- The stale labels in the sound and graphics callers include renderer, triangle-list and threaded-file stand-ins. Review the typed callers and concrete class layouts in the evidence below before applying signature changes.

## Evidence

The witness addresses for Ego_r and FableWin refer to those builds. The call paths and vtable references are retail addresses.

- **0040d870**  `public: class CDisplayEngine * __thiscall boost::scoped_ptr<class CDisplayEngine>::get(void) const`  
  00407370 to 0040d870. ApplyValues tests the display engine at CMainGameComponent +28h by taking this function address. CMainGameComponent.h types the member as boost::scoped_ptr<CDisplayEngine>. The boolean conversion at boost/scoped_ptr.h:50 takes &get and this leaf returns the pointer at offset zero. See also 009c1220.
- **0041a7c0**  `public: __thiscall C2DBoxF::C2DBoxF(class C2DBoxF const &)`  
  0082be60 to 00643bef to 0041a7c0. DrawMap calls the screen box helper, which copies a 16-byte C2DBoxF by reference into the hidden result and returns it. GFToScreen takes two register arguments. This callee instead uses this and one stack argument. One-PDB spelling at FableWin 01a664e0.
- **0042984f**  `[thunk]: public: virtual void * __thiscall NUISystem::COk::'vector deleting dtor''adjustor{4}'(unsigned int)`  
  0042984f to 0042990f. Secondary slot at 0122fad0. Subtracts four and jumps into the COk deleting destructor. The exact spelling appears in Ego_d PUB32 and FableWin publics 01b3154c.
- **00429857**  `[thunk]: public: virtual void * __thiscall NUISystem::COk::'vector deleting dtor''adjustor{24}'(unsigned int)`  
  Secondary slot at 0122fac8. Subtracts 24 and jumps to 0042990f. Use the retail adjustment. The PDB WCA@ thunk adjusts by 32.
- **0042990f**  `public: virtual void * __thiscall NUISystem::COk::'vector deleting dtor'(unsigned int)`  
  0042984f to 0042990f to 0052ccf0. The primary table at 0122faf4 is installed by 0041cb70. This entry runs base cleanup and frees the object when the flag is set. Both secondary adjustors converge on it. One-PDB spelling at FableWin 01ae78e7.
- **0045ce22**  `public: virtual __thiscall CEntitySoundDef::~CEntitySoundDef(void)`  
  0045ce06 to 0045ce22 to 0045645d. Slot zero in the CEntitySoundDef table 01233a44 calls 0045ce06, which invokes this body. CEntitySoundDef.h puts SoundIdentifier at +48h and SoundMap at +28h, released here in that order. Spelling confirmed by Ego_r 0045c915 and FableWin 01938013.
- **004fac70**  `public: __thiscall CGenericException::CGenericException(char const *)`  
  00a44740 to 004fac70. The exception for Failed to create fibre is one byte and ignores the text. Follow throw info 013692f8 to 013692ec, 013692d0 and type descriptor 0137b6f8 for .?AVCGenericException@@. This supersedes the local CFibreException label. Spelling confirmed by Ego_r 004ce660 and FableWin 01c7d290.
- **00643ea2**  `public: void __thiscall NPlayerGui::CDrawMiniMap::ForceToBeNotCentered(void)`  
  00636e90 to 004378e0 to 00643ea2. The +160h member of CPlayerGui is PDrawMiniMap in the shared retail layout. The view-hero forwarder clears +145h and sets +144h. Its neighbors are UpdateMiniMapMarkers and ToggleMiniMapCentering. Spelling confirmed by Ego_r 00686d8c and FableWin 020e0bb0.
- **006962c0**  `class CCountedPointer<class NCreatureAction::CActionEventBase> * __fastcall std::__copy<class CCountedPointer<class NCreatureAction::CActionEventBase> *, class CCountedPointer<class NCreatureAction::CActionEventBase> *, int>(class CCountedPointer<class NCreatureAction::CActionEventBase> *, class CCountedPointer<class NCreatureAction::CActionEventBase> *, class CCountedPointer<class NCreatureAction::CActionEventBase> *, struct std::random_access_iterator_tag const &, int *)`  
  00694020 to 006962c0. FrameUpdate shifts the survivors in ActionEvents. CCreatureActionBase.h +84h types them as CCountedPointer<NCreatureAction::CActionEventBase>. The assignment releases and adopts the count at +4 on eight-byte elements.
- **00697a50**  `bool __fastcall 'anonymous namespace'::IsCameraModeInterruptable(class CCountedPointer<class NCameraModes::CBase const>)`  
  0069ac30 to 00697a50. The camera manager tests the current mode through this anonymous namespace helper. It accepts the counted pointer by value and releases the count. Spelling confirmed by Ego_r 006be6f0 and FableWin 021f4f80.
- **006b01d0**  `public: virtual void __thiscall CTCPhysicsBase::ResetPosition(class C3DVector const &)`  
  00726700 to 006b01d0. The navigator override invokes its base implementation, which sets position and resets motion. It is also in the virtual slot at 0125d340. Spelling confirmed by Ego_r 006ed070 and FableWin 0246fa20.
- **006e9450**  `public: bool __thiscall CCombatManager::IsCreatureWithValidMeleeCombatSequence(class CThingCreatureBase const &) const`  
  0093dcd0 to 006e9450. The nearby melee AI tests its enemy through this predicate. It examines weapon and sequence eligibility on combatants from the manager map. Spelling confirmed by Ego_r 00712740 and FableWin 02416550.
- **006e9ec0**  `public: void __thiscall CCombatManager::SetAttackerGetNewPosition(class CThingCreatureBase &, class C3DVector const *)`  
  006e9ec0 to 006e80f0. This follows the prong invalidation path in the same sequence as Ego_r. It resolves both entries in Combatants and asks the victim wheel to reassign the attacker using the supplied position. Spelling confirmed by Ego_r 00713490 and FableWin 0241d4f0.
- **006eb9f0**  `public: bool __thiscall CCombatManager::IsCreatureWithValidCombatSequence(class CThingCreatureBase const &) const`  
  006eb9f0 to 006eae20. Looks up the current attacker and defender, then tests GetBestSequenceIndexAttackerOnDefender for a nonnegative index. Ego_r places this general test after GetNextActionForCreature at 00714d60. The melee variant is 006e9450. Spelling confirmed by Ego_r 00714e40 and FableWin 024164e0.
- **007f3d60**  `public: bool __thiscall 'anonymous namespace'::CThingFilter_IsElectrocutable::operator()(class CThingObject const &) const`  
  007f2dc0 to 007f4500 to 007f3d60. The lightning node filters nearby CThingObject instances through this const call operator. Preserve the anonymous namespace from the PDB. One-PDB spelling at FableWin 027b3820.
- **00878b00**  `public: void __thiscall NCameraModes::CProjectileWeapon::SetShotFired(void)`  
  00698470 to 00878b00. SetProjectileWeaponFired checks the mode for 15 and calls this method. It writes a three-second frame count to ShotFiredTimer at +a4h in NCameraModes_CProjectileWeapon.h. Spelling confirmed by Ego_r 00862c50 and FableWin 029c92f0.
- **009258a0**  `public: __thiscall 'anonymous namespace'::CCreatureAction_KrakenRoarInto::CCreatureAction_KrakenRoarInto(class CThingCreatureBase &)`  
  00924c70 to 009258a0. The Kraken attack update constructs its roar action here. Use the original anonymous namespace and the nonconst creature reference. Spelling confirmed by Ego_r 00948c20 and FableWin 02c60d70.
- **0094d480**  `public: void __thiscall CTCTavernGame::UnRegisterGameMaster(void)`  
  0094ca80 to 0094d480. OnReplace asks for the tavern game component and clears its PGameMaster at +d0h. This pairs with RegisterGameMaster at 0094d430, consistent with CTCTavernGame.h. One-PDB spelling at FableWin 02bce420.
- **009825c0**  `public: virtual __thiscall NEntityEvents::CEventVillagerInteraction::~CEventVillagerInteraction(void)`  
  009825a0 to 009825c0. The deleting destructor releases this event through its ordinary destructor. The packed intelligent pointer and counted member at +14h match the event layout. One-PDB spelling at FableWin 028990b0.
- **0098c2f0**  `class CShaderRenderManager::CLightInfo * __fastcall std::__copy<class CShaderRenderManager::CLightInfo const *, class CShaderRenderManager::CLightInfo *, int>(class CShaderRenderManager::CLightInfo const *, class CShaderRenderManager::CLightInfo const *, class CShaderRenderManager::CLightInfo *, struct std::random_access_iterator_tag const &, int *)`  
  0098b420 to 0098c2f0. AllocateLights copies a const source range into new storage. CShaderRenderManager.h identifies Lights at +164h as CLightInfo, with stride 38h.
- **0098dd10**  `public: __thiscall 'anonymous namespace'::CShaderStats::CShaderStats(void)`  
  01223ce0 to 0098dd10 to 013bc440. The dynamic initializer constructs the object with vtable 0129a078 and initializes both shader names from the same string. Spelling confirmed by Ego_r 00ae8b40 and FableWin 03042750.
- **0098dd90**  `public: virtual __thiscall 'anonymous namespace'::CShaderStats::~CShaderStats(void)`  
  0098de70 to 0098dd90. The deleting destructor and exit thunk at 0122a4b0 release the same two maps and strings in reverse order. The existing local hash differs from the donor namespace. Spelling confirmed by Ego_r 00ae8ad0 and FableWin 03042870.
- **0098f0e0**  `public: void __thiscall CThreadedFile::SetObjectPriority(unsigned long, enum EThreadedFilePriority)`  
  009d5630 to 0098f0e0 to 0098eff0. ChangeLoadingPriority passes the loading handle and priority to the threaded file. This member tail-jumps into the manager at 013bc870 and forwards both stack arguments. Spelling confirmed by Ego_r 00ae9e30 and FableWin 0300ca60.
- **009d0630**  `private: void __thiscall CBankFile::InitBlockOrder(void)`  
  009d0ef0 to 009d0630. FindEmptyBlockOffset calls this to build the sorted active-block index when the list is empty. The implementation populates the order, distinct from InvalidateBlockOrder. Spelling confirmed by Ego_r 00b1bea0 and FableWin 02f9cdd0.
- **00a16960**  `public: __thiscall CNavQuadTreeMap::CNavQuadTreeMap(class CNavQuadTreeMap const &)`  
  00a156d0 to 00a17480 to 00a16960. AddNavigationMap inserts a CNavQuadTreeMap. This copies its counted tree pointer, index, 16-byte MapArea and SectionName at +1ch as in CNavQuadTreeMap.h. One-PDB spelling at FableWin 031d0d80.
- **00a6dd80**  `public: static void __fastcall CCountedPointer<class CIPhysicsFacesSegmentBase const>::DeleteData(void *)`  
  00a6da40 to 00a6e9a0 to 00a6dd80. The physics mesh constructs its typed faces segment pointer through Reset, which stores this slot-three deleting callback. One-PDB spelling at FableWin 030fca00.
- **00a6f0f0**  `void __fastcall std::__push_heap<struct std::pair<class CCharString, class C3DHelperPoint> *, int, struct std::pair<class CCharString, class C3DHelperPoint>, class CCompareString<class C3DHelperPoint>>(struct std::pair<class CCharString, class C3DHelperPoint> *, int, int, struct std::pair<class CCharString, class C3DHelperPoint>, class CCompareString<class C3DHelperPoint>)`  
  00a70630 to 00a6fa20 to 00a6f0f0. The typed make_heap and adjust_heap path passes the CCharString key and C3DHelperPoint value. The upward sift takes a 20-byte pair and the CCompareString comparator. The dummy-object instantiation is at 00a6f1d0.
- **00a91390**  `private: static void __fastcall C3DPrimitive2::ConvertStaticVBFormat(void const *, unsigned long, void *, unsigned long, unsigned long, class CVertexCompressionParams const &)`  
  00a92740 to 00a91390 to 00ac44c0. ConvertToVBFormatStatic forwards the source, format, destination and compression arguments. The helper builds two static stream formats then invokes the converter. Spelling confirmed by Ego_r 00bd3760 and FableWin 032fb3f0.
- **00a97850**  `public: virtual __thiscall N3DPrimitive::CTriangleList::~CTriangleList(void)`  
  00a97830 to 00a97850. The N3DPrimitive deleting slot calls this before testing deallocation. The destructor frees buffers at +14h and +8 and installs the CIVCountedPointeeBase table 012354d0. One-PDB spelling at FableWin 032f55c0.
- **00aa7580**  `public: virtual __thiscall CChunkedFileSaver::~CChunkedFileSaver(void)`  
  00a9a2c0 to 00aa7580 to 0129e46c. The C3DAnimFileSaver and C3DMeshFileSaver deleting destructors both reach this base cleanup. It reinstalls the CChunkedFileSaver table also referenced at 00aa8d30. Spelling confirmed by Ego_r 00c1bd60 and FableWin 034690b0.
- **00aac580**  `public: __thiscall CSoundEmitterLH::CSoundEmitterLH(class CSoundManagerLH *, class C3DVector const &)`  
  00a3ecb0 to 00aac580. Slot four of CSoundManagerLH, Create3DEmitter, supplies itself and the position. The resulting emitter has table 0129e6ec, manager +4 and position +8. Use the class spelling from this caller.
- **00ac44c0**  `public: __thiscall CVertexStreamConverter::CVertexStreamConverter(void)`  
  00a90fc0 to 00ac44c0. Both the animated and static conversion paths construct this stateless converter. ConvertFrom at 00ac44d0 follows this empty constructor. Spelling confirmed by Ego_r 00c4bc90 and FableWin 03496780.
- **00b161a0**  `public: void __thiscall NParticleEngine::CPSCOrbit::COrbitState::Initialise(class NParticleEngine::CPSCOrbit::COrbitSettings const &, unsigned long *)`  
  00b16d50 to 00b161a0. StartUpdate passes the orbit settings and seed to this initializer. The PDB nests both state and settings under CPSCOrbit. Spelling confirmed by Ego_r 00ad7360 and FableWin 02f4ed40.
- **00b2fa40**  `public: void __thiscall CEnginePrimitiveOcclusionManager::SetAsVisible(class CEnginePrimitiveOcclusionInfo &) const`  
  00b91140 to 00b2fa40. The primitive manager resets the occlusion counter and the occluded flag through this const method. The scene-grid cleanup at 00b92450 also calls it. Spelling confirmed by Ego_r 009d03a0 and FableWin 02dc51e0.
- **00b5f8c0**  `private: void __thiscall CEngineScreenEffectGlowRenderer::SetValuesFromEnvironmentTheme(void)`  
  00b619b0 to 00b5f8c0. The glow Render method populates threshold and intensity channels and the motion-blur factor from the environment before drawing. Spelling confirmed by Ego_r 00a11a70 and FableWin 02d23420.
- **00ba7cf0**  `public: __thiscall CCountedPointer<class CEngineSimulationBase>::CCountedPointer<class CEngineSimulationBase>(class CEngineSimulationBase *)`  
  00b9de90 to 00ba7cf0. InitialiseSimulation adopts a simulation base pointer. The constructor sets up the count block with callback 00ba7990. One-PDB spelling at FableWin 02e86190.
- **00be9150**  `public: __thiscall CWaterSeaGenerator::~CWaterSeaGenerator(void)`  
  00b6d420 to 00be9150. The water renderer uses this as the destructor of the temporary sea generator in LoadSea. Spelling confirmed by Ego_r 00a9d0c0 and FableWin 02e5a850.
- **013bc440**  `public: static class CCharString const 'anonymous namespace'::CShaderStats::NoneStr`  
  0098dd10 to 013bc440. The T1 tracker spelling appears in Ego_d PUB32. The constructor copies this constant at 0098dd1a and 0098dd53. Its initializer is 01223cc0, with cleanup at 0122a4a0.
