# C_PGUI_1: functions of player_gui.obj stand in one file on the shared classes, 13 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **A new header switch, `FABLE_RETAIL_PLAYER_GUI_UNIT`.** Only the file of 0x00438570 sets it. It covers a correction too: the data of CDrawQuestInfo that both PDBs have as public is public only under the switch.
- **`mutable` on two members of CPlayerGui** is a conclusion from the code, not a PDB fact (section 1).

## 1. What changes

13 rows. 2 functions take another name; the others keep theirs and only call by better names. Shared headers: 8 edited, 3 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_PGUI_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00437500 | `void CPlayerGui_UpdateTimer_00437500(float const *, float, float, int *, float *)` | `void CPlayerGui::UpdateTimer(CInterpolationInfo::CInterpolationInfoSet const &, float, float, EPlayerGuiMode &, float &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004387F0 | `void CPlayerGui::RenderUpdateGuiTimers(float)` | `void CPlayerGui::RenderUpdateGuiTimers(CInterpolationInfo::CInterpolationInfoSet const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00442770 | `void std::vector<float>::resize(unsigned int, float const &)` | 0x0043A380 |
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x00438020, 0x004381B0 |

**Not a plain rename.** Each function is right in its own row, but most rows wrote their classes out by hand: CPlayerGui with padding, the drawers, the definition, the two message classes. So 0x00437500 had two names, neither of them retail's: `?CPlayerGui_UpdateTimer_00437500@@...` in its own row and `?UpdateGuiTimer@CPlayerGui@@...` in its caller. And 0x004387F0 had another parameter type than its landed caller 0x00439070 gives it. A call through a missing slot would read the bytes behind the table. The kit has 13 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|

**Renamed homes.** 2 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00437500 | `?CPlayerGui_UpdateTimer_00437500@@YGXPBMMMPAHPAM@Z` | `?UpdateTimer@CPlayerGui@@ABEXABVCInterpolationInfoSet@CInterpolationInfo@@MMAAW4EPlayerGuiMode@@AAM@Z` |
| 0x004387F0 | `?RenderUpdateGuiTimers@CPlayerGui@@QAEXM@Z` | `?RenderUpdateGuiTimers@CPlayerGui@@ABEXABVCInterpolationInfoSet@CInterpolationInfo@@@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00438020 | CCharString CCharStringData CScreenMessage CWideString | none |
| 0x004381B0 | CCharString CCharStringData CScreenMessage CWideString | none |
| 0x00438570 | CScreenMessage | none |
| 0x004387F0 | CDrawQuestInfo CPlayerGui CStatBase | none |
| 0x00438AA0 | C2DBoxF CDisplayManager CMainGameComponent CPlayerGui CScreenMessage CScreenMessageList SScreenMessageNode | none |
| 0x0043A080 | CDrawAutoPickups CDrawDamage CDrawGuildSeal CDrawMeleeActionButtonEffects CDrawPerceivers CDrawQuestInfo CDrawQuickAccessIcons CList CManager CPlayer CPlayerGui CScreenMessage CScriptScreenText CSubtitleRenderer CWorld SListNode | none |
| 0x0043A380 | CDrawQuestInfo CDrawStatUpdates CFloatVector CPlayerGui CStatBar CSubtitleRenderer | none |
| 0x0043B570 | CDrawAutoPickups CScreenMessage CScriptScreenText | CDrawAbilityButtonsPC CDrawBettingHUD CDrawCombatMultiplier CDrawCrime CDrawExperience CDrawFishingGame CDrawLetterBoxBlackBars CDrawMoney CDrawMorality CDrawMouseCursor CDrawProjectileTargetingCentre CDrawQuickAccessIconsPC CDrawReceivedItems CDrawRenown CDrawScreenFade CDrawScriptScreenText CDrawSpiritScores CDrawSpiritsHealth CDrawTargetInfo CDrawWorldTime CFontManager |

**New headers** (one class each):

- engine/NPlayerGui_CDrawAutoPickups.h
- engine/NPlayerGui_CScreenMessage.h
- engine/NPlayerGui_CScriptScreenText.h

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CPlayerGui.h | FABLE_RETAIL_PLAYER_GUI_UNIT | one switch in all eight headers, for the file of 0x00438570 only. CPlayerGui.h: the declarations of ClearGui, InitialActivate, AddScreenMessage (public), UpdateRenown, UpdateMorality, UpdateCrime, UpdateTimer, RenderUpdateGuiTimers (private), the four enumerators of EPlayerGuiMode, `mutable` for GuiMode and FadeInTimer. NPlayerGui_CDrawQuestInfo.h: Clear, Update, and the data GuiMode to OraclePrimitiveHandles as public. The six others: `Update`. All spellings and access letters from the class records of Ego_r.pdb and FableWin.pdb; no layout change | 0x00438570 |
| engine/CSubtitleRenderer.h | FABLE_RETAIL_PLAYER_GUI_UNIT | one switch in all eight headers, for the file of 0x00438570 only. CPlayerGui.h: the declarations of ClearGui, InitialActivate, AddScreenMessage (public), UpdateRenown, UpdateMorality, UpdateCrime, UpdateTimer, RenderUpdateGuiTimers (private), the four enumerators of EPlayerGuiMode, `mutable` for GuiMode and FadeInTimer. NPlayerGui_CDrawQuestInfo.h: Clear, Update, and the data GuiMode to OraclePrimitiveHandles as public. The six others: `Update`. All spellings and access letters from the class records of Ego_r.pdb and FableWin.pdb; no layout change | 0x00438570 |
| engine/NHeroInformationScreens_CManager.h | FABLE_RETAIL_PLAYER_GUI_UNIT | one switch in all eight headers, for the file of 0x00438570 only. CPlayerGui.h: the declarations of ClearGui, InitialActivate, AddScreenMessage (public), UpdateRenown, UpdateMorality, UpdateCrime, UpdateTimer, RenderUpdateGuiTimers (private), the four enumerators of EPlayerGuiMode, `mutable` for GuiMode and FadeInTimer. NPlayerGui_CDrawQuestInfo.h: Clear, Update, and the data GuiMode to OraclePrimitiveHandles as public. The six others: `Update`. All spellings and access letters from the class records of Ego_r.pdb and FableWin.pdb; no layout change | 0x00438570 |
| engine/NPlayerGui_CDrawGuildSeal.h | FABLE_RETAIL_PLAYER_GUI_UNIT | one switch in all eight headers, for the file of 0x00438570 only. CPlayerGui.h: the declarations of ClearGui, InitialActivate, AddScreenMessage (public), UpdateRenown, UpdateMorality, UpdateCrime, UpdateTimer, RenderUpdateGuiTimers (private), the four enumerators of EPlayerGuiMode, `mutable` for GuiMode and FadeInTimer. NPlayerGui_CDrawQuestInfo.h: Clear, Update, and the data GuiMode to OraclePrimitiveHandles as public. The six others: `Update`. All spellings and access letters from the class records of Ego_r.pdb and FableWin.pdb; no layout change | 0x00438570 |
| engine/NPlayerGui_CDrawMeleeActionButtonEffects.h | FABLE_RETAIL_PLAYER_GUI_UNIT | one switch in all eight headers, for the file of 0x00438570 only. CPlayerGui.h: the declarations of ClearGui, InitialActivate, AddScreenMessage (public), UpdateRenown, UpdateMorality, UpdateCrime, UpdateTimer, RenderUpdateGuiTimers (private), the four enumerators of EPlayerGuiMode, `mutable` for GuiMode and FadeInTimer. NPlayerGui_CDrawQuestInfo.h: Clear, Update, and the data GuiMode to OraclePrimitiveHandles as public. The six others: `Update`. All spellings and access letters from the class records of Ego_r.pdb and FableWin.pdb; no layout change | 0x00438570 |
| engine/NPlayerGui_CDrawPerceivers.h | FABLE_RETAIL_PLAYER_GUI_UNIT | one switch in all eight headers, for the file of 0x00438570 only. CPlayerGui.h: the declarations of ClearGui, InitialActivate, AddScreenMessage (public), UpdateRenown, UpdateMorality, UpdateCrime, UpdateTimer, RenderUpdateGuiTimers (private), the four enumerators of EPlayerGuiMode, `mutable` for GuiMode and FadeInTimer. NPlayerGui_CDrawQuestInfo.h: Clear, Update, and the data GuiMode to OraclePrimitiveHandles as public. The six others: `Update`. All spellings and access letters from the class records of Ego_r.pdb and FableWin.pdb; no layout change | 0x00438570 |
| engine/NPlayerGui_CDrawQuestInfo.h | FABLE_RETAIL_PLAYER_GUI_UNIT | one switch in all eight headers, for the file of 0x00438570 only. CPlayerGui.h: the declarations of ClearGui, InitialActivate, AddScreenMessage (public), UpdateRenown, UpdateMorality, UpdateCrime, UpdateTimer, RenderUpdateGuiTimers (private), the four enumerators of EPlayerGuiMode, `mutable` for GuiMode and FadeInTimer. NPlayerGui_CDrawQuestInfo.h: Clear, Update, and the data GuiMode to OraclePrimitiveHandles as public. The six others: `Update`. All spellings and access letters from the class records of Ego_r.pdb and FableWin.pdb; no layout change | 0x00438570 |
| engine/NPlayerGui_CDrawQuickAccessIcons.h | FABLE_RETAIL_PLAYER_GUI_UNIT | one switch in all eight headers, for the file of 0x00438570 only. CPlayerGui.h: the declarations of ClearGui, InitialActivate, AddScreenMessage (public), UpdateRenown, UpdateMorality, UpdateCrime, UpdateTimer, RenderUpdateGuiTimers (private), the four enumerators of EPlayerGuiMode, `mutable` for GuiMode and FadeInTimer. NPlayerGui_CDrawQuestInfo.h: Clear, Update, and the data GuiMode to OraclePrimitiveHandles as public. The six others: `Update`. All spellings and access letters from the class records of Ego_r.pdb and FableWin.pdb; no layout change | 0x00438570 |

**One file for the object.** Both PDBs have the eleven functions in player_gui.obj. Fable.exe holds CPlayerGui::PeekGuiDef (0x00438570) expanded in most of them, and it is an ordinary function in the PDBs, so they belong in one file with it. The file of 0x00438570 had four of them; it gets 0x00437500, 0x00438020, 0x004381B0, 0x004387F0, 0x00438AA0, 0x0043A080 and 0x0043A380, in the order of the addresses. The ten other rows include the file.

**CPlayerGui::UpdateTimer (0x00437500).** All three PDBs have `?UpdateTimer@CPlayerGui@@ABEXABVCInterpolationInfoSet@CInterpolationInfo@@MMAAW4EPlayerGuiMode@@AAM@Z`, a private const member. The body does not use `this`, which is why the old row took it for a free function; the caller 0x004387F0 sets ecx to the CPlayerGui before each call (first at 0x00438816).

**`mutable`.** GuiMode and FadeInTimer are `mutable` under the switch. No PDB records this; it is a conclusion. RenderUpdateGuiTimers and UpdateTimer are const in the PDBs, and the first passes the two members to the second by non-const reference (0x004387FD to 0x00438818).

**CScreenMessage: two inline functions.** The PDBs give the names IsStillShowingText and GetNumberOfLines, not the bodies. The bodies are read from their one place in Fable.exe, CPlayerGui::Update: 0x0043A210 loads the word +4 (FramesToShowFor), 0x0043A213 tests it, and 0x0043A215 jumps to the erase when it is not above 0; 0x0043A217 loads the word +0xC (LinesInText), which 0x0043A21F adds to the number of lines. They are the only accessors of the class that fit these places: GetText returns the text, and IsHardCoded is a function of its own (0x004381B0).

**The five stat bars in InitialActivate (0x0043A380).** The byte +8 that the function clears is CStatBase::ValueInitialised; the old row called it `Active`.

**The constructor 0x0043B570** only takes the two message classes from their headers. Its bytes are the same.

**`vector<float>::resize`.** Fable.exe calls one shared function, 0x00442770, whose home is the resize for unsigned int; reloc_bindings.tsv has the float name for the address already. The files of 0x00438570 and 0x0043B570 only declare the function (the existing switch FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY), so that they do not write a copy of their own under that name; 0x0043B570 did so at HEAD.

**0x0043CB60**, the deleting destructor of the singleton base of CPlayerGui, had a helper `MakeOne` that built an object to make the compiler write the class table, and it needed a public constructor for it. The PDBs have the constructor protected. An explicit instantiation of the shared template writes the same function without the helper, and the constructor is protected now.

**The old name of 0x004387F0**, `?RenderUpdateGuiTimers@CPlayerGui@@QAEXM@Z`, stood in reloc_bindings.tsv with the row as its own and only witness. Fable.exe's caller 0x00439070 has the PDB name already. The line goes with the row's new name.

**The header check.** Without a switch the same changes alter the text of 448 landed rows outside the kit. With it 481 readers of the eight headers were compared and none outside the kit differs.

**Tests.** 12 of the 13 tests are written anew. The old ones, except those of 0x00437500 and 0x00438570, were models that did not link the row. The new ones link the row's object: they call the function by an alternate linker name, count the calls that leave the object and stop at any other one. 46 controls were run, each with one error in the function (or, for 0x0043CB60, another function in its place): every test failed on each of its own. Among them are the double and the missing free of a list node and of the font's count block. The test of 0x0043B570 is as at HEAD, a model.

**Comments.** The head comments of the ten rows that include the file are cut to what is still true, and name the PDBs.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 6 slots of the 4 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Called by the right name here, while the row of the home still has another name: 0x00442770.
- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00442770: 0x007020D0, 0x00887830, 0x00BCD660; 0x0129AAF4: 0x00404720, 0x005DCF70, 0x009EB2C0, 0x009EB590, 0x00A63DB0, 0x00A64230.
- CDrawQuestInfo: GuiMode to OraclePrimitiveHandles are public in both PDBs, and private in the header without the switch. To correct it for every reader is a kit of its own.
- Local classes that stay in other rows: CScreenMessage in 0x004380A0 and 0x0064560D; CScriptScreenText in 0x0043A2A0, 0x0043F490 and 0x0043FDF0; CDrawAutoPickups in 0x0043FA20, 0x00439070, 0x004437E0, 0x006443AC, 0x0064440B and 0x0064D36D.
- Five landed rows have an EPlayerGuiMode of their own with other names for the values: 0x004374B0, 0x004374D0, 0x00437770, 0x00438400 and 0x00438440. In 0x00437770 open and closed are exchanged. Their bytes are right.
- Two addresses keep old names from rows outside the kit: 0x00442770 (vector resize) in 0x007020D0, 0x00887830 and 0x00BCD660, and 0x0129AAF4 (CCharString::NullChar) in 0x00404720, 0x005DCF70, 0x009EB2C0, 0x009EB590, 0x00A63DB0 and 0x00A64230.
- PeekGuiDef has three definitions, all strong and all as at HEAD: its home 0x00438570, and one each in the files of 0x0043B570 and 0x00439070. Fable.exe holds it expanded in both: ten times in 0x0043B570 (first at 0x0043B91A) and four times in 0x00439070 (first at 0x004390F8), with no call to 0x00438570 in either. So a declaration alone does not do for them. All three functions are in player_gui.obj; one file for all of them is a kit of its own.
- The test of 0x0043B570 does not link the row.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 13.
- Behaviour tests (`logs/kit_tests.log`): 13 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 13 rows pass, 0 stop.
- Call targets (step 4c): C_PGUI_1: 391 references, 0 BAD, 0 BAD VALUE, 4 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_PGUI_1: 13 rows read, 25 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 13 row objects, 0 clashes; 2 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PGUI_1 renamed homes 2 call sites 11 groups to look at 0
- Local classes (`local_models.py`): 13 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 654 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on 3cd36e6f17 (`logs/land_check.log`).

## Landing

- Queue subject: land: eleven functions of player_gui.obj stand in one file on the shared CPlayerGui, CScreenMessage and CScriptScreenText; UpdateTimer and RenderUpdateGuiTimers take their PDB names (13 rows)
- Body: 0x00437500 was a free function with a made-up name; it is the private const member CPlayerGui::UpdateTimer, and its caller 0x004387F0 is CPlayerGui::RenderUpdateGuiTimers(const CInterpolationInfoSet&) const. 0x00437500, 0x004387F0 and five functions with local models of the GUI and message classes move into the file of CPlayerGui::PeekGuiDef, which they hold expanded. Two new headers give the classes of the two message lists, a third one CDrawAutoPickups. 0x0043B570 takes all three instead of its own forms.
