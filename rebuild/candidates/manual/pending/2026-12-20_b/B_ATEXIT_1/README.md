# B_ATEXIT_1: fourteen statics get their real names with their initialisers and exit destructors, and the particle system's homes their real classes

Account B link-first kit (B6; researcher SR30, K3_1 and K3_3A). Sixty-one rows. Built at d487ed2722. Gated at de54187b56. Two parts of 39 and 21 rows; they share no row and no name. The sixty-first is 0x00948880, for the build only (Headers).

**Problem.** Part 1: fourteen static members and globals stood under `g_...` names with stand-in classes. The initialiser of each registered an exit thunk under a stand-in type, and the thunk was a free function (`ClearGlobalList_01229e40`, `Release_013b7d4c`) that nothing in the program can call by that name. Part 2: the members of the particle classes stood outside their namespace NParticleEngine or on row-local classes, one under another member's name (0x00AED1B0 was `HasAllocatedDecals`), and their callers bound stand-ins.

# Part 1: statics, initialisers and exit destructors (39 rows)

| Static | Address | Initialiser | Exit destructor |
|---|---|---|---|
| `CUserProfileManager::PClass` | 0x013B7D4C | 0x01219EB0 | 0x012288D0 |
| `CTCInventory::ContextSensitivePreferredItems` | 0x013B8B40 | 0x0121A8B5 | 0x01228F14 |
| `NSpeechGainManager::LayerCount` | 0x013BAB94 | 0x0121E3E0 | 0x012294F0 |
| `NSpeechGainManager::ActiveDialogue` | 0x013BABA0 | 0x0121E3F0 | 0x01229510 |
| `NSpeechGainManager::LayerResponseTimes` | 0x013BABA4 | 0x0121E410 | 0x01229530 |
| `NTCScriptedControl::CActionTalkBase::DefaultCameraTags` | 0x013BAD18 | 0x0121EC80 | 0x01229990 |
| `CTCShapeManager::RegisteredInstantiations` | 0x013BAD80 | 0x0121EE20 | 0x01229AB0 |
| `CTCAvoidRegionExit::ExitMarkers` | 0x013BAEF8 | 0x0121F3F0 | 0x01229E40 |
| `CTCAvoidRegionExit::EntranceMarkers` | 0x013BAEFC | 0x0121F410 | 0x01229E60 |
| `CTCAISummon::AllSummonedCreatures` | 0x013BAF14 | 0x0121F490 | 0x01229EF0 |
| `GFontPixelLookupTable` (anonymous namespace; the landed descriptive name) | 0x013C5A88 | 0x01223EF0 | 0x0122A660 |
| `CSuspendableProcessMicrothread::ProcessStack` | 0x013D2828 | 0x01224310 | 0x0122AA80 |
| `CPhysicsMesh::SingleInstanceCollisionSet` | 0x013D2D1C | 0x012243C0 | 0x0122AAB0 |
| `CIPhysicsFacesSegmentBase::LastSearchIndex` | 0x013D2D48 | 0x01224420 | 0x0122AAF0 |

**Form.** As the landed pair 0x0121A3B0 / 0x01228BF0: the initialiser's file defines the real static, VC7.1 emits `_$E1` and `_$E2` from it, and the thunk is a thin row of that file (OPTION_S.tsv) with the self `_$E2`. The stand-in classes and objects are gone.

The other eleven rows use the names: 0x006E31E0, 0x006E37D0, 0x006E3EC0 (NSpeechGainManager), 0x00716B30, 0x00716DE0 (DefaultCameraTags), 0x007FDEB0, 0x007FDF60 (AllSummonedCreatures), 0x00406DF0 (`CUserProfileManager::Release`), and with a new self 0x006E2B70 `GetTargetGain`, 0x006E3440 `UpdateDialogueElement` (their vector parameter has its allocator argument) and 0x006E4B90 `std::_List_base<CActiveDialogueInfo>::clear`. `LastUpdateFrame` 0x013BAB8C, a plain long, takes its real name too; its descriptive line is deleted with those of 0x01229E40, 0x01229E60 and 0x01229EF0.

# Part 2: the particle system (21 rows)

| Row | Name now |
|---|---|
| 0x00AED1B0, 0x00AED220 | `NParticleEngine::CParticleEmitter::HasAllocatedParticles`, `HasAllocatedDecals` |
| 0x00AEE180, 0x00AEE1E0 | `CParticleEmitter::GetPParticleSystemFromName`, plain and const |
| 0x00AEEFE0, 0x00AF0650 | `CParticleEmitter::DatabaseCopy`, `DatabaseClone` |
| 0x00AF0D00 | `std::__copy` over CCountedPointer<CParticleSystem> |
| 0x00AF5690, 0x00AF58A0, 0x00AF58D0 | `CParticleSystem::DeleteDecal`, `ClearAllParticles`, `ClearAllDecals` |
| 0x00AF5900, 0x00AF7CC0 | the virtual destructor of CParticleSystem and its deleting destructor, a thin row of it |
| 0x00AF6690 | `CComponentInstance::operator=` |
| 0x00AF6E10 | `std::__copy_backward` over pair<EPSCType, CComponentInstance> |
| 0x00AF7210 | `CArray<CEnginePrimitiveHandle>::~CArray` |

0x00AF10E0, 0x00AF4360, 0x00AF4530, 0x00AF7730 and 0x00BC67D0 keep their names and bind the names above and those of 0x006E2500, 0x00AF3F30, 0x00AF3F70, 0x00AF5090, 0x00AF5430, 0x00AF60C0, 0x00AF6120 and 0x00AF6F90. 0x00AF4E10, the constructor of CParticleSystem, only declares the destructor now: its implicit one gave it a used copy of 0x00AF7CC0 with other bytes (40, home 30); the copy equals the home.

# Both parts

**Headers.** NSpeechGainManager.h: four externs take the names of Ego_d.pdb; only 0x006E31E0 and 0x006E3EC0 used the old ones. rows.txt lists 178 rows: the builder compiled the 655 landed rows that reach one of the nine headers and graded the 117 whose preprocessed text changes (a line number in a static assert, or the four externs) with the kit's own 61. All prove, and none of the 117 changes in source, name or table. The object of each of the 117 equals the one compiled from HEAD (objeq_rename.py). None, at HEAD or now, refers to one of the four externs. Old and new names: `g_LastUpdateFrame` -> `LastUpdateFrame` (0x013BAB8C), `g_LayerSpeakerCounts` -> `LayerCount` (0x013BAB94), `g_ActiveDialogue` -> `ActiveDialogue` (0x013BABA0), `g_ResponseTimes` -> `LayerResponseTimes` (0x013BABA4). Eight more get add-only opt-ins (CComponentInstance.h two, the others one), off by default, that no row outside the kit sets:

| Header | Opt-in | Set by |
|---|---|---|
| CUserProfileManager.h | FABLE_RETAIL_CUSERPROFILEMANAGER_PCLASS_MEMBER | 0x00406DF0 |
| CTCShapeManager.h | FABLE_RETAIL_CTCSHAPEMANAGER_REGISTEREDINSTANTIATIONS | 0x0121EE20 |
| CPhysicsMesh.h | FABLE_RETAIL_CPHYSICSMESH_SINGLEINSTANCECOLLISIONSET | 0x012243C0 |
| CIPhysicsFacesSegmentBase.h | FABLE_RETAIL_CIPHYSICSFACESSEGMENTBASE_LASTSEARCH | 0x01224420 |
| NTCScriptedControl_CActionTalkBase.h | FABLE_RETAIL_CACTIONTALKBASE_DEFAULTCAMERATAGS | 0x0121EC80 |
| CParticleEmitter.h | FABLE_RETAIL_CPARTICLEEMITTER_HASALLOCATED | 0x00AED1B0, 0x00AED220 |
| CPSCBase.h | FABLE_RETAIL_CPSCBASE_SETPARTICLESYSTEM | 0x00AF4530 |
| CComponentInstance.h | FABLE_RETAIL_CCOMPONENTINSTANCE_CTOR | 0x00AF4530 |
| CComponentInstance.h | FABLE_RETAIL_CCOMPONENTINSTANCE_ASSIGN_BODY | 0x00AF6690 |

0x00948880 (`CAIStateGroup_GoToPub::Drink`) includes one of these headers, so the build grades it again. Its line `// Flags: default` names no compiler flag and disagrees with the catalog; the kit deletes that line. Code, name and bytes of the row stay.

**Local models.** The kit adds none. These rows keep local classes that have a shared header, as at HEAD: 0x006E3440 (CIntelligentPointer, CTCSoundPlayer, CThing), 0x006E37D0 (CGameDefinitionManager, CGlobalDef, CMainGameComponent, CWorld), 0x00716B30 and 0x00716DE0 (CSubtitledMessage), 0x007FDEB0 (CIntelligentPointer, CTCAISummon), 0x007FDF60 (CDefPointer, CIntelligentPointer, CSummonDef, CTCAISummon), 0x00AEE180, 0x00AEE1E0 and 0x00AEEFE0 (CParticleEmitter, CParticleSystem), 0x00AF0650 (CParticleEmitter), 0x00AF10E0 (C3DOrientationInterpolator, C3DPositionInterpolator, CEnginePersistentPrimitiveBase, CEnginePrimitiveHandle, CIVCountedPointer), 0x00AF4E10 (CParticleSystem, CParticleUpdateParameters), 0x00AF7730 (CComponentInstance) and 0x00BC67D0 (CEngineInternalPrimitiveOcclusionBase).

**Names.** The statics by Ego_d.pdb; Ego_r.pdb lists the initialiser and exit destructor of each. The members by Ego_r.pdb and FableWin.pdb; the STLport instances by the shared headers and the real element types.

**Home changes.** Strong to pick-any. Homes: 0x00AF0D00, 0x00AF6690, 0x00AF6E10, 0x00AF7210, 0x00AF7CC0. Three are template instances and 0x00AF7CC0 is the compiler's deleting destructor. 0x00AF6690 is the memberwise assignment, inline in retail: Fable.exe has it expanded at 0x00AF6DAB (`std::fill`, 0x00AF6D90), 0x00AF6E53 (`std::__copy_backward`, 0x00AF6E10) and 0x00AF6F07 (`std::__copy`, 0x00AF6ED0), and calls it at 0x00AF6CA2 and 0x00AF7841. The object of 0x00AF6E10 holds a copy that equals the home. Both PDBs mark it compiler-generated in the class's own record. It is written out inline in the class behind an opt-in (the owner's rule for compiler-generated homes does not cover copy assignment); a helper in an anonymous namespace, marked as scaffolding, makes the object emit it. The fourteen exit destructors (table of part 1) were strong stand-in functions and are the static `_$E2` of their unit now; gate step 7d lists them as pick-any. Their name `_$E2` is the compiler's and the same in every unit, so the tracker moves them from split_unknown to standin, where the other landed exit destructors of this form stand. SELF_MULTI_OK.tsv lists the fourteen: 30 landed rows have this self already, and the symbols are static, so two of them cannot meet in a link.

**Class tables.** 0x007FDEB0 and 0x007FDF60 had a stand-in virtual before the destructor in their local pointer classes, so slot 0 of the table of CIntelligentPointer<CThing> held the stand-in. It is gone; the tables are retail's now (vtgate2 OK in both).

**Declared, not instantiated.** 0x00AF10E0 names `__destroy_aux` 0x00AF0D80, 0x00AF5900 `__destroy_aux` 0x00AF6F90 and 0x00BC67D0 `~CArray` 0x00AF7210 in a declaration only (`template <> ...;`): retail calls these functions.

**Copies.** Used differing copies in the kit rows: HEAD three, 0x00AF7CC0 in 0x00AF4E10, 0x00AF5CD0 in 0x00AF4530 and 0x00AF6E10 in 0x00AF7730; now none. The unused ones left, 0x00A01B50 in 0x006E3440 and 0x00AF5E10 in 0x00AF4530, stand at HEAD unchanged. Outside the kit every landed copy of a name the kit gives equals its home (OUTDIFF.txt).

**Test.** 0x006E31E0's test uses the new header names. The others are unchanged. All 61 pass.

**Proof.** Every row grades MATCH or RELOCATION_MATCH.

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x004DD159.

**Left.**
- 0x004B8050 (list clear) has many callers with stand-in names; 0x006E4B90, 0x007FDEB0 and the statics 0x013B8B40, 0x013BAD18, 0x013BAD80, 0x013BAEF8, 0x013BAEFC and 0x013D2D48 are still bound under older names by rows outside the kit.
- 0x00AEEF40 is bound as `CParticleEmitter::AddParticleSystem`, its PDB name; its self is still `CGuiVarTransferStruct::Add`, as at HEAD. The tracker counts the two PDB names as split_pdb_multi now.
- 0x00AF5330 (DeleteParticle) waits for 0x00AF56E0, whose object defines its old name; 0x00AF5090 and 0x00AF5430 stay split with 0x00AF56E0, 0x00AF5330 and 0x00AF5770.
- 0x0099A2E0 and 0x006E2500 have callers with other spellings (0x00A006E0, 0x00AAB9A0, 0x006E2550), 0x00AF58D0 has 0x00AED1E0.
- 0x00716B30 and 0x00716DE0 keep the local view of CActionTalkBase they have at HEAD. 0x00BC67D0 keeps its descriptive name. The right one is `??_GCEngineInternalPrimitiveGroup@@UAEPAXI@Z` (PDB, class table slot 0); the compiler emits it only with the class table, so it needs the constructors and slots of the class in the shared headers and goes with 0x00BC64F0 into a later kit.

**Moves.** EXPECTED_MOVES.tsv (49).

## Landing
- Queue subject: `land: 61 rows give fourteen statics and the particle system's members their real names, 49 tracker moves`
- Body: `Link-first (account B, B6, kit B_ATEXIT_1): fourteen statics, their initialisers and exit destructors stand as real pairs under the names of Ego_d.pdb; CParticleEmitter and CParticleSystem members, CComponentInstance's assignment, two STLport helpers and ~CArray<CEnginePrimitiveHandle> take their real names, and their callers with them. Three used differing copies go. NSpeechGainManager.h names four externs; eight headers get add-only opt-ins.`
