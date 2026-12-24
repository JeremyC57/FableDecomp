# B_CALLERNAMES_10: bank files, threaded files, radial blur, the summoner's and the balverine's actions, camera line of sight and definition managers take their real names, and their callers bind them

Account B link-first kit (B7), plans K5 (54 rows) and O2_12 (16 rows). No row or header is in both; the names they share by address (0x009D5060, 0x009E6270, 0x009FC5C0) are the same in both. Built with `respell_batch.py prep / build --headers --pk-debt` (hand row edits; `logs/B_CALLERNAMES_10.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** These functions stand at HEAD under names of generated or local models (`CMapsAndRegionsDialog::OpenMapDialog` for `CBankFile::ReadData`, `CPredicate_And` for a radial blur getter, `list_T_009eebb0`, thunks named after their address), or their callers call them by other names. A link can then not join the call with its function.

| Group | Homes with a new name | Rows that change with them |
|---|---|---|
| `CThreadedFile` | `SetObjectPriority` 0x0098F0E0, `WaitForObjectToFinish` 0x0098F370 | 0x009D5630, 0x009D5B60 |
| `CBankFile` and `CBankFileAsyncData` | `ReadData` 0x009CBF60, `ChangeLoadingPriority` 0x009D5630 | 0x009CE5E0, 0x009D5970, 0x009D6100, 0x009C3AE0 |
| radial blur: `NScreenEffect::CScreenEffectPriorityStack` and `CEnvironmentSpellEffectInterpolator` | 0x00880F60, 0x00881010, 0x008810C0, 0x00881150, 0x008811D0, 0x006B8310, 0x006B8350 | |
| `CCreatureAction_BalverineDropInFromSky` | the constructors 0x008CCBD0 and 0x008CCC10 | 0x008CC8E0, 0x008CCD70, 0x00905550, 0x0096AF60 |
| `CCreatureAction_SummonerCharge` and `CCreatureAction_SummonerChargeSuccess` (classes of an anonymous namespace) | 0x009702D0, 0x00970370, 0x009703D0, 0x00970500, 0x00970530 | 0x0096FF10 |
| the definition manager | `GetDef<CMessageEventDef>` by name 0x007923C0, `~CDefinitionManager` 0x009B02E0, its deleting destructor 0x009B9270, `~CGameDefinitionManager` 0x00450BFF, its deleting destructor 0x00450BE3, `_M_insert` of the definition map 0x009B5160 | 0x007BE0F9, 0x00832E60, 0x00849140, 0x009378F0, 0x00958840, 0x0097FEA0 |
| `CResourceList` | the destructor 0x009FC5C0 | 0x009FC690, 0x009FC700, 0x00A6A440 |
| the console's line list | `clear` 0x009EE7B0, `~_List_base` 0x009EEBB0, `~list` 0x009EEF20 | |
| input | `CJoystick::ProcessMaintainedEvents` 0x009E4470, `CKeyboard::ProcessMaintainedEventsFromEvent` 0x00A669E0, `~CInputEventPackage` 0x009F6A70 | |
| the symbol map's vector | `__uninitialized_copy` 0x009E6270, `reserve` 0x009E72C0, `DeallocateUnusedMemory` 0x009E7C70 | |
| other shared helpers | `CWorldMap::GetNavigationSectionOffsetInFile` 0x004FE630, `CArray<unsigned short>::push_back` 0x009B4A20, `insert_unique` of the code sections 0x009F1040, `__copy_backward_ptrs` 0x0081A4F0 and 0x00A00460 | 0x0081CD00, 0x00A01290 |
| `NCameraModes::CTools` | `IsLineOfSight` 0x00877C40 and `GetThingPointIntersectionFromTo` 0x008771A0 on the unit of 0x00877840 | 0x00698430, 0x0096F770, 0x007FBE50 |
| single calls | | 0x00406CC0, 0x00870750, 0x0086BB60, 0x0092E950 |

**Names.** Both PDBs, or one: FableWin.pdb alone has 0x007923C0, 0x009702D0, 0x009EEF20 and 0x009F6A70. No PDB lists 0x0081A4F0, 0x009B5160, 0x009EE7B0, 0x009EEBB0, 0x009F1040, 0x00A00460 and 0x009E6270 (the PDB builds use another STL); they have DESCRIPTIVE lines. The DESCRIPTIVE line of 0x009702D0 goes.

**Headers.** Nine add-only opt-ins, off by default, no layout change: engine/CBankFile.h (`..READDATA_DECL`), engine/CCodeSectionManager.h (`..CSECTIONDESC_PUBLIC`, access only: VC7.1 checks the element type's access in the explicit instantiation of 0x009F1040), engine/CCreatureAction_WhisperJumpIntoSky.h (`..CTOR_BODY`), engine/CInputEvent.h (`..KEYBOARD_SETTERS`), engine/NScreenEffect_CScreenEffectPriorityStack.h (`..RADIALBLUR_ACCESSORS`), fable_threaded_file.h (`..SETOBJECTPRIORITY`), engine/CMessageEventDef.h (`..GETDEF_NAME_SPEED_BODY`, scaffolding: only the unused copy in 0x007BE0F9 needs it). engine/CGameDefinitionManager.h (`..DELETING_DTOR`, a marked inline constructor beside the real one 0x0044C6C2, so that 0x00450BE3 can write the class table) and engine/CDefinitionManager.h (`..CTOR_DECL`, declares the constructor 0x009B0470).

**Thin rows (Option S).** 0x009B9270 on 0x009B02E0, 0x00877C40 and 0x008771A0 on 0x00877840: a deleting destructor or a second member of the same unit.

**Copies with a debt line** (`PK_DEBT.tsv`). Each is new in the row, unreferenced in its object, and equal to the copy a landed row already emits (comdat_cmp IDENTICAL: bytes and relocation names). A `// Pick-any:` note in the row says so.

| Row | Copy | Bytes | Landed emitter |
|---|---|---|---|
| 0x0086BB60, 0x00870750 | `CDefString::CDefString(const CCharString&)`, bound to 0x009D5060 at HEAD; that address is `CDefString::SetString`, which the constructor calls | 19 | 0x009ADC90 |
| 0x004FE630 | `std::less<CCharString>::operator()`, home 0x0042AAB3; the lookup must be visible for the row's shape | 43 | 0x004B9370 |

**Class tables.** 22 rows emit a class table and all pass gate step 6.
- Wrong at HEAD, right in every slot now: 0x008CCBD0, 0x008CCC10, 0x0096AF60, 0x0096FF10, 0x009702D0, 0x00970370, 0x00970500, 0x00970530 and 0x009B02E0. The rows had written the classes themselves; the shared headers have the retail slots.
- 0x009FC5C0 and 0x009FC700: the tables of `CFailedAllocationHandler` (0x0129B874) and `CResourceList` (0x0129C808) are right now. Their tables of `CIVCountedPointeeBase` and `CResource` stay wrong as at HEAD: the rows keep the models of these two classes that they have at HEAD, with one virtual function each.
- 0x009FC690: the table of `CResource` stays as at HEAD (its copy of the deleting destructor differs from 0x004664FF); the others are right.
- 0x0092E950 and 0x0096F770: the table of `CIntelligentPointerCreature` is word for word HEAD's; that name is bound to three tables, so the check cannot say which one retail means.
- The other eight rows are right at HEAD and now.

**Home changes, strong -> pick-any (rule 3).** Homes: 0x007923C0, 0x009EE7B0, 0x009EEBB0, 0x009EEF20, 0x009FC5C0, 0x009E7C70, 0x009B9270, 0x00450BE3 (8).
0x009FC5C0 `~CResourceList` is the one home that is no template or deleting destructor (`HOME_CHANGE.tsv`). Fable.exe has it inline in 0x009FC690, for the two lists at 0x009FC69D and 0x009FC6C7, and in 0x009FC700 at 0x009FC707: the table 0x0129C808, `RemoveResource` 0x009FC020, then the tables 0x012354A4, 0x012354D0 and 0x0129B874 in the order of the home.
0x00450BFF `~CGameDefinitionManager` stays strong and written, as at HEAD. Both PDBs have only a forward record of the class, so no flag says that the compiler generated it. Retail stores no class table in it; the row's class has `__declspec(novtable)` for that, marked "Fidelity: scaffolding, not retail", as engine/CArmourDef.h. 0x00450BE3 declares it only.
0x009FC5C0 follows the owner's rule 3: both PDBs mark `~CResourceList` as written by the user, so it is written out, inline, and an unused helper makes the compiler emit it. The second definitions in 0x009FC690 and 0x009FC700 are inline too now and equal to the home, so the name has no two strong definitions any more.

**Copies.** __OUTSIDE__
Copies that differ from their homes, each as at HEAD (size in bytes):
- 0x007BE0F9: called 0x0040F020 (64)
- 0x0081CD00: called 0x0081A530 (23), 0x0081C990 (254)
- 0x00832E60: not called 0x00A01B50 (5)
- 0x00849140: not called 0x00A01B50 (5)
- 0x0097FEA0: called 0x0065DA97 (177); not called 0x004D69EC (27), 0x004D99BF (27)
- 0x009CE5E0: called 0x00464931 (87); not called 0x0046496F (58)
- 0x009D6100: not called 0x009A4400 (40)
- 0x009F1040: not called 0x004294E2 (64)
- 0x009FC690: not called 0x004664FF (50)
- 0x007FBE50: not called 0x00A01B50 (5)
- 0x009FC700: not called 0x004664FF (50)
- The called ones are no names whose home this kit changes.

**Names that stay split, as at HEAD.** 0x004115A0 (0x006D41F0), 0x006B8310 (0x007A9FE0), 0x00747B80 (0x006EDA80), 0x00857F30 (0x0066A690 and its own row), 0x0097DA40 (0x009624D0, 0x0096FCD0), 0x009BF5E0 (0x00B88ED0), 0x009C3A60 (its own row), 0x009D6100 (0x009C8340), 0x009FC690 (0x00AF1600), 0x009FC700 (0x009FC570, by its `??_E` name), 0x00A669E0 (0x00AB6240), 0x013BC870 (0x01223D20, 0x0098F350).

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** 68 unchanged. Two new texts, because the landed ones called the row by its old name: 0x0086BB60 (a stub of `SetString` in place of the constructor) and 0x009B9270 (links the row with all six callees). Each checks at least what the landed one checked.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__.

## Landing

- Queue subject: land: B_CALLERNAMES_10, bank files, threaded files, radial blur, two creatures' actions, camera line of sight and the definition managers take their real names, 70 rows
- Body: 70 rows, nine add-only opt-ins in shared headers, three PK_DEBT lines. After B_SHARED_1 (engine/CCodeSectionManager.h) and B_CALLERNAMES_2.
