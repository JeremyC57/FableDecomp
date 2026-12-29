# C_GETSUBDEF_2: eight rows use the shared body of the definition lookups they call

Account C kit, made on C's second machine. Eight rows, 8 new tests, no shared header is changed, no new switch, no flag. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 6abb1be221, gated at b42aaca43a. Independent of C_GETSUBDEF_1.

**Used copies that differ from their home** (uc_count.py, all eight rows)

| | HEAD | now |
|---|---|---|
| in total | 60 | 54 |
| of these new | | 0 |
| the lookups of this kit | 6 | 0 |

51 of the 54 are in 0x00CBFB7D, three in 0x00859EF0 (section 2). Unused copies that differ: 11 at HEAD, 8 now, none new.

**On top: what needs reading**

- **A known fault of behaviour stays in 0x00CBFB7D, as at HEAD.** Its own copy of `CSExtractParameterList` 0x00CBFACA joins text and character wrongly (it moves the pointer instead of adding the character). The copy is not the row's own function. The cure is prepared for C_NFAULT_1, which takes this file next.
- **12 pairs of HEAD stay** (logs/HEAD_PAIRS.tsv): second definitions of functions of other rows, or a pick-any copy beside a strong home. HEAD's objects of the same rows have the same twelve, with the same selections (headpairs.py). A run with one made-up pair more stops (logs/HEAD_PAIRS_CONTROL.txt). None has to do with the lookups. Section 2 names them.
- **The fault.** Each of these rows had a copy of a lookup, `CDefinitionManager::GetDef<T>` or `CDefClassBase::GetSubDef<T>`, that is not the one Fable.exe has at its home, or that was strong beside a pick-any home. Where it was strong (0x00417A58, 0x0064BFBA), a full link stops with LNK2005; where it was pick-any and different, the linker may take the wrong one. Now every copy has its home's bytes and is pick-any.
- **What cures it.** The homes' lookup reads the found handle again when it stores it. That is `FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD` of engine/CDefPointer.h; with it the shared bodies of engine/CDefinitionManager.h give the homes' bytes. All switches stand at HEAD.
- **The rows' own bodies of the lookups are gone** in 0x00417A58, 0x0051FD80 and 0x00B26360; they take the shared one. 0x0064BFBA keeps its text, the same as the shared one: the shared header needs `CDoorDef::StatGetTypeName`, which engine/CDoorDef.h does not have.
- **The order lists 28 rows for this kit, the kit has 8.** Section 5 names the other 20: three have nothing to do, 12 come with later kits, five get a kit of their own.
- **No row changes its own selection,** so HOME_CHANGE.tsv is not needed. In 0x00417A58 and 0x0064BFBA the foreign copy turns from strong to pick-any.

## 1. The copies

| Row | Function | Its bytes, equal | Lookup, home | Fable.exe calls it at | Copy at HEAD | Copy now | Overloads in the three PDBs, homes |
|---|---|---|---|---|---|---|---|
| 0x004085F0 | `CUserProfileManager::ResetAssignedInputs` | 557 | `GetDef<CControlsDef>` by name, 0x00410820 | 0x00408699, 0x00408706, 0x00408745, 0x004087D8 | pick-any, 112 | pick-any, 104, equal | two: by name, and by index 0x004481D0; one home each |
| 0x00408820 | `CUserProfileManager::ResetAssignedInputsWASD` | 185 | the same | 0x00408894 | pick-any, 112 | pick-any, 104, equal | the same |
| 0x00417A58 | `CMainGameComponent::InitSound` | 2,097 | `GetDef<CSoundDef>` by name, 0x004196B2 | 0x00417AAE, 0x00417CE1 | strong, 95 | pick-any, 92, equal | one, one home |
| 0x0051FD80 | `CThingManager::LoadSingleThing` | 1,320 | `GetDef<CThingBaseDef>` by name, 0x00528760 | 0x0051FF47 | pick-any, 112 | pick-any, 104, equal | three: by name, by index 0x0042AF3C, by name and number (its home in Fable.exe is not known in our tables) |
| 0x0064BFBA | `CDrawHighlightingTargetingCursor::Draw` | 2,223 | `GetSubDef<CDoorDef>`, 0x00655D28 | 0x0064C105 | strong, 162, equal | pick-any, 162, equal | one, one home |
| 0x00859EF0 | `CCombatActionBase::OnAnimationLoaded` | 1,196 | `GetDef<CMeleeCombatKnockdownEffects>` by index, 0x0085ABB0 | 0x0085A216 | pick-any, 116 | pick-any, 108, equal | one, one home |
| 0x00B26360 | `CEngine::Initialise` | 5,174 | `GetDef<CEngineDef>`, 0x00430096, and `GetDef<CEnvironmentDef>`, 0x00451354, by name and number | expanded; it calls 0x009ADE10 at 0x00B263A8 and 0x00B26847 | pick-any, 113, unused | pick-any, 101, equal, unused | one each, one home each |
| 0x00CBFB7D | `RunCutsceneMacro` | 74,778 | `GetDef<CCutsceneDef>` by name, 0x00CD2A71 | 0x00CBFCD1 | pick-any, 95 | pick-any, 92, equal | one, one home |

- In 0x0064BFBA `CDefPointer<const CDoorDef>::SetDynamicCast` 0x006557A0 (unused) is equal now, too.
- 0x00B26360 ends in size mode with a frame pointer, so that its two unused copies have the mode of their homes. No other copy with a known home changes. Of copies without a known home the mode changes these, all pick-any: `CDefPointer<const CDefClassBase>` destructor and `Release` 27 to 24 bytes, its `IsNull` 10 to 8, `Release` of `CDefPointer<const CEngineDef>` and of `CDefPointer<const CEnvironmentDef>` 27 to 24, `allocator<CEngineComponent*>::deallocate` 18 to 22, the `_STLP_alloc_proxy` constructor of `CEngineComponent*` 11 to 14. With the shared body, `SetDynamicCast` of the two handles (50 bytes each) stands in place of their `operator=` (54), and `InternalGetObject` of the base handle (3) is new.

## 2. What stays as at HEAD

Copies of other names that differ from their homes, all as at HEAD, none new:

| Row | Used copies | Names |
|---|---|---|
| 0x00859EF0 | 3 | `CAnimationEntry::GetComponent<CAnimComponentCombatHandedness>` 0x00669CB0, `GetComponent<CAnimComponentCombatMisc>` 0x00738A00, `CThingSearchTools::GetAllThings<CThing, .., CThingFilter_IsValidCombatSpline>` 0x0085B0D0. The row comes again in C_NCURE_17 and C_NHEAD_4 |
| 0x00CBFB7D | 51 | functions of the maps, sets and vectors of the script part, `CSFindThing`, `CSExtractParameterList` and the array helpers of the compiler. The prepared text of C_NFAULT_1 cures them |

Unused and different, as at HEAD: 0x0051FD80 `CThingManager::GetPThingWithUID` 0x0051ED80; 0x0064BFBA `CThing::HasTC` 0x004118C0; 0x00859EF0 `CThing::IsIncludedInThingScans` 0x0048BC40; five in 0x00CBFB7D. The lookups' unused `CDefPointer<const CDoorDef>::SetDynamicCast` is cured, see above.

The 12 pairs:

| Row | Names, homes |
|---|---|
| 0x0051FD80 | `CThingManager::GetLevelBeingLoaded` 0x0051E2C0, `CThingManager::GetPThingWithUID` 0x0051ED80: pick-any beside a strong home |
| 0x0064BFBA | `NPlayerGui::GFAnchorToTopRight` 0x00643CA1: strong |
| 0x00859EF0 | `CCombatActionBase::SetUpCombatAnimationNotes` 0x00859EC0: strong |
| 0x00CBFB7D | `CutsceneMacro_ReadLightScene` 0x00CBF050, `CSFindThing` 0x00CBF9DE, `CSExtractParameterList` 0x00CBFACA, `IsCutsceneSkipped` 0x00CBEB7E, `IsTrue` 0x00CBEDBA, `IsFalse` 0x00CBEE0C, `IsNull` 0x00CBEE5E: strong; copy constructor of `CScriptGameResourceObjectScriptedThingBase` 0x00905330: pick-any beside a strong home |

**Local classes of the eight sources**

| Class | Row | Shared header | Result of the try |
|---|---|---|---|
| `CControlsDef` | 0x004085F0, 0x00408820 | engine/CControlsDef.h | same bytes, 557 and 185; the local class is gone |
| `CMeleeCombatKnockdownEffects` | 0x00859EF0 | engine/CMeleeCombatKnockdownEffects.h | same bytes, 1,196; the local class is gone |
| `CMeleeCombatAbilityDef` | 0x00859EF0 | engine/CMeleeCombatAbilityDef.h | same bytes, 1,196; the local class is gone |
| `CTCCreatureHitNotification` | 0x00859EF0 | engine/CTCCreatureHitNotification.h | does not compile: the header does not declare `StatGetInterfaceType`, which `CThing::GetTC` calls (engine/CThing.h, error C2039). The local class stays, as at HEAD |
| `CThingFilter_IsValidCombatSpline` | 0x00859EF0 | none | stays: a class of the unnamed namespace of this file |

## 3. Evidence

- **Before the build, on trial objects:** own functions equal in 8 of 8 rows, and byte for byte with the same references as HEAD's objects; 0x00CBFB7D has 74,778 bytes. Class tables: 3 with 34 slots, all right. New local classes 0. Call targets: none new. Second definitions: 0 new, 12 of HEAD. Selection: only the two foreign copies named on top change. Files outside the kit that take in a source of it: 0.
- **Against Fable.exe alone, built objects:** all bytes of the eight own functions, the target of every relocation, their exception tables and strings: 8 of 8 equal (logs/retail.tsv).
- **On the built objects:** 8 of 8 tests pass (logs/kit_tests.log); second definitions 0 new, 12 of HEAD; 120 functions compared for their call targets, none new against HEAD; 5,477 references read, 0 wrong. Access letters of every name in the objects against the PDBs (access_def.py): 8 of 8 objects read, 0 names with another letter. The used copies are the same as above.
- **Marks that steer expansion:** measured one at a time. Taken out because nothing changes without them: `FABLE_RETAIL_CWIDESTRING_FORCEINLINE_DATA_TEXT_EQ` in 0x00417A58, `#pragma auto_inline(off)` in 0x0051FD80 and 0x0064BFBA. Needed: `FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ` in 0x00417A58 (without it 1,972 bytes for 2,097) and `FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND` in 0x0064BFBA (2,060 for 2,223). 0x00CBFB7D keeps its four and their measured numbers in its `Inline-budget` line. The kit adds none.
- **Tests: all eight rows have a new one.** Seven link the row's own object and do not link without it; they run the row's function and call its copy of the lookup alone, too: with an empty handle, one of another definition (the last reference or not), one of the same definition, and a definition that is not there.
  - 0x004085F0, 0x00408820: each control scheme with the game running, only started, or neither; other holders of the definitions or none; lists with and without room.
  - 0x00417A58: no to five banks of each kind, four kinds of file names, from disc or not; every call with its texts.
  - 0x0051FD80: 6,000 drawn cases, binary and text, with the found, new and hero thing, the dead, and failing creation.
  - 0x0064BFBA: 20,000 drawn cases; every kind of cursor, the glow steps, the two borders with their places.
  - 0x00B26360: 256 cases; each of the 27 parts with its size, constructor, place and flag, the 34 layers with their parts, the starting values. Both copies of the lookup by name and number are called, 24 cases each.
  - 0x00CBFB7D: **a part of the function only:** 3,000 drawn cases of the frame (lookup, setup lines, macro, skip, followers, lamp, clean-up) and of six verbs. The other verbs, the actors and the sound lines are not run; for them the proof is the bytes and the references.
  - 0x00859EF0 **includes its source instead of the object:** its object calls a function of an unnamed namespace, whose symbol holds a hash of the folder, so a test that links it works in one tree only. The test gives that function itself; 20,000 drawn cases. For the object the proof is the bytes and the references.
  - Tests outside the kit that take in a source of it: 0 (logs/testinc.log).
- **Control:** single changes in the numbers, stores and jumps of the built code, one at a time, on trial objects.
  - Own functions of the six rows with an object test, without 0x00CBFB7D: 942 errors, 911 noticed. The other 31 have no effect or cannot be reached: a value that is overwritten before it is read, another number than 1 for `true`, the search in a component list that is only asked for what is there (0x0064BFBA), the check for no definition after it was found, the last release of a local handle, which can never be the last (0x0064BFBA, 0x00B26360), the element size in the check for an empty list of banks before the two loops of 0x00417A58, where the changed size gives the same answer, and in 0x0051FD80 the way for a name without a text object.
  - The eight lookup copies in them and in 0x00CBFB7D: 119 errors, 89 noticed. The rest: the empty handle set to 0 just before it is written, the check for 0 after a definition was found, and the last release of the local handle, which can never be the last.
  - 0x00CBFB7D, frame of the function (its first 0xC00 bytes and from 0x11CF4 on): 305 errors, 112 noticed. The others lie on the ways its test does not run, or have no effect.
  - 0x00859EF0: 38 errors in the source, all noticed.

## 4. Not checked

- The order of functions in a linked image.
- Errors in the verbs of 0x00CBFB7D that its test does not run.

## 5. Rows of the order that are not in the kit

| Rows | Why |
|---|---|
| 0x0042AF3C, 0x0042B040, 0x00512FE0 | nothing to do: homes, pick-any already |
| 0x005B4A95, 0x00706040, 0x00846100, 0x00846410, 0x00868E50, 0x00869020, 0x008946E0, 0x00894820, 0x00894950, 0x008DA0F0 | come with C_NCURE_17 |
| 0x005E4430 | comes with C_NHARD_17 |
| 0x00706B50 | comes with C_NENGINE_1 and C_NENGINE_2 |
| 0x0057FF92, 0x005935C4, 0x006AE320 | homes that are still strong: C_GETSUBDEF_4 |
| 0x005850FD, 0x00646DBD | hold equal but strong copies of 0x0057FF92 and 0x0042B040: C_GETSUBDEF_4 |

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

1 in 1 rows, open work. The bytes of the copy equal Fable.exe; the name it calls is defined by no landed row.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x00CBFB7D | `??0?$map@HVCCharString@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@3@@std@@QAE@XZ` | `??0?$_Rb_tree@HU?$pair@$$CBHVCCharString@@@std@@U?$_Select1st@U?$pair@$$CBHVCCharString@@@std@@@2@U?$less@H@2@V?$allocator@U?$pair@$$CBHVCCh` | 0x00CD2D61 `?CTree_InitSentinelNode@ListNodeOwner_00cd2d61@@QAEPAU1@KK@Z` | yes |

## Copies that differ from their landed function at HEAD already

The kit changes none of these 62 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 54 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 8.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?GetPThingWithUID@CThingManager@@QAEPAVCThing@@_K@Z` | 0x0051ED80 | 1: 0x0051FD80 | none |
| `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` | 0x004118C0 | 2: 0x0064BFBA 0x00CBFB7D | none |
| `??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_IsValidCombatSpline@?A0x4d72e2d7@@@CThingSearchTools@@QBEXABVCThingFilter_IsValidCombatSpline@?A0x4d72e2d7@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z` | 0x0085B0D0 | 1: 0x00859EF0 | 0x00859EF0 |
| `??$GetComponent@VCAnimComponentCombatHandedness@@@CAnimationEntry@@QBEXPAPBVCAnimComponentCombatHandedness@@@Z` | 0x00669CB0 | 1: 0x00859EF0 | 0x00859EF0 |
| `??$GetComponent@VCAnimComponentCombatMisc@@@CAnimationEntry@@QBEXPAPBVCAnimComponentCombatMisc@@@Z` | 0x00738A00 | 1: 0x00859EF0 | 0x00859EF0 |
| `?IsIncludedInThingScans@CThing@@QBE_NXZ` | 0x0048BC40 | 1: 0x00859EF0 | none |
| `??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@J@std@@@1@ABVCCharString@@@Z` | 0x0042B467 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V1@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V1@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@V1@@std@@@1@ABVCCharString@@@Z` | 0x009AB5D0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@1@ABVCCharString@@@Z` | 0x00CD2B86 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??$_M_find@VCCharString@@@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@_N@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@_N@std@@@1@ABVCCharString@@@Z` | 0x007ACC90 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??$__copy@PAVCScriptThing@@PAV1@H@std@@YIPAVCScriptThing@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z` | 0x008AC2A0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??0?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAE@XZ` | 0x007ADD10 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??0CScriptGameResourceObjectScriptedThingBase@@QAE@ABV0@@Z` | 0x00905330 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??0CScriptGameResourceObjectScriptedThingBase@@QAE@XZ` | 0x007E72A0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@_N@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAE@XZ` | 0x007ADB50 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??1?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAE@XZ` | 0x007ADD50 | 1: 0x00CBFB7D | none |
| `??1?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAE@XZ` | 0x00414EA0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??1?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAE@XZ` | 0x008AC970 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ` | 0x007E74D0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??4?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEAAV0@ABV0@@Z` | 0x008AB1E0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z` | 0x008ABD10 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??A?$map@HVCCharString@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@3@@std@@QAEAAVCCharString@@ABH@Z` | 0x00CD3A16 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEAAVCScriptGameResourceObjectScriptedThingBase@@ABVCCharString@@@Z` | 0x00CD3D2E | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??A?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAEAA_NABVCCharString@@@Z` | 0x008ADF10 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??F?$_Rb_tree_iterator@VCCharString@@U?$_Nonconst_traits@VCCharString@@@std@@@std@@QAEAAU01@XZ` | 0x004AA220 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??M?$CBasicString@D@@QBE_NABV0@@Z` | 0x00429950 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??MCCharString@@QBE_NABV0@@Z` | 0x0042A990 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` | 0x0042AAB3 | 1: 0x00CBFB7D | none |
| `??_GCCharString@@QAEPAXI@Z` | 0x004133A0 | 1: 0x00CBFB7D | none |
| `??_GCScriptGameResourceObjectBase@@UAEPAXI@Z` | 0x006E70A0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??_H@YGXPAXIHP6EPAX0@Z@Z` | 0x004038C0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `??_I@YGXPAXIHP6EX0@Z@Z` | 0x00401400 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?CSExtractParameterList@@YIHAAVCCharString@@AAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z` | 0x00CBFACA | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?CSFindThing@@YI?AVCScriptThing@@ABVCCharString@@AAV?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@@Z` | 0x00CBF9DE | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z` | 0x0040F020 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` | 0x007E70E0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?ShareData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXPAVCScriptGameResourceObjectScriptedThingBase@@PAVCCPPointerInfo@@@Z` | 0x008AA8E0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?_M_clear@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@IAEXXZ` | 0x008ACA50 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?_M_insert_overflow@?$vector@MV?$allocator@M@std@@@std@@IAEXPAMABMABU__true_type@2@I_N@Z` | 0x004408A0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?_M_insert_overflow@?$vector@UCScreenFilterSThingByPass@@V?$allocator@UCScreenFilterSThingByPass@@@std@@@std@@IAEXPAUCScreenFilterSThingByPass@@ABU3@ABU__false_type@2@I_N@Z` | 0x00CD3DCD | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?_M_insert_overflow@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@IAEXPAVC3DVector@@ABV3@ABU__false_type@2@I_N@Z` | 0x0066E370 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?_M_insert_overflow@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEXPAVCCharString@@ABV3@ABU__false_type@2@I_N@Z` | 0x00433530 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?_M_insert_overflow@?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@IAEXPAVCScriptGameResourceObjectScriptedThingBase@@ABV3@ABU__false_type@2@I_N@Z` | 0x00CD36DF | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?_M_insert_overflow@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@IAEXPAVCScriptThing@@ABV3@ABU__false_type@2@I_N@Z` | 0x008AD5F0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@_N@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAEXXZ` | 0x007ACE20 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?clear@?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEXXZ` | 0x00CD3699 | 1: 0x00CBFB7D | none |
| `?clear@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXXZ` | 0x008AD5C0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?erase@?$vector@VCScriptGameResourceObjectScriptedThingBase@@V?$allocator@VCScriptGameResourceObjectScriptedThingBase@@@std@@@std@@QAEPAVCScriptGameResourceObjectScriptedThingBase@@PAV3@0@Z` | 0x00CD3228 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?erase@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEPAVCScriptThing@@PAV3@0@Z` | 0x008AC9D0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?find@?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@ABVCCharString@@@Z` | 0x00515700 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?find@?$map@VCCharString@@V1@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V1@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V1@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V1@@std@@@2@@2@ABVCCharString@@@Z` | 0x009EF360 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?find@?$map@VCCharString@@_NU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@_N@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@_N@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@_N@std@@@2@@2@ABVCCharString@@@Z` | 0x007ADB30 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?find@?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@std@@QBE?AU?$_Rb_tree_iterator@VCCharString@@U?$_Const_traits@VCCharString@@@std@@@2@ABVCCharString@@@Z` | 0x004BAA30 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?push_back@?$vector@MV?$allocator@M@std@@@std@@QAEXABM@Z` | 0x00568850 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?push_back@?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@QAEXABVC3DVector@@@Z` | 0x0066E630 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?push_back@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXABVCCharString@@@Z` | 0x0044BFF0 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?push_back@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXABVCScriptThing@@@Z` | 0x008ADF90 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?resize@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXI@Z` | 0x0049B760 | 1: 0x00CBFB7D | 0x00CBFB7D |
| `?test@?$bitset@$0BBC@@std@@QBE_NI@Z` | 0x00410DE0 | 1: 0x00CBFB7D | 0x00CBFB7D |

## Landing
- Queue subject: `land: eight rows use the shared body of the definition lookups they call (C_GETSUBDEF_2)`
- Body: `Their copies of GetDef<T> and GetSubDef<T> had other bytes than the homes, or were strong beside a pick-any home. No own function changes a byte.`
