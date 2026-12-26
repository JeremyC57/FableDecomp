# E4_STATICS_1: land: 71 rows give static variables, their initializers and exit destructors their original names (E4_STATICS_1)

Built at b5e48ec617 with `respell_batch.py prep / build --hand --headers` (edits: `logs/edits.patch`). No function byte changes.

**Problem.** For a static variable the compiler writes two functions: an initializer (`_$E1`) and an exit destructor (`_$E2`). Many of these rows were landed with a made-up variable (`g_tree_013b8c1c`), an empty class made for one address, or a made-up function name for the exit destructor. So one variable had up to four names.

**Change.** 71 rows:
- 8 initializers of variables that a landed row already defines under the right name: now a thin row that includes that row.
- 11 initializers that define the variable themselves now, with its original name and type, mostly from the shared class; 9 exit destructors belong to them and include the initializer's text.
- 10 exit destructors whose initializer was right already: now a thin row of it.
- 12 rows that read one of these variables, or define it, under another name.
- 21 exit destructors that need no new text. Their object has the symbol `_$E2`, but the name table still had the made-up name; only the table line changes.

**Proof of each variable.** The order of the initializers in Ego_r.pdb is one source. The second one is in the header comment of each row: a landed function that uses the address, the constructor or destructor that is called, or the size of the object. For 0x0121A110 (`error` in ui_dirtydisc.obj) it is the place between two proven neighbours in the same object file. No variable of this kit is a best-evidence name, except the four of the sound library below.

## Own names
| row | name at HEAD | now |
|---|---|---|
| 0x01228A50 | `public: void C01228a50::M(void)` | `_$E2` |
| 0x01228EEC | `void GlobalMethodTailThunk_01228eec(void)` | `_$E2` |
| 0x01228F4D | `void GlobalMethodTailThunk_01228f4d(void)` | `_$E2` |
| 0x01228F57 | `void GlobalMethodTailThunk_01228f57(void)` | `_$E2` |
| 0x01228F61 | `void GlobalMethodTailThunk_01228f61(void)` | `_$E2` |
| 0x01229250 | `void GlobalMethodTailThunk_01229250(void)` | `_$E2` |
| 0x01229560 | `void Release_013babb4(void)` | `_$E2` |
| 0x012295A0 | `void Release_013babbc(void)` | `_$E2` |
| 0x0122A680 | `void GlobalMethodTailThunk_0122a680(void)` | `_$E2` |
| 0x0122AA00 | `void Release_013cb4fc(void)` | `_$E2` |
| 0x0122AC30 | `void Release_013d2e2c(void)` | `_$E2` |
| 0x0122ADD0 | `void GlobalMethodTailThunk_0122add0(void)` | `_$E2` |
| 0x0122ADE0 | `void GlobalMethodTailThunk_0122ade0(void)` | `_$E2` |
| 0x0122ADF0 | `void GlobalMethodTailThunk_0122adf0(void)` | `_$E2` |
| 0x0122AE30 | `void GlobalMethodTailThunk_0122ae30(void)` | `_$E2` |

## Per line
| row | name at HEAD | now | Fable.exe |
|---|---|---|---|
| 0x0053D970 | `NUISystem::CHoveredList NUISystem::HoveredComponents_013b8ad4` | `protected: static std::list<NUISystem::CHoverable *, std::allocator<NUISystem::CHoverable *>> NUISystem::CHoverable::GAlre...` | 0x013B8AD4 |
| 0x0055BB40 | `public: static NUISystem::CRetailList<NUISystem::CHoverable *> NUISystem::CHoverable::GAlreadyHovered` | `protected: static std::list<NUISystem::CHoverable *, std::allocator<NUISystem::CHoverable *>> NUISystem::CHoverable::GAlre...` | 0x013B8AD4 |
| 0x0055BBF0 | `public: static std::list<NUISystem::CComponent *> NUISystem::CHoverable::GHoveredComponents` | `protected: static std::list<NUISystem::CHoverable *, std::allocator<NUISystem::CHoverable *>> NUISystem::CHoverable::GAlre...` | 0x013B8AD4 |
| 0x0067F810 | `CPrototypeVector g_PrimitivePrototypes` | `public: static std::vector<CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>, std::allocator<CCountedPointer<NHitLoca...` | 0x013BA888 |
| 0x00699BF0 | `CDefPointer<CCameraModeDef const> g_DefaultCameraModeDef` | `CDefPointer<CCameraModeDef const> (anonymous)::DEFAULT_CAMERA_MODE_DEF` | 0x013BA8D8 |
| 0x008CFF60 | `CCharString g_CCharString_013bafcc` | `CCharString (anonymous)::SThingNullName` | 0x013BAFCC |
| 0x008D0110 | `CCharString g_CCharString_013bafcc` | `CCharString (anonymous)::SThingNullName` | 0x013BAFCC |
| 0x00B81450 | `public: static CArray<CCountedPointer<CParticleSimulation>> CEngineClothSimulationMeshBase::StaticParticleSims` | `protected: static CArray<CCountedPointer<CParticleSimulation>> CEngineClothSimulationMeshBase::StaticParticleSims` | 0x014378B8 |
| 0x00B81D60 | `CRetailVector<CCountedPointer<CParticleSimulation>> g_PendingReleaseParticleSims` | `protected: static CArray<CCountedPointer<CParticleSimulation>> CEngineClothSimulationMeshBase::StaticParticleSims` | 0x014378B8 |
| 0x00B81D60 | `public: void CRetailVector<CCountedPointer<CParticleSimulation>>::InsertOverflow(CCountedPointer<CParticleSimulation> *, C...` | `protected: void std::vector<CCountedPointer<CParticleSimulation>, std::allocator<CCountedPointer<CParticleSimulation>>>::_...` | 0x00B83970 |
| 0x00B81D60 | `public: void CRetailVector<CCountedPointer<CParticleSimulation>>::clear(void)` | `public: void CArray<CCountedPointer<CParticleSimulation>>::DeallocateMemory(void)` | 0x00B83D30 |
| 0x0121A6D0 | `CRetailList_node0xc g_list_013b8ad4` | `protected: static std::list<NUISystem::CHoverable *, std::allocator<NUISystem::CHoverable *>> NUISystem::CHoverable::GAlre...` | 0x013B8AD4 |
| 0x0121AE40 | `CRetailTree_node0x18 g_tree_013b8c1c` | `public: static std::map<CCharString, CIVCountedPointer<CAnimComponentBase>, std::less<CCharString>, std::allocator<std::pa...` | 0x013B8C1C |
| 0x0121E070 | `CRetailTree_node0x1c g_tree_013ba8c8` | `protected: static std::map<EActionRegisteredType, CCountedPointer<CCreatureActionBase>, std::less<EActionRegisteredType>, ...` | 0x013BA8C8 |
| 0x0121F1A0 | `CRetailTree_node0x20 g_tree_013bae50` | `public: static std::map<CCharString, std::vector<CCharString, std::allocator<CCharString>>, std::less<CCharString>, std::a...` | 0x013BAE50 |
| 0x0121F1E0 | `CRetailTree_node0x20 g_tree_013bae5c` | `public: static std::map<CCharString, std::vector<CCharString, std::allocator<CCharString>>, std::less<CCharString>, std::a...` | 0x013BAE5C |
| 0x0121F740 | `CCharString g_CCharString_013bafcc` | `CCharString (anonymous)::SThingNullName` | 0x013BAFCC |
| 0x012289B0 | `std::vector<CCharString, std::allocator<CCharString>> GForcedStaticMapUpdateList` | `CArray<CCharString> GForcedStaticMapUpdateList` | 0x013B8678 |
| 0x01228EEC | `AutoTinyThunkTarget g_AutoTinyThunkObject_013b8b4c` | `CCharString (anonymous)::TITLE_NAME` | 0x013B8B4C |
| 0x01228EEC | `public: void AutoTinyThunkTarget::Invoke(void)` | `public: CCharString::~CCharString(void)` | 0x0099EAE0 |
| 0x01228F4D | `AutoTinyThunkTarget g_AutoTinyThunkObject_013b8b70` | `CCharString (anonymous)::WEAPONS_SUBTITLE` | 0x013B8B70 |
| 0x01228F4D | `public: void AutoTinyThunkTarget::Invoke(void)` | `public: CCharString::~CCharString(void)` | 0x0099EAE0 |
| 0x01228F57 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013b8b74` | `CCharString (anonymous)::CLOTHES_SUBTITLE` | 0x013B8B74 |
| 0x01228F57 | `public: void AutoTinyThunkTarget::Invoke(void)` | `public: CCharString::~CCharString(void)` | 0x0099EAE0 |
| 0x01228F61 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013b8b78` | `CCharString (anonymous)::ITEMS_SUBTITLE` | 0x013B8B78 |
| 0x01228F61 | `public: void AutoTinyThunkTarget::Invoke(void)` | `public: CCharString::~CCharString(void)` | 0x0099EAE0 |
| 0x012290C0 | `_g_BinaryTree_RefcountedNode_Deleter_012290c0` | `public: static std::map<CCharString, CIVCountedPointer<CAnimComponentBase>, std::less<CCharString>, std::allocator<std::pa...` | 0x013B8C1C |
| 0x012290C0 | `public: void CRetailTree::Erase_005e1f30(SNode *)` | `private: void std::_Rb_tree<CCharString, std::pair<CCharString const, CIVCountedPointer<CAnimComponentBase>>, std::_Select...` | 0x005E1F30 |
| 0x01229250 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013ba898` | `CCharString (anonymous)::UNKNOWN_THREAT_OPINION_SOURCE` | 0x013BA898 |
| 0x01229250 | `public: void AutoTinyThunkTarget::Invoke(void)` | `public: CCharString::~CCharString(void)` | 0x0099EAE0 |
| 0x012292E0 | `_g_CSoundPair_Tree_Deleter_012292e0` | `protected: static std::map<EActionRegisteredType, CCountedPointer<CCreatureActionBase>, std::less<EActionRegisteredType>, ...` | 0x013BA8C8 |
| 0x012292E0 | `public: void CRetailTree::Erase_00696970(SNode *)` | `private: void std::_Rb_tree<EActionRegisteredType, std::pair<EActionRegisteredType const, CCountedPointer<CCreatureActionB...` | 0x00696970 |
| 0x01229560 | `CCountedPointerStatic g_pointer_013babb4` | `CCountedPointer<NAnimationEvents::CManager> NAnimationEvents::PGameEventManager` | 0x013BABB4 |
| 0x012295A0 | `CCountedPointerStatic g_pointer_013babbc` | `CCountedPointer<NAnimationEvents::CManager> NAnimationEvents::PSoundEventManager` | 0x013BABBC |
| 0x01229D00 | `_g_List_RecursiveDestroy_Deleter2_01229d00` | `public: static std::map<CCharString, std::vector<CCharString, std::allocator<CCharString>>, std::less<CCharString>, std::a...` | 0x013BAE50 |
| 0x01229D00 | `public: void CRetailTree::Erase(SNode *)` | `private: void std::_Rb_tree<CCharString, std::pair<CCharString const, std::vector<CCharString, std::allocator<CCharString>...` | 0x007AE0E0 |
| 0x01229D60 | `_g_List_RecursiveDestroy_Deleter3_01229d60` | `public: static std::map<CCharString, std::vector<CCharString, std::allocator<CCharString>>, std::less<CCharString>, std::a...` | 0x013BAE5C |
| 0x01229D60 | `public: void CRetailTree::Erase(SNode *)` | `private: void std::_Rb_tree<CCharString, std::pair<CCharString const, std::vector<CCharString, std::allocator<CCharString>...` | 0x007AE0E0 |
| 0x0122A1C0 | `CCharString g_CCharString_013bafcc` | `CCharString (anonymous)::SThingNullName` | 0x013BAFCC |
| 0x0122A680 | `AutoTinyThunkTarget g_AutoTinyThunkObject_013ca618` | `CSystemManager GSystemManager` | 0x013CA618 |
| 0x0122A680 | `public: void AutoTinyThunkTarget::Invoke_009a5800(void)` | `public: virtual CSystemManager::~CSystemManager(void)` | 0x009A5800 |
| 0x0122AA00 | `CCountedPointerStatic g_pointer_013cb4fc` | `private: static CCountedPointer<CTexture> CTexture::BlankTexture` | 0x013CB4FC |
| 0x0122AC30 | `CCountedPointerStatic g_pointer_013d2e2c` | `CCountedPointer<NParticleEngine::CAEnvironmentInteraction> NParticleEngine::PEnvironmentInteraction` | 0x013D2E2C |
| 0x0122AD80 | `public: static CArray<CCountedPointer<CParticleSimulation>> CEngineClothSimulationMeshBase::StaticParticleSims` | `protected: static CArray<CCountedPointer<CParticleSimulation>> CEngineClothSimulationMeshBase::StaticParticleSims` | 0x014378B8 |
| 0x0122ADD0 | `AutoTinyThunkTarget g_AutoTinyThunkObject_0143bafc` | `PKCCriticalSection g_soundLock` | 0x0143BAFC |
| 0x0122ADE0 | `AutoTinyThunkTarget g_AutoTinyThunkObject_0143bb14` | `PKCCriticalSection g_lock_0143bb14` | 0x0143BB14 |

## Per address: which rows still have another name after this kit?
Read from the object symbols of all landed rows, for every other spelling in the tables. "C" = claimed by or planned by C.

| address | name | rows that still have another name |
|---|---|---|
| 0x0099EAE0 | `CCharString::~CCharString(void)` | 0x006D41F0 0x005DCF70 0x00820E20 0x006E11F0 0x009EB590 0x00591F62 (C) |
| 0x0143BB14 | `PKCCriticalSection g_lock_0143bb14` | 0x00C14820 0x00C14930 0x00C1E570 0x00C0AA10 0x00C0AC00 0x00C1E4D0 0x00C12300 0x00C0AF90 0x00C0B060 0x00C12E50 0x00C14B50 0x00C14BC0 (C); 0x00C11150 0x00C15F10 0x00C10A90 0x00C10D40 (free) |

The other addresses of the table have no other name left.

**Access and type as in the PDBs.** `GForcedStaticMapUpdateList` is a `CArray<CCharString>` (was `std::vector`), `StaticParticleSims` is protected (was public), `GAlreadyHovered` is a protected `std::list<CHoverable*>` (had three other names or types). `SThingNullName` and `DEFAULT_CAMERA_MODE_DEF` have internal linkage in retail, so each file has its own symbol for them.

**Shared header.** `CTexture.h` gets one new switch, `FABLE_RETAIL_CTEXTURE_BLANKTEXTURE`, that declares the private static `BlankTexture`. Without the switch nothing changes.

**Local classes replaced.** 0x0053D970 uses `engine/NUISystem_CMenuEntry.h` and `engine/NUISystem_CUIDef.h` now, 0x012289B0 uses `engine/CArray.h`; their own class models are gone. 0x0121A110 has the empty class `CDirtyDiscError`: no shared header has it, and the row had a made-up empty class in its place.

**Sound library.** The exit destructors 0x0122ADD0 0x0122ADE0 0x0122ADF0 0x0122AE30 take the landed names of their initializers (`g_soundLock`, `g_lock_0143bb14`, `g_DefaultAllocator`, `g_OpenAL`). No PDB covers this library; the kit does not judge these names. The rows of the sound lane that use other names for 0x0143BB14 are in the table above.

**Tracker moves.** An exit destructor that gets the table name `_$E2` goes to "standin", as the 55 rows of C_ATEXIT_1 and the 7 of E4_CALLS_2 did. `_$E2` is the compiler's own name; there is no better one, and each row has one name now instead of two.

**Copies that the objects did not have at HEAD** (each object compared with its HEAD object). They are functions of the shared classes and of the STLport containers that the rows use now, all pick-any. Those with a home in Fable.exe (0x004133A0 0x00414DE0 0x0041CCE4 0x00429A45 0x004B8D30 0x0055C300 0x005DFAA0 0x005E0110 0x005E2460 0x005E2980 0x005E3040 0x005E30C0 0x00695D90 0x00696B30 0x00696D60 0x00696EB0 0x006FAD10 0x007AE190) were compared with it byte by byte, all equal (pk_all: 105 equal, 0 differing copies gained). The others have no home: accessors, constructors of empty containers, helper templates.

**Link.** 10 data symbols are defined in two objects of the kit. Each time it is one thin row and the row that it includes (OPTION_S.tsv), so the gate takes them as one.

**Undefined name.** The object of 0x0121ED80 has the weak name `??_ECAnimFilterNoGroup` now. It is the compiler's alias for the `??_G` in the same object; the included row 0x01229A10 has it at HEAD.

**Other tracker moves.** The strings `TITLE_NAME`, `WEAPONS_SUBTITLE`, `CLOTHES_SUBTITLE`, `ITEMS_SUBTITLE`, `UNKNOWN_THREAT_OPINION_SOURCE` and `SThingNullName` go to "agree_unverified": both PDBs have the initializers of these names, the tracker does not read that for file statics. 0x013CA618 `GSystemManager` goes to "agree_descriptive", because `descriptive_names.tsv` still has a line that says no PDB has the name. Both PDBs have `dynamic initializer for 'GSystemManager'` (lib_system_manager.obj), so that line is out of date. This kit does not touch it.

**Class tables.** 0x00699BF0 and 0x008CFF60 show "BAD" in the class table check; the result is the same at HEAD.

## Left out
- 0x01229120 and 16 rows that use `CAnimationEntry::RegisteredComponentsByType` through `CAnimationEntry.h`: both PDBs have the member private, all of them bind it public. They agree with each other; the group can be put right in one kit later. The initializer 0x0121AE80 is in this kit and follows 0x01229120.
- 0x0122A9A0 and its initializer 0x01224240 (`CMemoryAllocator::Deallocator`): the PDB has the variable protected, the header declares it public. Also the object of 0x0122A9A0 has a copy of `CMemoryAllocator`'s deleting destructor that differs from 0x009A0AE0; a thin row would write that copy a second time. Both rows go together later.
- 0x01224070 (`dynamic initializer for 'CXMVPlayer::PlayerFont'`): its table name is right already; `einit_thunks.tsv` proves it by the hash of the row's text, so the text stays.
- 0x0121AE20 0x0121AE30 (CTCInventoryItem) and 0x0121A360 (`CPlayerGui::PGuiDef`) go with their groups in E4_INVSTAT_1 and E4_GUIDEF_1.

## Landing
- Queue subject: `land: 71 rows give static variables, their initializers and exit destructors their original names (E4_STATICS_1)`
- Body: `The rows define or read each static variable by the name and type of the PDBs; exit destructors are thin rows of their initializer. No function byte changes.`
