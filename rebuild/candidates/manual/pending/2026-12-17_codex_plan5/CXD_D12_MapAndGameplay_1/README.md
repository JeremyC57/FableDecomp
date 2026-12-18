# CXD_D12_MapAndGameplay_1

Base: f164ee5f526d2c3d801e06e6e454160f281e231c

This folder retains 24 of the original 27 accepted proposals. The five-row CX_D12_GameplaySTL_1 builds the same 008eba50, 008f9f30 and 008fa040 spellings and tracks their gate result separately. LEFT.tsv records the other 14. This kit contains decisions only. It includes no staged files or landing-gate results.

## Superseded LEFT entries in CXD_D12_GameAndEngineRecords_1

Only 0069d000 and 00738780 replace prior holds. The FableWin deleting symbols at 0220e280 and 0250fa40 supply the two distinct record types. The retail links are the typed camera map search immediately before the former and three combat iterator users in the unit of the latter. Both release the counted member at +4 and optionally delete the enclosing object. These are unreferenced out-of-line copies. The supporting functions below establish their types without implying calls to either copy.

## Integration

- For 00805a90, 008090e0, 00856780 and 00859040, keep the PDB anonymous namespaces together within each pair. VC7.1 chooses a translation-unit hash for each source. Verify emitted names and all caller relocations together before adopting changes to those sources.
- The two placement helpers follow the models in C3DSkeletalMorph.h and NCreatureMode_CModeHoverBase.h. Their first members are strings. The skeletal record has a CRC and then a vector. The hover record copies its radial area as a block before two scalar fields. Both spellings and the socket list constructors were checked in an isolated VC7.1 object.
- 008f9f50 has conflicting existing binders. The caller at 0090aa40 uses the outer list destructor, while 0122a200 uses the base destructor. The jump at 008fa060 identifies 008f9f50 as base teardown. Coordinate the destructor correction separately before integrating the constructors. No decision here changes 008f9f50.
- The existing one-word copy model at 0083ce60 has a generic counted pointer spelling. Review it alongside the switch definition methods when taking the null constructor. Similarly, keep the 0086de90 sort synchronized with the separate texture specialization at 0086de70 in CXD_C11_VectorMaps_1.

### Camera, targeting and actions

- **0069d000**  `public: void * __thiscall std::pair<enum NCameraModes::EMode const, class CCountedPointer<class NCameraModes::CBaseInit>>::'scalar deleting dtor'(unsigned int)`  
  The typed find at 0069cf90 names the camera mode key and counted CBaseInit value. This immediately adjacent scalar deleting copy releases the counted pointer at +4, tests flag bit zero and returns this. The const enum key accounts for the first word. One-PDB spelling at FableWin 0220e280.
- **00738780**  `public: void * __thiscall std::pair<enum ECombatAbilityDataType const, struct std::pair<class CCountedPointer<class CCombatAbilityData>, class CCombatAbility>>::'scalar deleting dtor'(unsigned int)`  
  CTCCombat::GetCombatAbilityData at 00733620 and GetBlockAbilityIterator at 00734340 and 00734880 expose the nested pair in the iterator. The counted pointer at +4 belongs to its inner pair. The melee ability helpers at 00738720 precede this deleting copy, which tests flag bit zero and returns this. One-PDB spelling at FableWin 0250fa40.
- **00805a90**  `public: void __thiscall 'anonymous namespace'::CGetBestTargetInDirection::operator()(class NPlayerTargeting::CTargetPoint const &)`  
  00804020 to 008065c0 to 00805a90. The search visits a CTargetPoint by const reference and updates the best candidate. Both debug builds agree on the local namespace and reference type. Spelling confirmed by Ego_r 00800e20 and FableWin 024dc6f0.
- **008090e0**  `public: bool __thiscall 'anonymous namespace'::CThingFilter_IsInTargetingRangeAndFOV::operator()(class CThing const &) const`  
  00804020 to 00809a70 to 008090e0 to 006a7150. The predicate combines GetTargetingRangeForTarget at 00802b60 and CThingFilter_IsInFOV. Both debug builds agree on the namespace shared with the search functor. Spelling confirmed by Ego_r 00802930 and FableWin 024db4e0.
- **008543b0**  `public: virtual bool __thiscall NCameraModes::CScriptModuleSpline::GetModuleFOV(float &) const`  
  Slot 5 at 01275a80 of table 01275a6c writes the float at +50h and succeeds. The table has spline deletion at 008545d0 and Update at 00854180. Ego_r separates CurrentFOV from the next float at +54h read by 008543c0. Spelling confirmed by Ego_r 008296b0 and FableWin 0283cbf0.
- **00856780**  `bool __fastcall 'anonymous namespace'::IsValidStrikeEventName(class CCharString const &, bool &, bool &, bool &, bool &)`  
  00859a70 to 00856780. SetupCombatStrikeEvents passes the event name and four bool outputs. 0085b720 is a second caller. The two debug builds share this namespace with the damage helper. Spelling confirmed by Ego_r 00836640 and FableWin 02822fc0.
- **00859040**  `class CThing * __fastcall 'anonymous namespace'::GetThingDoingDamageFromCreatureAndEventName(class CThing &, class CCharString const &, bool, bool, bool)`  
  00859a70 to 00859040. SetupCombatStrikeEvents uses the damaging thing returned for the creature, event name and three flags. The debug signature preserves references and the local namespace. Spelling confirmed by Ego_r 00838890 and FableWin 02822820.
- **0085ee90**  `bool __fastcall NCreatureMode::IsPlayHitResponse(class CThing const &)`  
  008685a0 to 0085ee90. CHitParameters::IsPlayGetHitResponse checks the thing through this namespace helper. The receiver is a const reference in both debug builds. Spelling confirmed by Ego_r 008330c0 and FableWin 02832610.
- **008aaef0**  `public: __thiscall NCameraModes::CScriptModuleDollyThing::CScriptModuleDollyThing(class CThing *, class C3DVector const &, float &)`  
  Installs table 01278188 after constructing the camera module. RotThing, DollyVector and TimeFor360Turn take the CThing pointer, vector reference and float reference respectively. The adjacent deleting destructor is 008aaf30. One-PDB spelling at FableWin 02aa04f0.
- **008afcc0**  `public: __thiscall std::map<unsigned long, class CombatDialogueManager::TSpeechGroupInfo, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class CombatDialogueManager::TSpeechGroupInfo>>>::map<unsigned long, class CombatDialogueManager::TSpeechGroupInfo, struct std::less<unsigned long>, class std::allocator<struct std::pair<unsigned long const, class CombatDialogueManager::TSpeechGroupInfo>>>(void)`  
  The 18h-byte header fits an unsigned long key and one-word TSpeechGroupInfo. This default constructor falls between SaySpeech at 008afc40 and insert_unique at 008afd00. CombatDialogueManager::Init at 008af2b0 binds that insertion for SpeechGroupInfoMap. The local key comparisons and find functions at 008aeed0 and 008aef20 confirm the same type. One-PDB spelling at FableWin 02a481d0.
- **008b2c20**  `public: __thiscall std::map<enum ECombatSequenceIsValidType, bool (__fastcall *)(class CThingCreatureBase const &, class CThingCreatureBase const &), struct std::less<enum ECombatSequenceIsValidType>, class std::allocator<struct std::pair<enum ECombatSequenceIsValidType const, bool (__fastcall *)(class CThingCreatureBase const &, class CThingCreatureBase const &)>>>::map<enum ECombatSequenceIsValidType, bool (__fastcall *)(class CThingCreatureBase const &, class CThingCreatureBase const &), struct std::less<enum ECombatSequenceIsValidType>, class std::allocator<struct std::pair<enum ECombatSequenceIsValidType const, bool (__fastcall *)(class CThingCreatureBase const &, class CThingCreatureBase const &)>>>(void)`  
  008b2c60 to 008b1d40. Constructs a map with an 18h-byte header. The paired cleanup at 008b2c60 calls the typed tree erase at 008b1d40. The mapped predicate accepts two const creature references. One-PDB spelling at FableWin 02a421f0.
- **008b2d40**  `public: __thiscall std::map<enum ECombatSequenceOnStopModuleType, void (__fastcall *)(class CThingCreatureBase &, class CThingCreatureBase &), struct std::less<enum ECombatSequenceOnStopModuleType>, class std::allocator<struct std::pair<enum ECombatSequenceOnStopModuleType const, void (__fastcall *)(class CThingCreatureBase &, class CThingCreatureBase &)>>>::map<enum ECombatSequenceOnStopModuleType, void (__fastcall *)(class CThingCreatureBase &, class CThingCreatureBase &), struct std::less<enum ECombatSequenceOnStopModuleType>, class std::allocator<struct std::pair<enum ECombatSequenceOnStopModuleType const, void (__fastcall *)(class CThingCreatureBase &, class CThingCreatureBase &)>>>(void)`  
  008b2d80 to 008b1dc0. The paired cleanup at 008b2d80 selects the OnStop tree erase. Its two mutable creature references distinguish it from the validity predicate. The intervening cleanup at 008b2cf0 is a separate specialization. One-PDB spelling at FableWin 02a42950.
- **008cc280**  `public: virtual __thiscall NCreatureMode::CModeSummonerLightningOrb::~CModeSummonerLightningOrb(void)`  
  008cc260 to 008cc280. The deleting wrapper identifies this as the ordinary mode destructor. It releases three pointer members and then tears down the named base. One-PDB spelling at FableWin 029f1360.

### World and gameplay records

- **0081e9f0**  `public: class CScriptedMapBrush const & __thiscall CMap::PeekScriptedMapBrush(class CCharString const &) const`  
  This searches the brush list by string and throws on a miss. UpdateScriptedMapBrushes at 00820ab0 binds the matching mutable GetScriptedMapBrush at 0081e960. This second body is the const Peek overload by name, distinct from lookup by integer. Spelling confirmed by Ego_r 0067abe0 and FableWin 022304d0.
- **00820c90**  `public: void __thiscall CMap::ApplyAllScriptedMapBrushes(void)`  
  00820c90 to 00820b80. Walks ScriptedMapBrushes at +ch and calls GetName at 0082e250 before applying each brush. Spelling confirmed by Ego_r 0067c7a0 and FableWin 0222e3e0.
- **008239d0**  `public: __thiscall CFileFormatBrushHeader::CFileFormatBrushHeader(void)`  
  Initialises the flag at +4 and packed LargeThemePalette at +9, matching the Ego_r brush header layout and the records consumed by CMap::LoadBrushesFromFile at 00821010. One-PDB spelling at FableWin 02236810.
- **00827830**  `public: void __thiscall CVectorMap<long, class CCountedPointer<class CContainmentVolume>, class CKeyPairCompareLess<long, class CCountedPointer<class CContainmentVolume>>>::Sort(void)`  
  00827830 to 00827710. The typed sort receives the long key and counted containment volume pair. The wrapper clears the dirty byte after sorting. One-PDB spelling at FableWin 0223c390.
- **0083ce50**  `public: __thiscall CDefPointer<class CThingSwitchDef const>::CDefPointer<class CThingSwitchDef const>(enum ENullDef)`  
  Clears one word, returns this and drops the ignored enum. It directly precedes copy construction at 0083ce60, Release at 0083ce90 and destruction at 0083cec0. The last two name CDefPointer<const CThingSwitchDef>. FableWin has ENullDef then the same one-word copy at 027fbcc0. The switch GetDef is 0083cfa0. One-PDB spelling at FableWin 027fbca0.
- **0088b800**  `public: class CAIStateGroupBase const * __thiscall CAIBrain::PeekLastStateGroup(void) const`  
  Loads PLastStateGroup at +3ch in CAIBrain.h. The state text helper at 0088b7e0 also directly precedes this accessor in Ego_r at 0082f5b0 and FableWin at 02805ac0. The apparent reference at 00477697 crosses two instructions. Spelling confirmed by Ego_r 0082f5d0 and FableWin 02805b00.
- **008aae40**  `public: bool __thiscall CScriptThing::operator!=(class CScriptThing const &) const`  
  Negates equality of the script thing handles. Ego_r places this directly after operator== at 008e9700 as in retail at 008aae20. The same class appears in the assignment at 008ab980. Spelling confirmed by Ego_r 008e9720 and FableWin 02a83880.

### Appearance and animation

- **0086de90**  `public: void __thiscall CVectorMap<long, class CRandomAppearanceMorph::CSkeletalMorph, class CKeyPairCompareLess<long, class CRandomAppearanceMorph::CSkeletalMorph>>::Sort(void)`  
  0086de90 to 0086dd80. The long key and skeletal morph occupy 16 bytes per sorted pair. The 12-byte texture variant 0086de70 uses a separate sort. One-PDB spelling at FableWin 0289fcc0.
- **0086ee50**  `public: void __thiscall std::vector<class CArray<class CRandomAppearanceMorph::CBodyPartMesh>, class std::allocator<class CArray<class CRandomAppearanceMorph::CBodyPartMesh>>>::resize(unsigned int)`  
  0086ee50 to 0086ede0. This one-argument overload creates an empty body part mesh array and destroys it at 006755a0 after forwarding to the typed two-argument resize. Spelling confirmed by Ego_r 0085a0f0 and FableWin 0289ca70.
- **0088ab90**  `void __fastcall std::_Construct<class C3DSkeletalBoneMorph, class C3DSkeletalBoneMorph>(class C3DSkeletalBoneMorph *, class C3DSkeletalBoneMorph const &)`  
  Copies BoneName, BoneNameCRC and Scaling at +0, +4 and +8. The same 20-byte element occurs in the adjacent __uninitialized_copy at 0088abc0 called by 0088b4f0. C3DSkeletalMorph.h and the adjacent morph file operations identify the element. The old helper point label has a different field order.

### Networking

- **008f9e60**  `public: void __thiscall LHNetworkLib::LTimer::Reset(unsigned long)`  
  008f9e60 to 008f9ca0. GetTickCount writes the timer stamp at +100h and the unsigned argument goes to +104h. It then calls Stop. The zero-argument Start is already 008f9d00 and the constructor is 008fa000. One-PDB spelling at FableWin 02b397b0.

