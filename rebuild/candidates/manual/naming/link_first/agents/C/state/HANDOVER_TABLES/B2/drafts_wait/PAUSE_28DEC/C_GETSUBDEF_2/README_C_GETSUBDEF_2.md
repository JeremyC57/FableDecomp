# C_GETSUBDEF_2: eight rows use the shared body of the definition lookups they call

Account C kit, made on C's second machine. Eight rows, 2 new tests, no shared header is changed, no new switch, no flag. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at BASESHA, gated at GATEDSHA. Independent of C_GETSUBDEF_1.

@COPYLINE@

**On top: what needs reading**

- **The fault.** Each of these rows had a copy of a lookup, `CDefinitionManager::GetDef<T>` or `CDefClassBase::GetSubDef<T>`, that is not the one Fable.exe has at its home, or that was strong beside a pick-any home. Where it was strong (0x00417A58, 0x0064BFBA), a full link stops with LNK2005; where it was pick-any and different, the linker may take the wrong one. Now every copy has its home's bytes and is pick-any.
- **What cures it.** The homes' lookup reads the found handle again when it stores it. That is `FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD` of engine/CDefPointer.h; with it the shared bodies of engine/CDefinitionManager.h give the homes' bytes. All switches stand at HEAD.
- **The rows' own bodies of the lookups are gone** in 0x00417A58, 0x0051FD80 and 0x00B26360; they take the shared one. 0x0064BFBA keeps its text, the same as the shared one: the shared header needs `CDoorDef::StatGetTypeName`, which engine/CDoorDef.h does not have.
- **No row changes its own selection,** so HOME_CHANGE.tsv is not needed. In 0x00417A58 and 0x0064BFBA the foreign copy turns from strong to pick-any.

## 1. The copies

| Row | Function | Its bytes, equal | Lookup, home | Fable.exe calls it at | Copy at HEAD | Copy now | Overloads in the three PDBs, homes |
|---|---|---|---|---|---|---|---|
| 0x004085F0 | `CUserProfileManager::ResetAssignedInputs` | 557 | `GetDef<CControlsDef>` by name, 0x00410820 | 0x00408699, 0x00408706, 0x00408745, 0x004087D8 | pick-any, 112 | pick-any, 104, equal | two: by name, and by index 0x004481D0; one home each |
| 0x00408820 | `CUserProfileManager::ResetAssignedInputsWASD` | 185 | the same | 0x00408894 | pick-any, 112 | pick-any, 104, equal | the same |
| 0x00417A58 | `CMainGameComponent::InitSound` | 2,097 | `GetDef<CSoundDef>` by name, 0x004196B2 | 0x00417AAE, 0x00417CE1 | strong, 95 | pick-any, 92, equal | one, one home |
| 0x0051FD80 | `CThingManager::LoadSingleThing` | 1,320 | `GetDef<CThingBaseDef>` by name, 0x00528760 | 0x0051FF47 | pick-any, 112 | pick-any, 104, equal | three: by name, by index 0x0042AF3C, by name and number (@THIRD@) |
| 0x0064BFBA | `CDrawHighlightingTargetingCursor::Draw` | 2,223 | `GetSubDef<CDoorDef>`, 0x00655D28 | 0x0064C105 | strong, 162, equal | pick-any, 162, equal | one, one home |
| 0x00859EF0 | `CCombatActionBase::OnAnimationLoaded` | 1,196 | `GetDef<CMeleeCombatKnockdownEffects>` by index, 0x0085ABB0 | 0x0085A216 | pick-any, 116 | pick-any, 108, equal | one, one home |
| 0x00B26360 | `CEngine::Initialise` | 5,174 | `GetDef<CEngineDef>`, 0x00430096, and `GetDef<CEnvironmentDef>`, 0x00451354, by name and number | expanded; it calls 0x009ADE10 at 0x00B263A8 and 0x00B26847 | pick-any, 113, unused | pick-any, 101, equal, unused | one each, one home each |
| 0x00CBFB7D | `RunCutsceneMacro` | 74,778 | `GetDef<CCutsceneDef>` by name, 0x00CD2A71 | 0x00CBFCD1 | pick-any, 95 | pick-any, 92, equal | one, one home |

- In 0x0064BFBA `CDefPointer<const CDoorDef>::SetDynamicCast` 0x006557A0 (unused) is equal now, too.
- 0x00B26360 ends in size mode with a frame pointer, so that its two unused copies have the mode of their homes; its other copies do not change.

## 2. What stays as at HEAD

Copies of other names that differ from their homes, all as at HEAD, none new:
@STAYS@

## 3. Evidence

- **Before the build, on trial objects:** own functions equal in 8 of 8 rows, 0x00CBFB7D too: 74,778 bytes compared with Fable.exe, 0 differ outside its 4,602 references, and the references are those of HEAD's object. @CHECKS@
@ACCESS@
- **Marks that steer expansion:** measured one at a time. Taken out because nothing changes without them: `FABLE_RETAIL_CWIDESTRING_FORCEINLINE_DATA_TEXT_EQ` in 0x00417A58, `#pragma auto_inline(off)` in 0x0051FD80 and 0x0064BFBA. Needed: `FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ` in 0x00417A58 (without it 1,972 bytes for 2,097) and `FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND` in 0x0064BFBA (2,060 for 2,223). 0x00CBFB7D keeps its four and their measured numbers in its `Inline-budget` line. The kit adds none.
- **Tests:** 0x004085F0 and 0x00408820 have new ones, which run the rows' own functions from the rows' objects: each control scheme with the game running, only started, or neither; other holders of the definitions or none; lists with and without room. The six others keep their landed logic tests, which do not run the object; for them the proof is the bytes and the references. Tests outside the kit that take in a source of it: 0 (logs/testinc.log).
- **Control:** 50 single changes in the numbers and jumps of the two functions, one at a time: the tests notice all 50.

## 4. Not checked

- The order of functions in a linked image.

## Landing
- Queue subject: `land: eight rows use the shared body of the definition lookups they call (C_GETSUBDEF_2)`
- Body: `Their copies of GetDef<T> and GetSubDef<T> had other bytes than the homes, or were strong beside a pick-any home. No own function changes a byte.`
