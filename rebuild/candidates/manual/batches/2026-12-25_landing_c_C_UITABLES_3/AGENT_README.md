# C_UITABLES_3: the class tables of the last UI and player HUD classes are whole

Account C link-first kit, 96 rows, from A's list of faulty class tables (GROUPS2.tsv, group UI; the table of CQuestInfoElementBar, 0x0125A444, stood in its group OTHER). For each of 37 classes of the namespaces NUISystem and NPlayerGui it holds every row whose object writes one of the class's tables, the rows that give a wrong slot its name, and the thunks and small virtual functions whose object carries a copy of a constructor or destructor of the kit. C_UITABLES_1 and C_UITABLES_2 have landed; CFrontEndManager follows in C_UITABLES_4, which ends the group UI.

- CSprite: 0x0041A8D0 0x0041AB40 0x0041B800 0x0041B870 0x0041C680 0x0041C690 0x0041C6A0 0x0041C6B0 0x0041C6C0 0x0041C6D0 0x0041C6E0 0x0041C6F0 0x0041C760
- CChangingStateComponent: 0x0052CC50 0x0052CCA0 0x0052CCF0 0x0052D700 0x0052D710 0x0052D770
- CScrollingViewport: 0x0053E950 0x0053F120
- CEditBox: 0x0053FE50 0x00540120 0x005401B0 0x005402C0 0x005408F0 0x00540D30 0x00540D40 0x00540D50 0x00540D60 0x00540DD0
- CIconText: 0x00542330 0x00543B30
- CSpellContainerList: 0x00544C10
- CMovie: 0x00548350 0x005483C0 0x00548550
- CSlider: 0x0054A5D0
- CFrontEndList: 0x0054C3A0 0x0054C420 0x0054DA50 0x0054DA60 0x0054DA70
- CViewport: 0x0054EA00 0x0054EA60
- CMesh: 0x00550190 0x00550230 0x00550C10 0x00550C20 0x00550C30
- CMorphingSprite: 0x005540F0 0x005541E0 0x005545D0 0x00555120 0x00555130 0x00555140
- CRedefinerList: 0x00556350 0x00557360
- CNavButton: 0x00558BC0 0x00558D30
- CClickable: 0x0055AEF0 0x0055B460 0x0055B4C0 0x0055B760
- CHoverable: 0x0055BA20 0x0055BA80 0x0055BC30 0x0055C4A0
- CMouseCursor: 0x0055C560
- CQuestInfoElementBar: 0x006463FF 0x0064A450 0x00656B1B
- CQuestInfoElementTimer: 0x0064A4E9
- CQuestInfoElementMiniGameBar: 0x0064A515 0x00656CAA
- CStatBase: 0x0064CC11
- CDrawProjectileTargetingCentre: 0x0064E1BE
- CDrawCombatMultiplier: 0x0064E2A6
- CDrawScreenFade: 0x0064E8DC
- CDrawLetterBoxBlackBars: 0x0064E906
- CDrawBettingHUD: 0x0064E92C
- CDrawExperience: 0x0064E952
- CDrawPerceivers: 0x0064ED06
- CDrawGuildSeal: 0x00651904
- CDrawAbilityButtons: 0x00651A7E
- CDrawWorldTime: 0x006542F7
- CStatBar: 0x0065431D
- CCrimeStatBar: 0x00654392
- CMultiStatBar: 0x006543AF
- CAutoPickupBar: 0x006543FF
- CQuestInfoElement: 0x00656795
- CQuestInfoElementTick: 0x00656C3C 0x00656C77
- CDrawAbilityButtonsPC: 0x006579B0 0x00658020
- CDrawMouseCursor: 0x00658240

## What was wrong

A class table is written with the class. Many rows had a local class with one or a few stand-in slots, or used a shared header without the switch that declares the slots, so the compiler wrote tables that end too early. Some slots led to functions whose landed name was a stand-in; those names are listed below. No own function was wrong; the tables were.

"Before" and "now" give the smallest and the largest number over the rows that write the table. "Wrong" counts the slots whose function is not the one that Fable.exe has there. A table that is too short has more missing slots than the column "wrong" shows. "Now" counts the state after the kit.

| Class | Table | Rows | Slots before | Wrong before | Slots now | Wrong now |
|---|---|---|---|---|---|---|
| CEnginePrimitiveHandle | 0x0122F598 | 25 | 1 to 2 | 0 to 2 | 1 | 0 |
| CSprite | 0x0122F5A4 | 12 | 1 | 0 to 1 | 1 | 0 |
| CSprite | 0x0122F5AC | 12 | 1 to 8 | 0 to 1 | 8 | 0 |
| CSprite | 0x0122F5D4 | 12 | 1 to 149 | 0 to 1 | 149 | 0 |
| CChangingStateComponent | 0x01245DE4 | 6 | 1 to 142 | 0 to 1 | 142 | 0 |
| CChangingStateComponent | 0x01245DBC | 6 | 1 to 9 | 0 to 9 | 8 | 0 |
| CChangingStateComponent | 0x01245DB4 | 6 | 1 | 0 to 1 | 1 | 0 |
| CScrollingViewport | 0x012468A4 | 2 | 1 | 0 to 1 | 1 | 0 |
| CScrollingViewport | 0x012468AC | 2 | 1 to 8 | 0 to 1 | 8 | 0 |
| CScrollingViewport | 0x012468D4 | 2 | 1 to 145 | 0 to 1 | 145 | 0 |
| CEditBox | 0x01246B5C | 6 | 1 | 0 | 1 | 0 |
| CEditBox | 0x01246B64 | 6 | 1 to 8 | 0 to 1 | 8 | 0 |
| CEditBox | 0x01246B8C | 6 | 1 to 156 | 0 to 3 | 156 | 0 |
| CIconText | 0x012470A0 | 2 | 1 | 0 | 1 | 0 |
| CIconText | 0x012470A8 | 2 | 1 | 0 | 8 | 0 |
| CIconText | 0x012470CC | 2 | 1 | 0 | 152 | 0 |
| CSpellContainerList | 0x012475C4 | 1 | 1 | 0 | 153 | 0 |
| CSpellContainerList | 0x012475A0 | 1 | 1 | 1 | 8 | 0 |
| CSpellContainerList | 0x01247598 | 1 | 1 | 1 | 1 | 0 |
| CMovie | 0x0124881C | 3 | 1 to 92 | 1 to 89 | 144 | 0 |
| CMovie | 0x012487EC | 3 | 1 | 0 to 1 | 1 | 0 |
| CMovie | 0x012487F4 | 3 | 1 | 0 to 1 | 8 | 0 |
| CFrontEndList | 0x012491F4 | 4 | 1 | 0 | 1 | 0 |
| CFrontEndList | 0x012491FC | 4 | 1 to 8 | 0 to 1 | 8 | 0 |
| CFrontEndList | 0x01249224 | 4 | 1 to 190 | 0 | 190 | 0 |
| CViewport | 0x01249A5C | 2 | 1 | 0 to 1 | 143 | 0 |
| CViewport | 0x01249A38 | 2 | 1 | 0 to 1 | 8 | 0 |
| CViewport | 0x01249A30 | 2 | 1 | 0 to 1 | 1 | 0 |
| CMesh | 0x01249F9C | 5 | 1 to 149 | 0 to 1 | 149 | 0 |
| CMesh | 0x01249F74 | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CMesh | 0x01249F6C | 5 | 1 | 0 to 1 | 1 | 0 |
| CMorphingSprite | 0x0124A46C | 5 | 1 | 0 to 1 | 1 | 0 |
| CMorphingSprite | 0x0124A474 | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CMorphingSprite | 0x0124A49C | 5 | 1 to 152 | 0 to 1 | 152 | 0 |
| CRedefinerList | 0x0124A994 | 2 | 1 | 0 to 1 | 142 | 0 |
| CRedefinerList | 0x0124A970 | 2 | 1 | 0 to 1 | 8 | 0 |
| CRedefinerList | 0x0124A968 | 2 | 1 | 0 to 1 | 1 | 0 |
| CNavButton | 0x0124B01C | 2 | 1 | 0 | 1 | 0 |
| CNavButton | 0x0124B024 | 2 | 1 | 0 | 8 | 0 |
| CNavButton | 0x0124B04C | 2 | 1 | 0 | 150 | 0 |
| CClickable | 0x0124BD2C | 3 | 1 to 134 | 0 to 134 | 150 | 0 |
| CClickable | 0x0124BD00 | 3 | 1 to 4 | 0 to 4 | 1 | 0 |
| CClickable | 0x0124BD08 | 3 | 1 to 6 | 0 to 6 | 8 | 0 |
| CHoverable | 0x0124BFB4 | 4 | 1 to 66 | 0 to 65 | 146 | 0 |
| CHoverable | 0x0124BF90 | 4 | 1 | 0 to 1 | 8 | 0 |
| CHoverable | 0x0124BF88 | 4 | 1 | 0 to 1 | 1 | 0 |
| CQuestInfoElementTimer | 0x0125A458 | 1 | 1 | 1 | 4 | 0 |
| CQuestInfoElementMiniGameBar | 0x0125A46C | 2 | 1 | 1 | 4 | 0 |
| CStatBase | 0x0125A4E4 | 2 | 1 | 1 | 2 | 0 |
| CStatBar | 0x0125A738 | 2 | 2 | 1 | 3 | 0 |
| CDrawProjectileTargetingCentre | 0x0125A600 | 1 | 1 | 1 | 2 | 0 |
| CDrawCombatMultiplier | 0x0125A624 | 1 | 1 | 1 | 2 | 0 |
| CDrawScreenFade | 0x0125A640 | 1 | 1 | 1 | 2 | 0 |
| CDrawLetterBoxBlackBars | 0x0125A64C | 1 | 1 | 1 | 2 | 0 |
| CDrawBettingHUD | 0x0125A658 | 1 | 1 | 1 | 2 | 0 |
| CDrawExperience | 0x0125A664 | 1 | 1 | 1 | 2 | 0 |
| CDrawPerceivers | 0x0125A670 | 1 | 1 | 1 | 2 | 0 |
| CDrawGuildSeal | 0x0125A6BC | 1 | 1 | 1 | 2 | 0 |
| CDrawAbilityButtons | 0x0125A6C8 | 1 | 1 | 1 | 9 | 0 |
| CDrawWorldTime | 0x0125A72C | 1 | 1 | 1 | 2 | 0 |
| CCrimeStatBar | 0x0125A748 | 1 | 1 | 1 | 3 | 0 |
| CMultiStatBar | 0x0125A758 | 1 | 1 | 1 | 3 | 0 |
| CAutoPickupBar | 0x0125A768 | 1 | 1 | 1 | 3 | 0 |
| CQuestInfoElement | 0x0125A2B4 | 1 | 3 | 1 | 4 | 0 |
| CQuestInfoElementTick | 0x0125A518 | 2 | 1 | 1 | 4 | 0 |
| CDrawAbilityButtonsPC | 0x0125A7D8 | 1 | 1 | 1 | 10 | 0 |
| CDrawMouseCursor | 0x0125A814 | 1 | 1 | 1 | 2 | 0 |
| CQuestInfoElementBar | 0x0125A444 | 2 | 1 | 1 | 4 | 0 |

The lengths were read in Fable.exe: a table ends before the next one that a constructor stores, or before the first word that is no address of a function. CEnginePrimitiveHandle stands here because the objects write its table beside their own.

## What changes

- **Shared headers.** 11 shared headers get a switch each, off by default; a row without the switch sees the same text as before, and the size checks keep their old line numbers:
  - fable_ime.h: `FABLE_RETAIL_CIME_EDITBOX`, three methods of CIME (Enable, SetEditBoxRegion, SetEditBox)
  - engine/CMovie.h: `FABLE_RETAIL_CMOVIE_FREETEXTURES`, FreeTextures, which Fable.exe expands in the destructor, and two static members
  - engine/NPlayerGui_CDrawBettingHUD.h: `FABLE_RETAIL_CDRAWBETTINGHUD_CTOR`, the constructor, declared
  - engine/NPlayerGui_CDrawLetterBoxBlackBars.h: `FABLE_RETAIL_DRAW_LETTERBOX_CTOR`, the constructor, declared
  - engine/NPlayerGui_CDrawProjectileTargetingCentre.h: `FABLE_RETAIL_DRAWPROJECTILECENTRE_CTOR`, the constructor, declared
  - engine/NPlayerGui_CDrawQuestInfo.h: `FABLE_RETAIL_CDRAWQUESTINFO_ELEMENT_CTOR and _TIMER_CTOR`, two constructors of the inner classes, declared
  - engine/NUISystem_CEditBox.h: `FABLE_RETAIL_CEDITBOX_ISANEDITBOXACTIVE`, the static member IsAnEditBoxActive
  - engine/NUISystem_CList.h: `FABLE_RETAIL_CLISTSTATE_STRUCT`, CListState as a struct, as in the PDBs
  - engine/NUISystem_CMouseCursor.h: `FABLE_RETAIL_CMOUSECURSOR_GPOSITION`, the static member GPosition
  - engine/NUISystem_CNavButton.h: `FABLE_RETAIL_CNAVBUTTON_COPY_CTOR`, the copy constructor, declared
  - engine/NUISystem_CRedefinerList.h: `FABLE_RETAIL_CREDEFINERLIST_OVERRIDES`, the four slots in which its table differs from CScrollableList's
- **Three new shared headers**, engine/NPlayerGui_CDrawScreenFade.h, NPlayerGui_CDrawWorldTime.h and NPlayerGui_CDrawMouseCursor.h: the classes of the PDB records (Ego_r.pdb, FableWin.pdb), of which no shared header existed. Destructor and copy constructor are the compiler's own in both PDBs and are not declared. For the build the new headers stood in a local commit that was never pushed and is dropped; they enter the repository as `add` lines of FILES.tsv, and pre-check and gate run on the plain branch.
- **Local classes go.** The constructors, destructors and methods that had their own copy of a UI or HUD class use the shared headers.
- **31 rows become Option S thin rows**: their file only includes another row's file.
  - 0x0053F120 (constructor of CScrollingViewport) of 0x0053E950 (its destructor). The object needs both: the table's deleting destructor calls the destructor, and with the destructor only declared the object of the constructor would hold a copy that calls a name without a home.
  - 0x0065431D (constructor of CStatBar) of 0x0064CC11 (constructor of its base CStatBase). Fable.exe keeps the argument in edx over the call, which VC7.1 does only when it sees the base constructor in the same file. HEAD had a second strong body for it.
  - 0x0052D770 (deleting destructor of CChangingStateComponent) of 0x0052CCF0 (its destructor), which Fable.exe has inside it. The destructor stays `inline`, so its object keeps the selection that it has at HEAD; one helper function in that file, marked as no part of the retail body, makes the compiler write it.
  - 0x00543B30 (thunk of CIconText) of 0x00542330 (its constructor), as the other thunks in C_UITABLES_2.
  - 22 thunks, small inline virtual functions and deleting destructors that carried a second text of a destructor or constructor of the kit as scaffolding. The kit writes the self line of that destructor or constructor, and two objects may not both define it. The compiler writes these 22 beside the class's tables, so they come from the file that stores the tables:

| Rows | File | Class |
|---|---|---|
| 0x0041C680 0x0041C690 0x0041C6A0 0x0041C6B0 0x0041C6C0 0x0041C6D0 0x0041C6E0 0x0041C6F0 | 0x0041AB40, destructor | CSprite |
| 0x0052D700 0x0052D710 | 0x0052CCF0, destructor | CChangingStateComponent |
| 0x00540D30 0x00540D40 0x00540D50 0x00540D60 | 0x005408F0, destructor | CEditBox |
| 0x0054DA50 0x0054DA60 | 0x0054C3A0, constructor | CFrontEndList |
| 0x00550C10 0x00550C20 | 0x00550230, destructor | CMesh |
| 0x00555120 0x00555130 0x00555140 | 0x005545D0, copy constructor | CMorphingSprite |

  - Five deleting destructors, slot 0 of the class's own first table. The rows had a local struct and stand-in names for the function and for the destructor it calls. The compiler writes the function beside the table, so each comes from a file that stores the table:

| Row | Table, slot 0 | Now | Before | File |
|---|---|---|---|---|
| 0x0041C760 | 0x0122F5D4 | `??_GCSprite@NUISystem@@UAEPAXI@Z` | `?ScalarDeletingDestructor@CSprite@@QAEPAXI@Z` | 0x0041AB40, destructor |
| 0x00540DD0 | 0x01246B8C | `??_GCEditBox@NUISystem@@UAEPAXI@Z` | `?CEditBox_scalar_deleting_destructor@@YIPAXPAUCEditBox@@HI@Z` | 0x005408F0, destructor |
| 0x00548550 | 0x0124881C | `??_GCMovie@NUISystem@@UAEPAXI@Z` | `?CMovie_scalar_deleting_destructor@@YIPAXPAUCMovie@@HI@Z` | 0x00548350, copy constructor |
| 0x00550C30 | 0x01249F9C | `??_GCMesh@NUISystem@@UAEPAXI@Z` | `?ScalarDeletingDestructor@CMesh@@QAEPAXI@Z` | 0x00550230, destructor |
| 0x0055C4A0 | 0x0124BFB4 | `??_GCHoverable@NUISystem@@UAEPAXI@Z` | `?CHoverable_scalar_deleting_destructor@@YIPAXPAUCHoverable@@HI@Z` | 0x0055BC30, destructor |

- **Names of functions.** Each stands in the slot of its class's table that the PDB class record gives this name; the raw PDB files hold every one of them (Ego_r, FableWin, Ego_d).

| Address | Now | Before |
|---|---|---|
| 0x0041A8D0 | `?Initialise@CSprite@NUISystem@@UAEXXZ` | a stand-in class, CSpriteInitialiseView; the callers used four more spellings |
| 0x005540F0 | `?Initialise@CMorphingSprite@NUISystem@@UAEXXZ` | the same name; its base call went to a made-up stream function, it is CSprite::Initialise |
| 0x0053FE50 | `?AddCharacter@CEditBox@NUISystem@@UAEXG@Z` | `?AddCharacter@CEditBox@@QAEXG@Z` |
| 0x00540120 | `?ProcessEvent@CEditBox@NUISystem@@UAEXW4EEvent@2@@Z` | the type was called EEventType |
| 0x005401B0 | `?SetActive@CEditBox@NUISystem@@UAEX_N@Z` | not virtual |
| 0x005402C0 | `?GetTextComponent@CEditBox@NUISystem@@UAEPAVCComponent@2@XZ` | not virtual |
| 0x0054C420 | `?ProcessEvent@CFrontEndList@NUISystem@@UAEXW4EEvent@2@@Z` | `?ProcessEvent@CFrontEndList@@QAEXH@Z` |
| 0x0055AEF0 | `?OnUnhovered@CClickable@NUISystem@@MAEXXZ` | a stand-in class, CClickable_Retail |
| 0x0064A515 | `??1CQuestInfoElementMiniGameBar@CDrawQuestInfo@NPlayerGui@@QAE@XZ` | the class stood outside CDrawQuestInfo, the destructor was virtual |
| 0x006463FF | `?Update@CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@UAE_NXZ` | the class stood outside CDrawQuestInfo; not virtual |
| 0x0064A450 | `??0CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@QAE@ABVCThingPhysical@@ABVCRGBColour@@JM@Z` | the class stood outside CDrawQuestInfo; the thing was a pointer |
| 0x00656B1B | `??0CQuestInfoElementBar@CDrawQuestInfo@NPlayerGui@@QAE@MMABVCRGBColour@@0JJM@Z` | the class stood outside CDrawQuestInfo |
| 0x0064CC11 | `??0CStatBase@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z` | the argument was a pointer |
| 0x00656C3C | `??0CQuestInfoElementTick@CDrawQuestInfo@NPlayerGui@@QAE@J_NM@Z` | the class stood outside CDrawQuestInfo |
| 0x00658020 | `?DrawExpressionButton@CDrawAbilityButtonsPC@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@AAV?$vector@JV?$allocator@J@std@@@std@@JJJM@Z` | public, not virtual, pointer arguments, a made-up class LongVector |

  The constructors 0x0064E8DC, 0x0064ED06, 0x00651904, 0x00651A7E, 0x006579B0 and 0x00658240 of six HUD classes had `(CPlayerGui *, void *)`; they get the PDB signature `(CPlayerGui &, std::vector<CDrawBase *> &)`. In 0x0053FE50 the PDB writes the wide character as `_W`; `G` in its place is the settled rule for wide characters.
- **Names of data.** 0x013B8AB0 is `?IsAnEditBoxActive@CEditBox@NUISystem@@2_NA` (was EditActive_013b8ab0) in 0x005401B0, which writes it. Open work: 0x00689DF0 (CInputProcessInventory::ProcessInput), which reads it, keeps the old name. That row has its own models of NUISystem::CManager, C2DVector and CKeyRedefiner, so engine/NUISystem_CEditBox.h does not go into it without moving it to the shared headers first; that is a name kit of its own. 0x013B8AD8 is `?GPosition@CMouseCursor@NUISystem@@1VC2DVector@@A`, the name that 0x0055C580 uses already; 0x0055C560 called it g_mousePositionX and the Y inside it (0x013B8ADC) g_mousePositionY. Both old names lose their last user. The Y is now GPosition + 4, so DATA_ADDEND.tsv holds that pair and step 7d proves it (old address + 0 = new address + 4). 0x013B8AD4 is `?GAlreadyHovered@CHoverable@NUISystem@@1V?$list@...` in 0x0055BC30 (see Open work). All are names of the PDBs.
- **Labels.** 0x0053FE50, 0x00542330 and 0x0055AEF0 get their namespace.

VT_GONE.tsv pairs each table name that leaves an object with the name that stands for the same address now. Both sides are the same address of Fable.exe, stored by the same instruction: in the UI classes the first base is CUIInterface (+0), the second CObserver (+4), the third CActionParam (+0x18).

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 96 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** vtgate2.py read each table of each object against Fable.exe, slot by slot, with the results above; vtown.py read the objects of the build again. slot0.py read the name of slot 0's home for all 69 tables: a deleting destructor of the class or its thunk, `__purecall`, or, in the HUD classes without a virtual destructor, a normal function under its own name.
- **Copies.** The pick-any functions that each object holds beside its own were compared with their homes in Fable.exe (usedcopies.py). No used copy differs from its home in any of the 96 objects.
- **Copies outside the kit (step 6b).** 96 objects read, 0 clashes. Two pairs stand in the list as they are at HEAD: the pick-any copy of 0x00428B10 (CCountedPointer<CComponent>::DeleteData) in the object of 0x0054A5D0, and that of 0x00547B90 (CMovie::FreeTextures) in the object of 0x005483C0. The homes are strong functions, before the kit and after it, under the same names; comdat_cmp.py finds the same size, bytes and relocations, only the selection differs. No row of the kit gains a further copy of either. No outside copy differs.
- **Selection change (step 7d).** 91 of 96 rows are unchanged. Five deleting destructors go from strong to pick-any: 0x0041C760 (CSprite), 0x00540DD0 (CEditBox), 0x00548550 (CMovie), 0x00550C30 (CMesh) and 0x0055C4A0 (CHoverable). They get their real names `??_G...`, and the compiler writes a deleting destructor beside the table, so the language makes it pick-any; no line in HOME_CHANGE.tsv is needed.
- **Tests.** 96 of 96 pass (logs/kit_tests.log). Four tests change: 0x0041A8D0, 0x0055AEF0 and 0x005401B0 lose the old names, and 0x005540F0 tests the call of the base class and the cleared index (the old one called a made-up stream function). The tests of the five deleting destructors are models on the host, as before; those of 0x00540DD0, 0x00548550 and 0x0055C4A0 name their model functions like the old stand-ins, which are not in any object of the program.
- **Rows that include the headers or a changed source (--headers).** 404 landed rows include one of the changed headers or source files. 16 of them see a different text after the preprocessor, and all 16 are rows of this kit. The step 4b of the gate, run alone, says the same: 374 rows outside the kit reach the headers, 0 differ.
- **Local models.** 0 new (local_models.py). The local copies of the UI and HUD classes in the rows go away.

**Names closed.** EXPECTED_MOVES.tsv has 76 moves. 73 names go to agree_pdb (61 from split_fixable, eight from agree_unverified, three from split_unknown, one from rtti_conflict) and one, an STLport list constructor at 0x00655B69, to agree_std. 0x013B8AB0 (CEditBox::IsAnEditBoxActive) goes from standin to split_fixable, because 0x00689DF0 still reads it under the old name (see Names of data). 0x013B8ADC loses its own name, since it is the second float of 0x013B8AD8 (CMouseCursor::GPosition).

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): seven names have another signature in a PDB. 0x0053FE50 `?AddCharacter@CEditBox@NUISystem@@UAEXG@Z` differs only by `G` for the PDB's `_W`, the settled rule for wide characters in this repository. The other six are the adjustor thunks `??_E...@@WBI@AEPAXI@Z` (0x0041C6F0, 0x0052D710, 0x00540D60, 0x0054DA60, 0x00550C20, 0x00555130): the PDBs hold the same thunk with the adjustor of their own layout (`WCA@`, 0x20); Fable.exe subtracts 0x18, and the name states the number that is subtracted.

**LEFT.tsv.** Empty.

**Rows outside the kit that hold one of these tables:** 0x00544B70 (CSpellContainerList); it is whole. 0x005424B0, 0x00543B40 and 0x00543C70 hold CIconText's tables whole since C_UITABLES_2. Searched by table address in reloc_bindings.tsv and in A's second run over all tables (2026-12-25).

**Open points of C_UITABLES_2 closed here:** slot 144 of CScrollBarOutside's first table (0x0124B54C) and of every other table that inherits it has the landed name `?OnUnhovered@CClickable@NUISystem@@MAEXXZ` now (0x0055AEF0); CIconText's constructor 0x00542330 and thunk 0x00543B30 write the whole tables; CSprite::Initialise 0x0041A8D0 has one spelling in all rows.

**Open work.** An open table: CObserver's own table 0x01246020 in the object of its constructor 0x0052D9E0 has one slot at HEAD, Fable.exe has eight; the kit does not cure it. The row and the deleting destructor 0x0052E2F0 have to change together: the object of 0x0052E2F0, which has the right table, also holds the constructor as a pick-any copy, and the constructor of 0x0052D9E0 is strong, so step 6b stops when only one of the two changes (both stand like that at HEAD). 0x0052E2F0 cannot change yet: the objects of 0x00532D90 (~CComponent) and 0x005954AD (~CFrontEndManager) hold used copies of it that expand the destructor of set<EEvent>, where Fable.exe calls 0x0052E1E0. Cures tried for 0x00532D90 0x0052E2F0 and for 0x005954AD 0x0052E2F0: inline_depth and auto_inline at the end of the file, FABLE_RETAIL_SPEECH_SET_DTOR26, a declared specialization of the set's destructor (internal compiler error), a function that uses the set before the copy is written, and for 0x00532D90 the constructor 0x005334A0 in the same file, as Ego_r.pdb has them in ui_component.obj; the copy stays wrong, or the row loses its own match. Both copies stand at HEAD and the kit does not touch them. Slot 1 of CHoverable's CObserver table 0x0124BF90 (rows 0x0055BA20, 0x0055BA80 and 0x0055BC30) holds the right function 0x0055B9D0 under its PDB name, `?ProcessEvent@CHoverable@NUISystem@@UAEXW4EEvent@2@@Z`; the landed row there still has a stand-in name, `?CHoverable_ProcessEvent@@YIXPAXHH@Z`. It gets the name in C_UITABLES_4, the next kit. OPEN_CALLERS.tsv lists the reader of 0x013B8AB0 that keeps the old name. The list 0x013B8AD4 has other names in 0x0053D970, 0x0055BB40, 0x0055BBF0 and 0x0121A6D0 (four spellings); it gets one name everywhere in a kit with all users. Three unused copies differ from their homes, as at HEAD: in 0x00544C10 CAction's constructor (0x0042BE50), and in 0x005541E0 `clear` and the destructor of map<unsigned long, unsigned long>'s tree (0x00430046, 0x004301F3). Nothing in the objects refers to them.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C d49d217372; stage sha 27388416a41ec53f5834a653bbe073e3014e0eee.

## Landing

- Queue subject: land: the class tables of the last UI and player HUD classes are whole
- Body: The tables of 37 classes of the menus and the HUD (sprite, movie, mesh, clickable and hoverable controls, edit box, stat bars, quest info elements and others) have every slot that Fable.exe has. 11 shared headers get an opt-in and three new ones are added. 26 functions and two data names get their right spelling. Every own function still equals Fable.exe.
