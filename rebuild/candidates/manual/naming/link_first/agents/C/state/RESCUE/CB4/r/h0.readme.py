import subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; K='C_R3HDR_0'
rt=subprocess.run(['python3',L+'tools/mkrt.py',K],capture_output=True,text=True).stdout
n=len(open(L+'in/'+K+'/rows.txt').read().split()); P='FABLE_RETAIL_'
H=[('CBankFileAsync.h','CBANKFILEASYNC_POOLALLOCFLAGS','PoolAllocFlags, private static'),
('CCombatManager.h','CCOMBATMANAGER_UPDATECURRENTACTION','UpdateCurrentAction 0x006E8400'),
('CConsole.h','CCONSOLE_REGISTEREDINPUTS','RegisteredConsoleInputs as the map of Ego_r.pdb; four declarations'),
('CConsole.h','CCONSOLE_HISTORYLISTS','the history list and its two iterators as in Ego_r.pdb; ScrollToHistoryBeginning'),
('CConsole.h, CConsoleCommandBase.h','CCONSOLE_LISTCONTAININGSTRING','ConsoleConsoleListContainingString; CConsole is a friend of CConsoleInputBase'),
('CConsoleCommandLine.h','CCONSOLECOMMANDLINE_GETSTRING','GetString, private and inline'),
('CConsoleCommandLine.h','CCONSOLECOMMANDLINE_TEXT_CTOR_BODY','the body of 0x009EEA10, inline'),
('CGPUScratchBufferTextureManager.h','CGPUSCRATCHBUFFERTEXTUREMANAGER_RESOURCEPAGE','the nested struct CResourcePage'),
('CLocalDetailCacheMap.h','CLOCALDETAILCACHEMAP_RENDERUPDATE','two RenderUpdate declarations'),
('CMap.h','CMAP_SCRIPTEDMAPBRUSHES','the scripted map brushes (text of ED1 SIG_2)'),
('CWorldMap.h','CWORLDMAP_APPLYSCRIPTEDMAPBRUSH','ApplyScriptedMapBrush (text of ED1 SIG_2)'),
('CPSCSplineBase.h','CPSCSPLINEBASE_NO_CONTAINERS_NESTED','the two nested data classes in the view without containers'),
('CTCCombat.h','CTCCOMBAT_SETBLOCKPERCENTAGECHANCE','SetBlockPercentageChance'),
('CTCCreatureModeManager.h','CMODEBASE_GETNOFRAMESBEFOREPLAYINGIDLEANIMS','two protected members of CModeBase'),
('CTCTavernGame.h','CTCTAVERNGAME_DESTROYGAMEPIECE','DestroyGamePiece'),
('CThingBodyReorienter.h','CTHINGBODYREORIENTER_STILLCHECKING','IsUpdateNeeded and SetStillCheckingForReorientationAngle'),
('CThingBodyReorienter.h','CTHINGBODYREORIENTER_CTOR','the constructor'),
('NAnimationEvents_CManager.h','NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_PARTS','the event queries of CManager'),
('NThingShot_CTCShotDefinitionBase.h','CTCSHOTDEFINITIONBASE_SETKNOCKDOWN','SetKnockDown 0x007BED30'),
('NPlayerGui_CStatBar.h','NPLAYERGUI_CSTATBAR_CHANGETEXT_CTOR_DECL','the constructors of CChangeText; the class is public for the list members')]
t=f'''# {K}: {n} landed rows take their real names, with opt-ins in 17 shared headers

Account C header kit (builder CB4), built from the edits of reader R3 and from CB1's unbuilt kit C_CONSOLE_1. Built at BASESHA. Gated at GATEDSHA.

**Problem.** These rows called their functions by stand-in names, or used local copies of classes, because the shared header did not declare the member. The headers declare it now, and the rows use the headers.

**Not a plain rename.**

1. **0x00863260 is `CThingBodyReorienter::SetStillCheckingForReorientationAngle(bool)`**, not `CTCPhysicsNavigator::EnableNavigator` (Ego_r.pdb 0x00832050, FableWin.pdb 0x028341E0). In both PDBs it stands directly behind `IsUpdateNeeded`, as here behind 0x00863250. Its callers 0x006622D0 and 0x00836260 pass the thing's `BodyReorienter`. The test is new. The old one defined the function itself and checked the flag after `true` and after `false`. The new one links the row's object, makes the same two checks, and also checks that no other byte changes.

2. **Home change: 0x009EEA10**, the constructor `CConsoleCommandLine(const CCharString&)`, turns from a strong function into a pick-any one (`HOME_CHANGE.tsv`, MAY list of `home_change.py`). Retail expands it at 0x009EB260. No other landed file has a body of this constructor: 0x009EAFF0 and 0x009EB0D0 only declare it, so no copy outside the kit exists. The copy that 0x009EB260 writes is compared with its home in gate step 5.

3. **0x009ED190 `CConsole::Initialise`** (text of CB1): the three used deleting destructors of `CConsoleInputBase`, `CConsoleVariable` and `CConsoleCommandBase` differed from their homes 0x00413480, 0x00413780 and 0x00414FC0. They equal them now, as does the fourth, 0x009EFFF0. The local classes declare all their virtual functions, so the tables 0x0122E5B0, 0x0122E638, 0x0122E5C8 and 0x0129C4E0 have every slot. The classes stay local, because the row calls the constructor 0x00414F30 out of line, while the shared header has it inline.

4. **Corrected identities**, two PDBs each unless noted:

| Address | Name at HEAD | Name now | Ego_r / FableWin |
|---|---|---|---|
| 0x005E9A60 | `Dest_5e9a60`; callers `KillThing` | `CTCTavernGame::DestroyGamePiece(CThingObject*)` | 0x00647490 / 0x022D1A60 |
| 0x00863750 | `CTrackedState_00863750(void*)` | `CThingBodyReorienter::CThingBodyReorienter(CThing&)` | 0x00832B70 / 0x02833FF0 |
| 0x009EAC80 | `CConsole::ResetHistory` | `CConsole::ScrollToHistoryBeginning()` | 0x00B3DD70 / 0x030AE2A0 |
| 0x00692380 | a stand-in | `CCreatureActionBase::InitialiseActionPause()` | 0x00518CA0 / 0x01DB4C10 |
| 0x00734210, callee of 0x0089AFF0 | `CTCInterface30::SetCombatAbility(float, bool)` | `CTCCombat::SetBlockPercentageChance(float, EWeaponClass)` | 0x0074B7A0 / 0x02503D10 |
| 0x006F9720, callee of 0x00692380 | `ActionRegistrar::RegisterAction` | `NAnimationEvents::CManager::AnimHasEvent` | as its home row |

   0x00663490 called the constructor 0x00863750 with a `CThingCreatureBase*`; both PDBs have `CThing&`. 0x0064DAE0 calls `push_back`, not `push_front`: 0x006567EC inserts at `end()`. The three list members under it, 0x0065602F, 0x00656239 and 0x006567EC, get their STLport names here too.

5. **0x006E8400 `CCombatManager::UpdateCurrentAction`** is a descriptive name, in no PDB. At HEAD it was a static `__stdcall` member of another class. Its only caller 0x006EABB0 passes a `CCombatManager` in ecx, so it is an ordinary member.

6. **Rows that lose local classes or a local wrapper**: 0x009EB220, 0x009EB2C0, 0x009EB430 (the map's own `find`), 0x009EB260, 0x009EB590 (nine local types and two forced inlines go), 0x009EAC80, 0x006923A0, 0x00856A20, 0x006F9130, 0x006F9720, 0x006F9790, 0x00820C90, 0x00B20B10, 0x00B21630, 0x00B22310, 0x00F38410.

7. **A copy without a landed home** (`NOHOME_BOOK.tsv`). 0x00B20B60 assigns two `CArray<C3DVector>` members, as the class of the shared header has them. The compiler expands the implicit `CArray<C3DVector>::operator=` there and also writes a copy of it (19 bytes), which nothing in the object uses. Fable.exe has the same function at 0x00B15BB0: the bytes and the call target, the vector `operator=` 0x0075B8D0, were compared and are equal. No call and no pointer in Fable.exe refers to 0x00B15BB0, and it is no landed row. 0x0052AAB0 is booked in the same way for `CArray<unsigned char>`.

8. **0x009EB590** uses the switch of stlport/fable_map.h that compiles `_Rb_global<bool>::_M_increment` for size, so its copy equals the home 0x004292C0.

9. **0x007BED30 is `NThingShot::CTCShotDefinitionBase::SetKnockDown(bool)`** (Ego_r.pdb 0x007BDC00, FableWin.pdb 0x026FB9C0). At HEAD the row had the stand-in `C_007bed30::M`, and its caller 0x008C89D0 called it `CTCPhysicsNavigator::EnableNavigator`, the wrong name that 0x00863260 loses in this kit. The function stores a bool at +0x66. `KnockDown` is at +0x6A in Ego_r.pdb, and the class has one vector before it, which is 4 bytes shorter in Fable.exe. The caller asks for interface 119, `TCI_SHOT_DEFINITION`. In the class and in both programs it stands directly before `SetDecapitate`, here 0x007BED40. The real `CTCPhysicsNavigator::EnableNavigator` is virtual, slot 40, at 0x00727110. 0x008C89D0 is the only caller; the row is taken from ED1's list, where it stood without an edit. The word 0x007BED30 also stands at 0x0043FCE0, by chance: it is the distance in the call of 0x00BFEA14 at 0x0043FCDF. 0x008C89D0 keeps its local copies of `CThing` and `CTCBase`, with which the shared header of the shot class cannot stand; it changes only the class of the call. Its local body of `CDefClassBase::GetSubDef<CWeaponDef>`, which differs from the home 0x0042B1A6, was there at HEAD and is open work.

**Headers.** Every addition is off by default. No declaration of a header goes. The size checks of these headers have fixed numbers (`FABLE_STATIC_ASSERT_AT`), so the added lines change nothing for other sources.

| Header in `engine/` | Switch `FABLE_RETAIL_...` | Adds |
|---|---|---|
'''+''.join(f'| {a} | `{b}` | {c} |\n' for a,b,c in H)+f'''
That `CConsole` is a friend of `CConsoleInputBase` is a guess: no PDB records friends. It rests on the use: 0x009EB590, a static member of `CConsole`, reads each name, and `GetName` is protected in FableWin.pdb.

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No name of a PDB gives way to one that stands in none. In one case both names stand in the PDBs: 0x009EAC80 was called `ResetHistory` by 0x009EAF80 and is `ScrollToHistoryBeginning`. Fable.exe has the four scroll functions in the order of Ego_r.pdb (0x009EABE0, 0x009EAC30, this one, 0x009EAD10). `ResetHistory` has at most 16 bytes there and stands behind `NextInHistory`; 0x009EAF80 has it inline.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. One differs and stays, because the PDB builds use another STL: `list<CStatBar::CChangeText>::push_back(const T&)` 0x006567EC.

**Rows ({n})**

'''+rt+f'''
**Own functions.** All {n} rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at PREBASE: STEPS
Class tables, gate step 6: STEP6. Behaviour tests, `logs/kit_tests.log`: TESTLINE.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

MOVESTABLE

**Texts of others.** 0x009ED190 and 0x009EEA10 are CB1's. 0x009EB260 and 0x009EB590 were ported twice; the text here needs one switch less in `CConsole.h`. The additions to `CMap.h` and `CWorldMap.h` are ED1's.

**Not checked.** The game was not run.

## Landing

- Queue subject: `land: {n} rows take their real names, with opt-ins in 17 shared headers ({K})`
- Body: `Console, animation event, tavern game, map brush, spline and combat functions had stand-in names or local copies of classes, because the shared headers did not declare them. The headers declare them now, off by default. One constructor that retail expands turns pick-any, and three deleting destructors equal their homes.`
'''
open(L+'r/C_R3HDR_0.draft.md','w').write(t)
