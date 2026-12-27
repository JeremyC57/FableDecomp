# C_PGUIDEF_1: the player GUI and its definition under their original names, 85 rows

Account C link-first kit, from two drafts of A (E4_GUIDEF_1) with six more rows. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

85 rows. 0 functions take another name; the others keep theirs and only call by better names. Shared headers: 3 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_PGUIDEF_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0041915A | `void CCountedPointer<CPlayerGui>::ReleaseData(void)` | 0x004175E5 |
| 0x004378E0 | `void CPlayerGui::ForceMiniMapToBeNotCentered(void)` | 0x00636E90 |
| 0x0043FF30 | `bool CDefinitionManager::GetDef<CPlayerGuiDef>(CCharString const &, CDefPointer<CPlayerGuiDef const> *) const` | 0x00438770, 0x004387F0, 0x00438990, 0x00438A20, 0x00438AA0, 0x0043A080, 0x0043A380 |
| 0x0064F885 | `long NPlayerGui::CDrawQuestInfo::AddBarHealth(CThingPhysical const &, CRGBColour const &, CCharString const &, float)` | 0x00891AD0 |
| 0x0082A340 | `void CMiniMapDisplay::SetMarkerGraphic(CThing const &, long)` | 0x00891FA0 |
| 0x013B878C | `CDefPointer<CPlayerGuiDef const> CPlayerGui::PGuiDef` | 12 rows |
| 0x013B8790 | `CCountedPointer<CPlayerGui> CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass` | 0x004175E5, 0x00636E90, 0x00891AD0, 0x00891FA0, 0x0089B110 |

**Not a plain rename.** `CPlayerGui` keeps its definition in the private static `PGuiDef` (0x013B878C). The shared header declared it public, so its symbol had another access letter than in the PDBs, and seven rows called it `g_PlayerGuiDef` with a made-up pointer type and reached `GetDef<CPlayerGuiDef>` (0x0043FF30) by a wrong signature. The singleton itself, `PClass` of `CTBaseSingletonNoDefaultAlloc<CPlayerGui>` (0x013B8790), had four other names in five rows: `g_GlobalCountedPointer`, `g_pPlayerGui`, `g_pGameUI_013b8790` (two rows) and `g_MovieTransitionState`. The kit has 85 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|

**Callees and data under their right names.** The rows of the kit reach these addresses by another name than before.

| Address | Name before | Name now | Rows |
|---|---|---|---|
| 0x0041915A | `?Release@CCountedPointer41915a@@QAEXXZ` | `?ReleaseData@?$CCountedPointer@VCPlayerGui@@@@QAEXXZ` | 0x004175E5 |
| 0x004378E0 | `?ResetDrawSpiritsHealth@CPlayerGui@@QAEXXZ` | `?ForceMiniMapToBeNotCentered@CPlayerGui@@QAEXXZ` | 0x00636E90 |
| 0x0043FF30 | `?GetDef@CDefinitionManager@@QAE_NABVCCharString@@PAUCPlayerGuiDefPointer@@@Z` | `??$GetDef@VCPlayerGuiDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCPlayerGuiDef@@@@@Z` | 0x00438770 0x004387F0 0x00438990 0x00438A20 0x00438AA0 0x0043A080 0x0043A380 |
| 0x0064F885 | `?AddBarHealth@CDrawQuestInfo_Retail@@QAEJPAUCThing_Retail@@ABVCRGBColour@@ABVCCharString@@M@Z` | `?AddBarHealth@CDrawQuestInfo@NPlayerGui@@QAEJABVCThingPhysical@@ABVCRGBColour@@ABVCCharString@@M@Z` | 0x00891AD0 |
| 0x0082A340 | `?SetMarkerGraphic@CMiniMapDisplay_Retail@@QAEXPAUCThing_Retail@@J@Z` | `?SetMarkerGraphic@CMiniMapDisplay@@QAEXABVCThing@@J@Z` | 0x00891FA0 |
| 0x013B878C | `?PGuiDef@CPlayerGui@@2V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A` | `?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A` | 0x00438570 0x00439070 0x0043A570 0x0043B570 |
| 0x013B878C | `?PGuiDef@CPlayerGui@@2V?$CDefPointer@VCPlayerGuiDef@@@@A` | `?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A` | 0x01228B70 |
| 0x013B878C | `?g_PlayerGuiDef@@3UCPlayerGuiDefPointer@@A` | `?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A` | 0x00438770 0x004387F0 0x00438990 0x00438A20 0x00438AA0 0x0043A080 0x0043A380 |
| 0x013B8790 | `?g_GlobalCountedPointer@@3UCCountedPointer41915a@@A` | `?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A` | 0x004175E5 |
| 0x013B8790 | `?g_MovieTransitionState@@3PAUMovieTransitionState@@A` | `?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A` | 0x0089B110 |
| 0x013B8790 | `?g_pGameUI_013b8790@@3PAUCGameUI_Retail@@A` | `?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A` | 0x00891AD0 0x00891FA0 |
| 0x013B8790 | `?g_pPlayerGui@@3PAVCPlayerGui@@A` | `?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A` | 0x00636E90 |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x004175E5 | Name | CConsole CDisplayManager CFrameRateSmoother CGameDefinitionManager CLSocketServer CMainGameComponent CPolymorphic CWorld scoped_ptr |
| 0x00438770 | CCharString CDefinitionManager CGameDefinitionManager CPlayerGuiDef CPlayerGuiDefPointer CScreenMessage CWideString | none |
| 0x004387F0 | CCharString CDefinitionManager CGameDefinitionManager CPlayerGuiDef CPlayerGuiDefPointer | CDrawQuestInfo CPlayerGui CStatBase |
| 0x00438990 | CCharString CDefinitionManager CGameDefinitionManager CLongVector CPlayerGui CPlayerGuiDef CPlayerGuiDefPointer SAbilityButtonEntry | none |
| 0x00438A20 | CCharString CDefinitionManager CGameDefinitionManager CLongVector CPlayerGui CPlayerGuiDef CPlayerGuiDefPointer SAbilityButtonEntry | none |
| 0x00438AA0 | CCharString CDefinitionManager CGameDefinitionManager CPlayerGuiDef CPlayerGuiDefPointer CWideString | C2DBoxF CDisplayManager CMainGameComponent CPlayerGui CScreenMessage CScreenMessageList SScreenMessageNode |
| 0x0043A080 | CDefinitionManager CGameDefinitionManager CPlayerGuiDef CPlayerGuiDefPointer | CDrawAutoPickups CDrawDamage CDrawGuildSeal CDrawMeleeActionButtonEffects CDrawPerceivers CDrawQuestInfo CDrawQuickAccessIcons CList CManager CPlayer CPlayerGui CScreenMessage CScriptScreenText CSubtitleRenderer CWorld SListNode |
| 0x0043A380 | CCharString CDefinitionManager CGameDefinitionManager CPlayerGuiDef CPlayerGuiDefPointer SAbilityButtonEntry | CDrawQuestInfo CDrawStatUpdates CFloatVector CPlayerGui CStatBar CSubtitleRenderer |
| 0x00636E90 | CPlayerGui | CAInputProcess |
| 0x00643D0C | C2DBoxF C2DExtentsI C2DVector CDisplayManager | none |
| 0x00645099 | CDrawAbilityButtons | none |
| 0x00646580 | CDrawMeleeActionButtonEffects | none |
| 0x00651B04 | CDrawAbilityButtons | none |
| 0x00891AD0 | CCharString CCharStringData_Retail CDrawQuestInfo_Retail CGameUI_Retail CInterfaceMap_Retail CMainGameComponent_Retail CMiniMapDisplay_Retail CSubtitleRenderer_Retail CThing_Retail CWideString SEntry | none |
| 0x00891FA0 | CCharStringData_Retail CDrawQuestInfo_Retail CGameUI_Retail CInterfaceMap_Retail CMainGameComponent_Retail CMiniMapDisplay_Retail CSubtitleRenderer_Retail CThing_Retail SEntry | none |
| 0x0089B110 | MovieTransitionState | BoastMethods CGameScriptInterfaceMethods CPlayer CScriptGameResourceObjectMovie CTCBoastUI CThingNative CThingPlayerCreature |
| 0x0121A360 | CStatic_01228b70 | none |
| 0x01228B70 | CDefPointeeBase CDefPointer CPlayerGui CPlayerGuiDef | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CPlayerGui.h | FABLE_RETAIL_CPLAYERGUI_SETDISPLAYBOTTOMHALFGUI | adds the public inline `SetDisplayBottomHalfGUI(bool)` (FableWin.pdb and Ego_d.pdb); Fable.exe has it expanded in 0x00636E90, a store to +0x330 | 0x00636E90 |
| engine/CTBaseSingletonNoDefaultAlloc.h | FABLE_RETAIL_SINGLETON_PROTECTED_CTOR | declares the default constructor of the singleton base, inline and protected (class records of Ego_r.pdb and FableWin.pdb) | 0x0043B570 |
| engine/NPlayerGui_CDrawMeleeActionButtonEffects.h | FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_DRAW | declares the public `Draw` 0x00646580 (Ego_r.pdb) | 0x00651B04 |

**The access of `PGuiDef`.** engine/CPlayerGui.h declares it at two places (two views of the class). Both are private now, `?PGuiDef@CPlayerGui@@0V?$CDefPointer@$$CBVCPlayerGuiDef@@@@A`, as in Ego_r.pdb, FableWin.pdb and Ego_d.pdb. This change needs no switch, so every landed row whose preprocessed text changes is a row of the kit. 63 of the 85 rows are here because of the header and keep their text. No caller is broken by the access: all 85 rows compile.

**The objects of the unedited rows.** The whole objects of all 63 were compiled with HEAD's headers and with the kit's and compared section by section, relocations and symbols included, only without the digits of the unnamed namespace, which follow the path of the source (logs/whole_objects.txt): 58 are the same, and 5 differ in one symbol only, `PGuiDef` with the right access letter (0x00439070, 0x0043A570, 0x004405D0, 0x00440CB0, 0x00444F20). 0x00637830 is not among them: it includes the file of 0x00636E90, which the kit edits.

**Seven rows read the definition by name.** 0x00438770, 0x004387F0, 0x00438990, 0x00438A20, 0x00438AA0, 0x0043A080 and 0x0043A380 use `PGuiDef` and `GetDef<CPlayerGuiDef>`, and the members of `CPlayerGuiDef` have their Ego_r.pdb names. Fable.exe holds `PeekGuiDef` (0x00438570) expanded in all seven. Ego_r.pdb and FableWin.pdb have it as an ordinary function of player_gui.obj, so its home stays strong and no other object may define it.
  - 0x00438770, 0x00438990 and 0x00438A20 stand in the file of 0x00438570 now, on engine/CPlayerGui.h, and their rows include that file. All four functions of this one object equal Fable.exe.
  - 0x004387F0, 0x00438AA0, 0x0043A080 and 0x0043A380 have their own view of the class and cannot share the file. They keep the helper `GetPlayerGuiDef` of the landed text, which stands in an unnamed namespace and has no symbol for the linker; it takes the private `PGuiDef` as its argument now.

**The constructor of the singleton base.** 0x0043B570 made a public default constructor of `CTBaseSingletonNoDefaultAlloc<CPlayerGui>`. The class records of Ego_r.pdb and FableWin.pdb have it written and protected, and FableWin.pdb and Ego_d.pdb have the name `??0?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@IAE@XZ`. The switch `FABLE_RETAIL_SINGLETON_PROTECTED_CTOR` in engine/CTBaseSingletonNoDefaultAlloc.h declares it so; only this row sets it.

**One file for the ability buttons.** GFAnchorToBottomRight (0x00643D0C), `CDrawMeleeActionButtonEffects::Draw` (0x00646580) and DrawButton (0x00645099), DrawAbilityButton (0x0064AE80) and Draw (0x00651B04) of `CDrawAbilityButtons`, all of namespace NPlayerGui, stand in one object, player_gui_draw_modules.obj, in Ego_r.pdb, and in the same order in Fable.exe. At HEAD the object of 0x0064AE80 defined DrawButton a second time, that of 0x00651B04 defined DrawButton and GFAnchorToBottomRight a second time, and that of 0x00646580 GFAnchorToBottomRight a third time, all strongly. Now the file of 0x00651B04 holds all five and the other four rows include it, so each function has one definition, a strong one as before. All five equal Fable.exe (81, 324, 393, 812 and 5,126 bytes).
  - The file uses the shared class engine/NPlayerGui_CDrawAbilityButtons.h in place of the local class of 0x00651B04, and `PlayerGui` and the other members are references as in the PDBs. The four local classes of 0x00643D0C are gone, and `CDrawMeleeActionButtonEffects` comes from its shared header, which gains a switch that declares `Draw`.
  - `GetPlayer()` is the PDB's helper. In DrawAbilityButton the uncastable graphic is read at the constructor call and no longer into a local first. Draw writes `CDrawBase::ClearEffects(Effects)`, because the class has a `ClearEffects()` of its own.
  - The body of GFAnchorToBottomRight has to be visible: with a declaration only, Draw has 5,129 bytes and DrawAbilityButton differs. The head of 0x00646580 says the same of that row.

**Other copies in that object.** At HEAD nine functions in the object of 0x00651B04 differed from their homes. Seven are cured with switches that the headers have already: `std::bitset<274>::test`, `CVectorMap::LowerBound`, `IsHUDTooltipEnabled` and `CEnginePrimitiveHandle::Clear` equal their homes now, and `erase`, `__copy` and the assignment of `std::vector<CEnginePrimitiveHandle>` are no longer in the object. Two are left, `CThing::HasTC` (0x004118C0) and `std::vector<CAbilityButtonGuiDef>::size` (0x0043CAC0). Nothing uses them, and their homes come first in link_order.txt. The four rows that include the file have the same copies (PK_DEBT.tsv, emitter 0x00651B04): 0x00643D0C, 0x00645099 and 0x00646580 have HasTC and `size` new; 0x0064AE80 had a wrong HasTC of its own at HEAD (12 bytes) and has the one of the file now (8 bytes). All are identical to the copies in HEAD's object of 0x00651B04, and nothing but their own debug records (.debug$F) refers to them.
  - Cures tried for HasTC: declared only, compiled in speed mode, and the size mode ended at the end of the file. For `size`: the last of these, an explicit instantiation and a specialization in speed mode. The explicit instantiation changed nothing. In every other case VC7.1 no longer expanded the function, and DrawAbilityButton had 808 or 790 bytes in place of 812.

**The static's own functions.** 0x01228B70, the exit destructor, defines the variable through the shared header. The initializer 0x0121A360 is a thin row that includes the same file. Their symbols `_$E2` and `_$E1` are the compiler's numbers within one file (SELF_MULTI_OK.tsv).

**Five rows reach the singleton by name.** 0x004175E5 resets it with `CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Set(0)`. 0x00636E90, 0x00891AD0, 0x00891FA0 and 0x0089B110 call `CPlayerGui::Get()` and then `ForceMiniMapToBeNotCentered` (0x004378E0), `GetQuestInfo().AddBarHealth` (0x0064F885), `GetMiniMap().SetMarkerGraphic` (0x0082A340) and `GetSubtitleRenderer().IsGamePausedFlagSet`. The local classes these rows had for it are gone. 0x00637830 includes the file of 0x00636E90 and is compiled with the kit.

**Two rows outside the kit close with the variable.** EXPECTED_MOVES.tsv holds 0x01228B30 and 0x0121A350, `standin` to `agree_std`. They are the exit destructor (`_$E2`) and the initializer (`_$E1`) of the singleton's `PClass` (0x013B8790); Fable.exe registers 0x01228B30 with `atexit` in 0x0121A350. The tracker keeps such a row open until its variable has one PDB name ("closes with its datum" in OPEN.tsv). The kit deletes the wrong names of 0x013B8790, so both rows close with it; their files do not change.

**No other name is left for the two addresses.** All landed rows were searched for them: 0x013B8790 and 0x013B878C in the census of the compiled objects, and the text of the rows that have no census (5,011) for the old names.

**Tests.** The test of 0x0064AE80 holds a copy of the text of its two functions; the copy has the new reading of the uncastable graphic, and nothing else in the test changes. The tests of 0x00438570 and 0x00439070 change because `PGuiDef` is private: the second gets its address from the initializer of the variable. That of 0x00438570 declares `PGuiDef` private, and it supplies `CWideString::GetLength`, which the file of that row needs now; what they check is the same. Every row's test was run with the new text and passes.

**Comments.** The head comments of the changed rows name the shared headers and the PDB names now.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- No used copy in the objects of the 85 compiled rows differs from its home, the landed rows that run with the kit included.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` (home 0x004294E2) in 0x004B3A20
  - `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` (home 0x0042AAB3) in 0x004B3A20
  - `?IsHUDTooltipEnabled@CUserProfileManager@@QBE_NXZ` (home 0x00548610) in 0x00643CDA, 0x00645292, 0x0064546F, 0x00652FA4
  - `?Clear@CEnginePrimitiveHandle@@QAEXXZ` (home 0x0041BE70) in 0x00643CDA, 0x00645292, 0x0064546F, 0x00652FA4
  - `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` (home 0x004118C0) in 0x00643CDA, 0x00643D0C, 0x00645099, 0x00645292, 0x0064546F, 0x00646580, 0x0064AE80, 0x00651B04, 0x00652FA4
  - `?size@?$vector@VCAbilityButtonGuiDef@@V?$allocator@VCAbilityButtonGuiDef@@@std@@@std@@QBEIXZ` (home 0x0043CAC0) in 0x00643D0C, 0x00645099, 0x00646580, 0x0064AE80, 0x00651B04

## 3. Open work

- `CThing::HasTC` (home 0x004118C0) is wrong in the object of 0x00651B04 itself, at HEAD and now, and so is `std::vector<CAbilityButtonGuiDef>::size` (home 0x0043CAC0). Both are unused there; the cures tried are above. When 0x00651B04 is cured, the copies in its four rows go with it.
- 0x005EC0F0, `CTCTavernGame::EnterGame`, outside the kit, calls 0x00437FF0 `OpenGameUI`, a name that no PDB has; the landed name of the function is `ClearTargetingHighlight` (Ego_r.pdb, FableWin.pdb). The kit does not change this. The row's own name has a wrong access letter too, so it follows as a whole, with its two callers 0x007D7FD0 and 0x008EF390, in the kit C_TAVERN_1.
- `NPlayerGui::CScreenMessage` has no shared header. 0x00438770 had a local class of it at HEAD, and that class moved with the function into the file of 0x00438570.
- `NPlayerGui::GFToScreen` (0x00643BE2) is an ordinary function: it is number 2 in player_gui_draw_modules.obj of Ego_r.pdb. engine/NPlayerGui_Graphics.h also has it as an inline, and the objects of 17 landed rows outside the kit hold copies of that inline beside the strong home. DrawButton and DrawAbilityButton of this kit write `C2DVector(position)`, as at HEAD, and neither define nor copy it.
- 0x0043CB60, the deleting destructor of the singleton base, still builds the base class directly in a helper of its own, which the protected constructor of the PDBs would not allow; so the switch is off for it. Its class is right (RTTI of its table 0x01231720). The object of 0x0043B570 holds the same function, so the row can include that file; it is not in this kit.
- No work, only a note: 0x0043B570 calls `std::vector<float>::resize`, and Fable.exe calls 0x00442770 there, whose row is named `std::vector<unsigned int>::resize`, as at HEAD. It is one body that the linker shared between vectors of 4-byte elements (the head of 0x00442770 says so); reloc_bindings.tsv has the `float` name on this address already (0x0049BA70). The bytes are equal, and so are the two calls: `memmove` and the fill insert 0x00441020.
- 0x004387F0, 0x00438AA0, 0x0043A080 and 0x0043A380 still have their own view of `CPlayerGui` and of the drawing classes, as at HEAD; the kit only corrects the type and the access of `PGuiDef` in it. Each was tried once with engine/CPlayerGui.h in place of its own class; none of the four compiled, so no bytes were compared for them. The shared header declares neither `UpdateGuiTimer` (called by 0x004387F0) nor `ClearGui`, `UpdateRenown`, `UpdateMorality` and `UpdateCrime` (called by 0x0043A080), and not the rows 0x00438AA0 `AddScreenMessage` and 0x0043A380 `InitialActivate` themselves; its `CSubtitleRenderer` and `C2DBoxF` also clash with the small views in the rows. They need new declarations in the header, so they are left for a kit of their own.
- `CUserProfileManager::GetAssignedInputForAction` (0x00408C90) takes a reference `CActionInputControl&` in the PDBs, a pointer at HEAD. Two callers are in this kit (0x00651B04, 0x00652FA4), the home and two more (0x0049124E, 0x0064FB47) are not; the change belongs to engine/CUserProfileManager.h.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 85.
- Behaviour tests (`logs/kit_tests.log`): 85 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 85 rows pass, 0 stop.
- Call targets (step 4c): C_PGUIDEF_1: 1490 references, 0 BAD, 0 BAD VALUE, 28 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 2 funclet rows left out
- Row data (step 4d): C_PGUIDEF_1: 85 rows read, 173 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 85 row objects, 0 clashes; 21 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 6; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_PGUIDEF_1 renamed homes 21 call sites 146 groups to look at 0
- Local classes (`local_models.py`): 21 sources, 1 new models, OK.
- Access letters against the PDBs (`access.py`): 1383 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on bc9e42eab7 (`logs/land_check.log`).

## Landing

- Queue subject: land: CPlayerGui::PGuiDef is private as in the PDBs, and every row reads the player GUI and its definition by name (85 rows)
- Body: The definition of the player GUI is CPlayerGui::PGuiDef (0x013B878C), a private static in all three PDBs; the shared header declared it public and seven rows called it g_PlayerGuiDef. Five rows reached the GUI itself (0x013B8790) through four made-up globals; they use CTBaseSingletonNoDefaultAlloc<CPlayerGui> now. GetDef<CPlayerGuiDef> (0x0043FF30), CDrawQuestInfo::AddBarHealth, CMiniMapDisplay::SetMarkerGraphic and ForceMiniMapToBeNotCentered are called by their PDB names.
