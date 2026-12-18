# CXD_D12_GameAndEngineTypes_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 20 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 00809970 (g24). The prior proof gained 4 reachable pick-any copies that differed. Resolve the emitting owners before a new port.

## Original review

All 21 proposals were open on this base and passed the pending checker. This decisions-only kit covers game and engine class identities. It includes no staged edits or landing gate results. LEFT.tsv records the 55 additional unowned copies reviewed in this pass.

## Integration

- Most bodies have no incoming retail reference. The witnesses below identify the called operations, typed members or paired compiler specializations. Treat the PDB addresses as evidence for exact spelling in their respective builds. The mapping to a retail address still requires review.
- For the four pointer-copy wrappers follow the landed 005c1474 model. The source pointers pass through ECX and EDX, with result and tag on the stack. The helper receives a random-access tag and a zero distance pointer. The individual element types come from the typed downstream operation.
- At 006963f0 use the registered-action map pair, including its const key. Review the local placement copy at 006964a0 separately. At 00781540 preserve the direct destructor already at 007803d0 and use the PDB's single-object destruction helper for this second copy.
- The DivineWrath and UnholyPower map values have the same field layout. Both retail groups put a deleting pair destructor immediately before PerCreatureInfo construction, PerEffectInfo deletion and a map iterator. This places 007938e0 in the UnholyPower group. The matching DivineWrath copy at 0078e1f0 lies outside this reservation.
- The static CTCSmashableBase accessor returns the enum value 78. Its virtual table instead calls 004db03c. The neighboring private setter updates LastWorldFrameHit, read at 007eebb0.

## Evidence

The witness addresses for Ego_r and FableWin refer to those builds. The call paths and vtable references are retail addresses.

- **0053cc90**  `class std::map<unsigned long, class NUISystem::CUIState, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class NUISystem::CUIState>>> * __fastcall std::__copy_ptrs<class std::map<unsigned long, class NUISystem::CUIState, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class NUISystem::CUIState>>> *, class std::map<unsigned long, class NUISystem::CUIState, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class NUISystem::CUIState>>> *>(class std::map<unsigned long, class NUISystem::CUIState, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class NUISystem::CUIState>>> *, class std::map<unsigned long, class NUISystem::CUIState, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class NUISystem::CUIState>>> *, class std::map<unsigned long, class NUISystem::CUIState, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class NUISystem::CUIState>>> *, struct std::__false_type const &)`  
  0053cc90 to 0053cc38. The frame-pointer wrapper forwards a mutable range of maps to the typed copy of map<unsigned long,NUISystem::CUIState>. Its tag and null distance follow the pointer dispatch in stlport/fable_containers.h.
- **0057f62d**  `struct std::pair<class CRegion const *, class C3DVector> * __fastcall std::__copy_ptrs<struct std::pair<class CRegion const *, class C3DVector> *, struct std::pair<class CRegion const *, class C3DVector> *>(struct std::pair<class CRegion const *, class C3DVector> *, struct std::pair<class CRegion const *, class C3DVector> *, struct std::pair<class CRegion const *, class C3DVector> *, struct std::__false_type const &)`  
  0057f62d to 0057f188. The same ret-8 wrapper supplies the random-access tag to the typed mutable copy of pair<const CRegion*,C3DVector>. The pointed-to region is const, while the source pair is mutable.
- **005c1489**  `class NInventory::CItem * __fastcall std::__copy_backward_ptrs<class NInventory::CItem *, class NInventory::CItem *>(class NInventory::CItem *, class NInventory::CItem *, class NInventory::CItem *, struct std::__false_type const &)`  
  005c1489 to 005c135e to 005c0c24. The item assignment resolves the local CItem_Assignable label to NInventory::CItem. The preceding 005c1474 is the companion forward wrapper. This path shifts a mutable range backward.
- **005f8310**  `struct std::pair<long, enum EHeroAbility> * __fastcall std::__copy_ptrs<struct std::pair<long, enum EHeroAbility> const *, struct std::pair<long, enum EHeroAbility> *>(struct std::pair<long, enum EHeroAbility> const *, struct std::pair<long, enum EHeroAbility> const *, struct std::pair<long, enum EHeroAbility> *, struct std::__false_type const &)`  
  005f8310 to 005f7c3a. The typed copy takes const pair<long,EHeroAbility> input and a mutable output. The assignment path at 005f9074 binds the same specialization.
- **006963f0**  `public: void * __thiscall std::pair<class CCharString const, class CCountedPointer<class NCreatureAction::CActionEventBase>>::'scalar deleting dtor'(unsigned int)`  
  The preceding tree lookup at 00696340 uses the RegisteredActionEvents value type. This nonvirtual deleting body drops its counted member at +4 and destroys the CCharString key at +0. The companion placement copy at 006964a0 constructs those same fields. One-PDB spelling at FableWin 01dc0b70.
- **006b55a0**  `public: void * __thiscall CEnvironmentSpellEffectInterpolator::'scalar deleting dtor'(unsigned int)`  
  006b55a0 to 008814c0. ScreenEffectPriorityStack is at +90h in the Ego_r CEnvironmentSpellEffectInterpolator layout. Its typed destructor at 008814c0 is the sole member cleanup before the deallocation test. The interpolator constructor is 006b84b0. One-PDB spelling at FableWin 02458c10.
- **0075e460**  `public: void __thiscall CTCCameraPointScriptedSpline::EditUpdateInsert(class CCamera const &)`  
  0075e460 to 0075f180. The seven-argument constructor makes a CKeyCamera. Its insert path 0075fae0 updates the iterator at +74h, then 0075ddf0 updates the splines. The previous method is EditUpdateResetSelected. Spelling confirmed by Ego_r 0076ef70 and FableWin 025c7f70.
- **0076bc70**  `public: void __thiscall std::vector<struct AttackParticleAndEndPoints, class std::allocator<struct AttackParticleAndEndPoints>>::push_back(struct AttackParticleAndEndPoints const &)`  
  0076bc70 to 0076b760 to 00769040. The element copy and growth helper both identify AttackParticleAndEndPoints. This is a 24-byte append. The separate ParticleAndEndPoints overload follows at 0076bcb0. Spelling confirmed by Ego_r 00779fd0 and FableWin 025f29f0.
- **00781540**  `void __fastcall std::_Destroy<class NFire::CFirePoint>(class NFire::CFirePoint *)`  
  The two intelligent pointers in NFire::CFirePoint are at +24h and +1ch, followed in destruction order by HelperName at +0. The direct destructor at 007803d0 has the identical calls. The compiler catalog identifies this second body as the single-element _Destroy. One-PDB spelling at FableWin 01f55a60.
- **007938e0**  `public: void * __thiscall std::pair<class CThingCreatureBase *const, struct CTCUnholyPower::PerCreatureInfo>::'scalar deleting dtor'(unsigned int)`  
  The two copies at 0078e1f0 and 007938e0 each release Effect at +10h then ActualCreature at +4 in the value after a pointer key. Both precede PerCreatureInfo construction and PerEffectInfo deletion. The first is followed by CTCDivineWrath at 0078e300/370 and its map iterator at 0078e3f0. This second sequence has CTCUnholyPower at 00793940/9a0 and its iterator at 00793a00. One-PDB spelling at FableWin 02699ff0.
- **007b9dc0**  `public: void __thiscall std::vector<class CThingAICreature *, class std::allocator<class CThingAICreature *>>::resize(unsigned int, class CThingAICreature *const &)`  
  007b9dc0 to 007b98c0. The growth branch uses _M_fill_insert for vector<CThingAICreature*>. The shrink branch adjusts a four-byte range. The call at 007b9e42 selects the overload taking a count and a fill value.
- **007eeb80**  `public: static enum ETCInterfaceType __fastcall CTCSmashableBase::StatGetInterfaceType(void)`  
  Returns 78, TCI_SMASHABLE in ETCInterfaceType.h. CTCSmashableBase.h defines the static accessor. Virtual slot 21 of 0127185c is already at 004db03c. This separate leaf sits beside the field setter and IsAvailableToHit. One-PDB spelling at FableWin 01ba6774.
- **007eeb90**  `private: void __thiscall CTCSmashableBase::SetLastWorldFrameHit(long)`  
  The one argument is stored at +0ch. CTCSmashableBase.h identifies LastWorldFrameHit at that offset. The adjacent IsAvailableToHit at 007eebb0 reads that same field. One-PDB spelling at FableWin 02616be0.
- **00809970**  `public: void __thiscall std::vector<class NPlayerTargeting::CTargetPoint, class std::allocator<class NPlayerTargeting::CTargetPoint>>::push_back(class NPlayerTargeting::CTargetPoint const &)`  
  00809970 to 008092d0 to 00806ae0. The typed growth helper and the element copy both identify NPlayerTargeting::CTargetPoint. The fast path appends one 28-byte point. Spelling confirmed by Ego_r 00805420 and FableWin 024d5490.
- **009a07a0**  `public: __thiscall CCharStringData::CCharStringData(long, char)`  
  009a07a0 to 009a0390. After the CBasicString<char> fill SetString(unsigned long, char), this writes 1 at +0dh. Ego_r places NoRefs there in 17-byte CCharStringData. The plain 13-byte string at 009a0550 omits this store. The sibling at 009a07f0 sets the same count after the text overload. FableWin specifies signed long at this outer constructor boundary. One-PDB spelling at FableWin 02f64e30.
- **009a8e60**  `public: __thiscall CBankFileManager::CBankInfo::~CBankInfo(void)`  
  Four CWideString destructors at +ch, +8, +4 and +0 release RetailHeaderFilePath, DevHeaderFilePath, RetailBankFilePath and DevBankFilePath in reverse declaration order. RegisteredBank is a raw pointer. The enclosing pair cleanup at 009a8fe0 confirms the value type. One-PDB spelling at FableWin 02fd0420.
- **009ea320**  `public: virtual __thiscall CConsoleCommandLine::~CConsoleCommandLine(void)`  
  The default and copy constructors at 009ea2b0 and 009ea2e0 identify this class. Ego_r puts CurrentEntry at +4 and the remaining scalar fields need no cleanup. This body destroys the string then CBaseClass. One-PDB spelling at FableWin 030aaa60.
- **00a006e0**  `public: virtual __thiscall CGraphicInfoFrame::~CGraphicInfoFrame(void)`  
  00a006e0 to 0099a2e0. ReleaseData at 00a00680 and the Ego_r CGraphicInfoFrame layout identify the intrusive CFrameData pointer at +8. This destructor releases that member and runs CBaseClass cleanup. Spelling confirmed by Ego_r 00b5e300 and FableWin 031267d0.
- **00a45c90**  `public: __thiscall C3DSkeletalBoneMorph::C3DSkeletalBoneMorph(void)`  
  The skeletal-morph TU contains the typed swap at 00a45a70 and heap helper at 00a45bc0. The default construction initializes BoneName at +0 and BoneNameCRC at +4. Scaling at +8 needs no scalar initialization. The constructor taking a name and scale is 00a44df0. One-PDB spelling at FableWin 0321d1a0.
- **00a489c0**  `public: __thiscall CLipSyncPhonemeSample::~CLipSyncPhonemeSample(void)`  
  The adjacent range copy is typed CLipSyncPhonemeSample. Ego_r gives Symbol at +0, ID at +4 and SampleFrame at +8. This releases the counted frame before the string. WriteToFile at 00a48b50 uses the same layout. Spelling confirmed by Ego_r 00b55d40 and FableWin 0310fd40.
- **00a9c930**  `public: virtual __thiscall C3DMeshFileMaterialChunk::~C3DMeshFileMaterialChunk(void)`  
  The base cleanup is CChunkedFileSuperChunk at 00aa8490. C3DMeshFileMaterialChunk.h verifies the sole CCharString Name at retail +4ch after the numeric material fields. This matches the member teardown preceding the base call. One-PDB spelling at FableWin 033d4290.

## Later evidence in this run

The counts above describe the original screening. The following LEFT entries have newer evidence. Use the listed folder for each current disposition.

- 00b7ec90  CXD_D12_EngineAndLandscape_1 (proposal only).
