# CXD_D12_ActionsAndEngineRecords_1

Base: f164ee5f526d2c3d801e06e6e454160f281e231c

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 31 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 009e6fa0 (g08). The prior proof gained 2 reachable pick-any copies that differed. Resolve the emitting owners before a new port.
- 009e7590 (g08). The prior proof gained 2 reachable pick-any copies that differed. Resolve the emitting owners before a new port.

## Original review

This decisions-only kit contains 33 names accepted by the pending checker and 11 holds in LEFT.tsv. There are no staged source edits or landing-gate results. The separate proof group owns 009138b0, 009b2930, 009b58b0, 009ee180 and 009eee50.

## Integration

- **Local action classes.** Retail RTTI identifies the Kraken and Summoner actions under translation-unit hashes 29922355 and e09fd86b. Use the matching debug signatures, checking the regenerated local namespace and callers as a group. The SitInPub body at 0094b730 has an independent virtual-entry forwarder at 00900216. Coordinate with the owner of that entry before any edit.
- **Strings.** Pair 009a07f0 with the corrected 009a07a0 in CXD_D12_GameAndEngineTypes_1. Their final store is NoRefs, outside the 13-byte CBasicString<char>. The plain string overloads are 009a0550 and 009a05e0. Check shared copies of the string cleanup before adopting 009a0630. The two existing ordinary destructors at 009a0190 and 009a0430 have matching bodies.
- **Sound.** The map at 00993a10 uses the shared CASoundManager.h type and the existing LowerBound at 00992290. Integrate with the record copy at 009922f0 in CXD_C10_GameAndEngineHelpers_1 and destructor at 00992510 in CXD_C10_GameAndEngineMethods_1. The algorithm helpers, including 00993730 in CXD_C10_InsertionAndHeapSort_1, use local CSoundBankRecord and CSoundBankEntryLess names. Reconcile these declarations when unifying the shared model.
- **Files and shaders.** 00997b30 supplies the WAD alignment for 00502170. That caller still uses a descriptive global declaration. Both PDBs place the static method on CAFile. The shader statistics map entry at 0098cec0 follows the maps destroyed by 0098dd90 in CXD_C10_GameAndEngineOwners_1. Coordinate with that owner before replacing local models.
- **Symbol and console maps.** Coordinate the two insertion helpers with caller 009e7e40. The 009eee50 proof group uses the same const-key value as 009eedc0. The ordinary destructor at 009ef260 is inferred from this family. Keep the mutable-key temporary separate.

### Actions and state groups

- **00925440**  `public: __thiscall 'anonymous namespace'::CCreatureAction_KrakenLowPoseInto::CCreatureAction_KrakenLowPoseInto(class CThingCreatureBase &, class CThing &)`  
  The two-argument combat action constructor called at 00924fc6 installs table 01290854. Its retail RTTI names KrakenLowPoseInto. Use the common debug namespace and the owner and target references. Spelling confirmed by Ego_r 00948980 and FableWin 02c60990.
- **00925820**  `public: __thiscall 'anonymous namespace'::CCreatureAction_KrakenHighAttackOutOf::CCreatureAction_KrakenHighAttackOutOf(class CThingCreatureBase &)`  
  The one-argument combat action constructor called at 00924a67 and 00924b1f installs 012911dc. RTTI confirms KrakenHighAttackOutOf. The separate copy overload takes an action reference. One-PDB spelling at FableWin 02c5e620.
- **00925ef0**  `public: virtual class CCreatureActionBase * __thiscall 'anonymous namespace'::CCreatureAction_KrakenRoarLoop::Clone(void) const`  
  Slot 11 at 012914c0 allocates 118h bytes, copies the combat base and restores the same table 01291494. Its retail RTTI confirms KrakenRoarLoop. Spelling confirmed by Ego_r 00948f60 and FableWin 02c5ef90.
- **0094b730**  `protected: virtual bool __thiscall CAIStateGroup_SitInPub::IsStateGroupStillValid(void) const`  
  00900216 to 0094b730. The RTTI-identified virtual entry jumps to this return-true body between SitInPub::InitStateGroup at 0094b720 and Update at 0094b740. Preserve the forwarding entry as a distinct owner. Spelling confirmed by Ego_r 0091d321 and FableWin 02b140e6.
- **00966890**  `public: virtual __thiscall CCreatureAction_PickUpJug::~CCreatureAction_PickUpJug(void)`  
  The constructor immediately before this at 00966840 installs PickUpJug table 012963a4. This ordinary cleanup and its deleting version at 00968040 both destroy the intelligent pointer at +a8h before CCreatureActionBase. The next constructor at 009668b0 installs PutDownJug table 012964dc. Its deleting version at 00968070 only destroys the base. One-PDB spelling at FableWin 02c42e00.
- **00970370**  `public: __thiscall 'anonymous namespace'::CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerChargeSuccess(class CThingCreatureBase &)`  
  SummonerCharge::Update at 0096ff10 calls the owner-only path at 0097015c. This drops one argument after installing 0129733c, whose RTTI names the same action as the adjacent target overload. Spelling confirmed by Ego_r 00995210 and FableWin 02c6f0b0.
- **00970420**  `public: __thiscall 'anonymous namespace'::CCreatureAction_SummonerChargeSuccess::CCreatureAction_SummonerChargeSuccess(class CThingCreatureBase &, class CThing &)`  
  The alternative call at 0097014a in SummonerCharge::Update passes owner and target. The return drops both arguments and 0129733c identifies the action. The same-namespace one-argument constructor is 00970370. Spelling confirmed by Ego_r 00995290 and FableWin 02c6f190.

### Graphics, sound and input

- **00987bf0**  `public: void __thiscall CMatrix4x4::TransformTransposedAssumeW(class C4DVector const &, class C4DVector &, float) const`  
  The matrix and vector constructors at 00987700 and 00987670 identify the module. This takes input, output and w, computes three row dot products with translation scaled by w, and preserves w explicitly. FableWin distinguishes the two-vector overload from the in-place one. One-PDB spelling at FableWin 03037cf0.
- **00987cf0**  `protected: virtual class CCharString __thiscall CShaderBase::GetDebugName(void) const`  
  Returns the fallback string (Unknown). Slots 0129a034, 0129a058 and 0129b3d4 share the address, between deletion and CountReferences. The first belongs to CShaderBase and Ego_r places its deleting helper immediately after GetDebugName. Spelling confirmed by Ego_r 009ad180 and FableWin 02c8dc10.
- **00987eb0**  `public: void __thiscall CPixelShader::Uninitialise(void)`  
  Between CPixelShader assignment at 00987e50 and CountReferences at 00987ee0. Releases Data at +4 then clears it. Ego_r CPixelShaderData::ReferenceCount is +8, whereas vertex shader data counts at +10h. One-PDB spelling at FableWin 03032b40.
- **0098cec0**  `public: __thiscall std::pair<struct std::pair<class CCharString, class CCharString> const, class 'anonymous namespace'::CInitialisedValue<unsigned long, 0>>::~pair<struct std::pair<class CCharString, class CCharString> const, class 'anonymous namespace'::CInitialisedValue<unsigned long, 0>>(void)`  
  The 1ch-byte shader statistics map nodes at 0098dba0 contain a two-string key and a trivial counter. Both maps in 0098dd90 use the same tree erase 0098d120. Their outer entry destroys the strings at +4 then +0. The standalone mutable key destructor is already identified by the list at 00593764 calling 00591f62. FableWin names the outer record in the CShaderStats namespace. One-PDB spelling at FableWin 030446c0.
- **00991e10**  `public: static void __fastcall CCountedPointer<class CLipSyncDataBank>::DeleteData(void *)`  
  009919c0 to 00992220 to 00991e10. RegisterSoundBank initializes PLipSyncBank. Its typed Reset stores this exact delete function in the count block at 00992270. The null guard and deleting slot zero agree with the shared CCountedPointer member.
- **00993a10**  `public: void __thiscall CVectorMap<long, class CASoundManager::CRegisteredBank, class CKeyPairCompareLess<long, class CASoundManager::CRegisteredBank>>::Sort(void)`  
  00993a10 to 009939b0 to 00993730. RegisterSoundBank at 009919c0 reaches the same sort. CASoundManager.h declares RegisteredBanks as the long-keyed map at +30h. The typed LowerBound at 00992290 confirms both the comparator and nested type. Intermediate algorithm models call the 36-byte entry a sound bank record.
- **009d8960**  `public: class CVertexShader const & __thiscall CVertexShader::operator=(class CVertexShader const &)`  
  The handle points at +4 to a shared object counted at +10h. The preceding 009d8950 increments the same count. The shader enable helpers follow at 009d8a80. Ego_r gives this count for CVertexShaderData. CPixelShaderData uses +8 and pixel assignment at 00987e50 returns void. One-PDB spelling at FableWin 02c8dd40.
- **009d8c10**  `public: __thiscall CQuickDrawTriInfo::CQuickDrawTriInfo(void)`  
  Ego_r places Window before String at +14h and UploadedTexture at +18h. The constructor builds the wide string and zeros the two texture words. CompareQuickDrawTriDepth immediately follows at 009d8c30. One-PDB spelling at FableWin 030df510.
- **009e45d0**  `public: virtual __thiscall CMaintainedEvent::~CMaintainedEvent(void)`  
  CMaintainedEvent.h identifies the embedded event at +4 and CBaseClass at +0. Both are explicitly destroyed. This ordinary body sits between its constructor 009e45b0 and deleting destructor 009e45f0. One-PDB spelling at FableWin 030907c0.

### Files, banks and strings

- **009942d0**  `public: void __thiscall CDataOutputStream::AlignData(long)`  
  009942d0 to 00994230. Derives the remaining bytes from the current data position and requested alignment and pads through WriteRepeatedByte. The caller-visible count is a signed long. Spelling confirmed by Ego_r 00afc3e0 and FableWin 030835d0.
- **00997b30**  `public: static long __fastcall CAFile::GetSafeSectorSize(void)`  
  00502170 to 00997b30. CreateWorldLevelWad uses the 2048-byte result for OpenFileReadWrite alignment. The retail run ConvertDirectoryAndFilenameToPath at 009979e0, this function and GetItemFromPath at 00997b40 matches Ego_r 00aff480, 00aff5d0 and 00aff5e0. The HD and DVD queries are separate at 00aff020 and 00aff030. Spelling confirmed by Ego_r 00aff5d0 and FableWin 02fef780.
- **009a0630**  `public: void * __thiscall CCharStringData::'scalar deleting dtor'(unsigned int)`  
  Deletes the array in the embedded CBasicString<char>, clears lengths and tests flag bit zero. The shared string release at 0099e9b0 destroys the same record. FableWin identifies the deleting form for CCharStringData, whose ordinary destructor is modeled at 009a0430. One-PDB spelling at FableWin 02f62720.
- **009a07f0**  `public: __thiscall CCharStringData::CCharStringData(char const *, long)`  
  009a07f0 to 009a0300. After the unsigned length string setter, writes NoRefs=1 at +0dh in the 17-byte Ego_r CCharStringData. The 13-byte string at 009a05e0 omits this store. The outer constructor accepts signed length as in FableWin. One-PDB spelling at FableWin 02f64e70.
- **009a9960**  `public: void * __thiscall std::pair<class CCharString const, class CBankFileManager::CBankInfo>::'scalar deleting dtor'(unsigned int)`  
  Four wide path strings at +4 through +10h are destroyed before the leading key and conditional deletion. CBankInfo copy at 009a9ad0 and the typed bank map iterator 009aa320 give the nontrivial value and const key. One-PDB spelling at FableWin 02fe4d10.
- **009aa210**  `public: __thiscall CBankFileManager::CBankInfo::CBankInfo(void)`  
  Initializes four CWideString paths then clears RegisteredBank at +10h. This is the no-argument record construction. The superficially identical 009a9900 drops one stack argument. One-PDB spelling at FableWin 02fd3be0.
- **009d46d0**  `public: __thiscall std::map<class CCharString, class CArray<unsigned long>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class CArray<unsigned long>>>>::map<class CCharString, class CArray<unsigned long>, struct std::less<class CCharString>, class std::allocator<struct std::pair<class CCharString const, class CArray<unsigned long>>>>(void)`  
  The 20h-byte node contains a string and a 12-byte array. The paired teardown 009d4710 shares the erase used by 009cf3a0. Its CArray<unsigned long> binding agrees with the typed map subscript at 009d4810 and FableWin. Some lower-level insertion models use the vector base. One-PDB spelling at FableWin 02fa0260.

### Definitions, symbols and console

- **009b28d0**  `public: void * __thiscall std::pair<unsigned long const, class CDefPointer<class CDefClassBase>>::'scalar deleting dtor'(unsigned int)`  
  Definition map iterators at 009b26f0 and 009b2730 identify the key and pointee. The corresponding tree erase at 009b40f0 releases the same intrusive pointer. Here it lies at +4 after the unsigned key, with optional record deletion. One-PDB spelling at FableWin 030774c0.
- **009b8990**  `public: void __thiscall CVectorMap<unsigned long, long, class CKeyPairCompareLess<unsigned long, long>>::Sort(void)`  
  009b8990 to 009b8520 to 009b2d40. CCRCSymbolMap::UpdateDirtyQuick at 00a38fe0 uses the same sort. The typed unguarded insertion at 009b2d40 establishes unsigned long keys and long values. The string-keyed variant 009b91d0 is separate. One-PDB spelling at FableWin 03068a50.
- **009b94f0**  `public: void __thiscall CVectorMap<unsigned long, class CDefinitionManager::CDefClassInfo, class CKeyPairCompareLess<unsigned long, class CDefinitionManager::CDefClassInfo>>::Sort(void)`  
  009b94f0 to 009b9490 to 009b91f0. The definition manager at 009b0ac0 uses this sort on 24-byte entries. The linear insert at 009b8c00 and the typed vector push at 009b9170 identify CDefClassInfo. One-PDB spelling at FableWin 03068ec0.
- **009e63f0**  `public: __thiscall CSymbolMap::CSymbolInfo::~CSymbolInfo(void)`  
  Destroys EntryName at +4 then GroupName at +0. The trailing Val is trivial. Ego_r gives that exact layout for the mapped record in the surrounding symbol pair assignments 009e6380 and 009e6410. One-PDB spelling at FableWin 0190aa50.
- **009e6fa0**  `void __fastcall std::__linear_insert<struct std::pair<class CCharString, class CSymbolMap::CSymbolInfo> *, struct std::pair<class CCharString, class CSymbolMap::CSymbolInfo>, class CCompareString<class CSymbolMap::CSymbolInfo>>(struct std::pair<class CCharString, class CSymbolMap::CSymbolInfo> *, struct std::pair<class CCharString, class CSymbolMap::CSymbolInfo> *, struct std::pair<class CCharString, class CSymbolMap::CSymbolInfo>, class CCompareString<class CSymbolMap::CSymbolInfo>)`  
  009e7590 to 009e6fa0 to 009e66f0. Takes the three-string pair by value. The typed unguarded insertion uses CSymbolMap::CSymbolInfo and CCompareString. The earlier-key branch uses copy_backward at 009e6410.
- **009e7590**  `void __fastcall std::__insertion_sort<struct std::pair<class CCharString, class CSymbolMap::CSymbolInfo> *, class CCompareString<class CSymbolMap::CSymbolInfo>>(struct std::pair<class CCharString, class CSymbolMap::CSymbolInfo> *, struct std::pair<class CCharString, class CSymbolMap::CSymbolInfo> *, class CCompareString<class CSymbolMap::CSymbolInfo>)`  
  009e7e40 to 009e7590 to 009e6fa0. Each 16-byte pair is copied into the linear step. The element and comparator also occur in the unguarded insertion at 009e66f0.
- **009e7ec0**  `public: void __thiscall CVectorMap<class CCharString, class CSymbolMap::CSymbolInfo, class CCompareString<class CSymbolMap::CSymbolInfo>>::Sort(void)`  
  009e7ec0 to 009e7e40 to 009e7590. This clears the dirty byte after sorting 16-byte entries. The key is CCharString and the comparison at 009e6530 is used by the typed CCompareString algorithm. One-PDB spelling at FableWin 03095b60.
- **009ebd90**  `public: void __thiscall std::vector<enum EGenericVarType, class std::allocator<enum EGenericVarType>>::push_back(enum EGenericVarType const &)`  
  00b31700 to 009ebd90 to 009ef900. The engine camera appends eight copies of 3. The overflow helper also serves CConsoleCommandParameters constructors 009ebb30 and 009ebb80, where the vector is ParamTypes. This fixes the apparent long as EGenericVarType. One-PDB spelling at FableWin 030b1370.
- **009eedc0**  `public: void * __thiscall std::pair<class CCharString const, class CCountedPointer<class CConsoleInputBase>>::'scalar deleting dtor'(unsigned int)`  
  The adjacent typed find at 009eed20 and lower bound at 009eec10 establish the console map entry with a const string key. It releases the counted value at +4 before the key and tests the scalar delete flag. One-PDB spelling at FableWin 030bbbe0.
- **009ef260**  `public: __thiscall std::pair<class CCharString const, class CCountedPointer<class CConsoleInputBase>>::~pair<class CCharString const, class CCountedPointer<class CConsoleInputBase>>(void)`  
  Ordinary cleanup of the same console tree value as 009eedc0. It destroys the counted pointer at +4 before the string key without checking flags. FableWin places the const-key pair destructor with its deleting version, separately from the mutable pair at 030ac4c0. One-PDB spelling at FableWin 030bbc60.

