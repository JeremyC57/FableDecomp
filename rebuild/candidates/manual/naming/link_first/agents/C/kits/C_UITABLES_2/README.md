# C_UITABLES_2: the class tables of 19 more UI classes are whole

Account C link-first kit, 101 rows, from A's list of faulty class tables (GROUPS2.tsv, group UI). For each of 19 classes of namespace NUISystem it holds every row whose object writes one of the class's tables, except two of CIconText (see Open work).

- CDynamicList: 0x00541350 0x005414A0 0x005415F0 0x00541850 0x00541860 0x00541870
- CIconText: 0x00542140 0x005424B0 0x00543A90 0x00543B40 0x00543C70
- CParticleEffect: 0x00543CF0 0x00544010 0x00544090 0x005440A0 0x005440B0
- CSpellContainer: 0x00545720 0x00545840 0x00545F00 0x00546080 0x00546090 0x005460A0
- CComponentContainer: 0x005460C0 0x005465B0 0x005465C0 0x005465D0
- CZoomingComponent: 0x00546660 0x00546690 0x005466B0 0x00546B00 0x00546C00 0x00546C10 0x00546C20
- CTextContainer: 0x00546D30 0x00546EE0 0x00546EF0 0x00546F00
- CScrollingComponent: 0x00546F40 0x00547160 0x00547240 0x00547250 0x00547260
- CSwappingStateComponent: 0x00547360 0x005474C0 0x00547600 0x00547980 0x00547990 0x00547AB0
- CListArrow: 0x0054C1D0 0x0054C250 0x0054C340 0x0054C350 0x0054C360
- CFrontEndScreen: 0x0054E3D0 0x0054E450 0x0054E560 0x0054E570 0x0054E580
- CTable: 0x00550D50 0x005517E0 0x00553FD0 0x00553FE0 0x005540D0
- CScrollableList: 0x00555180 0x005551D0 0x00555390 0x005562D0 0x005562E0 0x005562F0
- CKeyRedefiner: 0x00558540 0x00558660 0x00558B10 0x00558B20 0x00558B30
- CDraggableInto: 0x00558EC0 0x00558FD0 0x00559020 0x00559030 0x00559040
- CScrollBarOutside: 0x00559360 0x00559520 0x005595A0 0x005595B0 0x005595C0
- CScrollBar: 0x00559830 0x00559A10 0x0055A380 0x0055A390 0x0055A3A0
- CDraggable: 0x0055A9C0 0x0055AA20 0x0055ABA0 0x0055AC50 0x0055AC60 0x0055AC70
- CMouseCursor: 0x0055C510 0x0055C600 0x0055C650 0x0055C8B0 0x0055C8C0 0x0055C8D0

## What was wrong

A class table is written with the class. The shared headers of these classes declared only the slots that some row calls, and many rows had a local class with one or a few stand-in slots. So the compiler wrote tables that end too early or hold the function of the base class. No own function was wrong; the tables were.

"Before" and "now" give the smallest and the largest number over the rows that write the table. "Wrong" counts the slots whose function is not the one that Fable.exe has there. A table that is too short has more missing slots than the column "wrong" shows. "Now" counts the state after the kit.

| Class | Table | Rows | Slots before | Wrong before | Slots now | Wrong now |
|---|---|---|---|---|---|---|
| CDynamicList | 0x01246E18 | 5 | 1 | 0 to 1 | 1 | 0 |
| CDynamicList | 0x01246E20 | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CDynamicList | 0x01246E44 | 5 | 1 to 142 | 0 to 4 | 150 | 0 |
| CIconText | 0x012470A0 | 3 | 1 | 0 | 1 | 0 |
| CIconText | 0x012470A8 | 3 | 1 to 8 | 0 | 8 | 0 |
| CIconText | 0x012470CC | 3 | 2 to 152 | 1 to 3 | 152 | 0 |
| CParticleEffect | 0x01247330 | 5 | 1 | 0 to 1 | 1 | 0 |
| CParticleEffect | 0x01247338 | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CParticleEffect | 0x0124735C | 5 | 1 to 142 | 0 to 4 | 142 | 0 |
| CSpellContainer | 0x0124786C | 5 | 1 to 142 | 0 to 109 | 149 | 0 |
| CSpellContainer | 0x01247840 | 5 | 1 | 0 to 1 | 1 | 0 |
| CSpellContainer | 0x01247848 | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CComponentContainer | 0x01247AC4 | 4 | 1 | 0 | 1 | 0 |
| CComponentContainer | 0x01247ACC | 4 | 1 to 8 | 0 | 8 | 0 |
| CComponentContainer | 0x01247AF4 | 4 | 1 to 144 | 0 to 1 | 144 | 0 |
| CZoomingComponent | 0x01247D98 | 5 | 1 | 0 to 1 | 1 | 0 |
| CZoomingComponent | 0x01247DA0 | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CZoomingComponent | 0x01247DC4 | 5 | 1 to 142 | 0 to 3 | 147 | 0 |
| CTextContainer | 0x01248064 | 4 | 1 to 142 | 0 to 2 | 142 | 0 |
| CTextContainer | 0x01248034 | 4 | 1 | 0 to 1 | 1 | 0 |
| CTextContainer | 0x0124803C | 4 | 1 to 8 | 0 to 1 | 8 | 0 |
| CScrollingComponent | 0x012482A0 | 4 | 1 | 0 | 1 | 0 |
| CScrollingComponent | 0x012482A8 | 4 | 1 to 8 | 0 | 8 | 0 |
| CScrollingComponent | 0x012482CC | 4 | 1 to 142 | 0 to 4 | 142 | 0 |
| CSwappingStateComponent | 0x0124857C | 5 | 1 | 0 to 1 | 1 | 0 |
| CSwappingStateComponent | 0x01248584 | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CSwappingStateComponent | 0x012485AC | 5 | 1 to 142 | 0 to 2 | 143 | 0 |
| CListArrow | 0x01248F64 | 4 | 1 | 0 | 1 | 0 |
| CListArrow | 0x01248F6C | 4 | 1 to 8 | 0 | 8 | 0 |
| CListArrow | 0x01248F94 | 4 | 1 to 149 | 0 to 3 | 151 | 0 |
| CFrontEndScreen | 0x012497B4 | 5 | 1 | 0 | 1 | 0 |
| CFrontEndScreen | 0x012497BC | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CFrontEndScreen | 0x012497E4 | 5 | 1 to 142 | 0 to 2 | 143 | 0 |
| CTable | 0x0124A1F4 | 5 | 1 | 0 to 1 | 1 | 0 |
| CTable | 0x0124A1FC | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CTable | 0x0124A224 | 5 | 1 to 142 | 0 to 3 | 145 | 0 |
| CScrollableList | 0x0124A708 | 6 | 1 to 8 | 0 to 1 | 8 | 0 |
| CScrollableList | 0x0124A700 | 6 | 1 | 0 to 1 | 1 | 0 |
| CScrollableList | 0x0124A72C | 6 | 1 to 142 | 0 to 4 | 142 | 0 |
| CKeyRedefiner | 0x0124AD90 | 5 | 1 | 0 | 1 | 0 |
| CKeyRedefiner | 0x0124AD98 | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CKeyRedefiner | 0x0124ADBC | 5 | 1 to 151 | 0 to 6 | 151 | 0 |
| CDraggableInto | 0x0124B2A8 | 5 | 1 | 0 | 1 | 0 |
| CDraggableInto | 0x0124B2B0 | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CDraggableInto | 0x0124B2D4 | 5 | 1 to 146 | 0 to 3 | 146 | 0 |
| CScrollBarOutside | 0x0124B54C | 5 | 1 to 150 | 0 to 2 | 153 | 0 |
| CScrollBarOutside | 0x0124B520 | 5 | 1 | 0 to 1 | 1 | 0 |
| CScrollBarOutside | 0x0124B528 | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CScrollBar | 0x0124B7E4 | 5 | 1 to 160 | 0 to 5 | 160 | 0 |
| CScrollBar | 0x0124B7B4 | 5 | 1 | 0 to 1 | 1 | 0 |
| CScrollBar | 0x0124B7BC | 5 | 1 to 8 | 0 to 1 | 8 | 0 |
| CDraggable | 0x0124BA94 | 6 | 1 to 154 | 0 to 134 | 154 | 0 |
| CDraggable | 0x0124BA68 | 6 | 1 to 4 | 0 to 4 | 1 | 0 |
| CDraggable | 0x0124BA70 | 6 | 1 to 8 | 0 to 6 | 8 | 0 |
| CMouseCursor | 0x0124C208 | 5 | 1 | 1 | 8 | 0 |
| CMouseCursor | 0x0124C22C | 5 | 2 | 2 | 152 | 0 |
| CMouseCursor | 0x0124C200 | 5 | 1 | 1 | 1 | 0 |

The lengths were read in Fable.exe: a table ends before the next one that a constructor stores. rtti-vtables-full.tsv has the same numbers.

## What changes

- **17 shared headers** of the classes get one switch each, `FABLE_RETAIL_<CLASS>_OVERRIDES`, off by default. It declares the slots in which the class's table differs from that of its base, with the address of each function in Fable.exe. The names are those of Ego_r.pdb and FableWin.pdb. Layouts do not change. The size checks keep their old line numbers (`FABLE_STATIC_ASSERT_AT`), so rows without the switch see the same text as before. CDraggable and CKeyRedefiner needed no header edit.
- **One new shared header**, engine/NUISystem_CountedPointerSizeBodies.h: ReleaseData and the destructor of CCountedPointer<CAction> in the size state, off by default. Fable.exe has both size-shaped (0x00429160, 0x00429B72), while the UI code that expands them is speed-shaped. The text is that of engine/CTCInventoryQuests.h, and a file that has that header's switch gets nothing from this one. For CComponent the rows use the switch that engine/CCountedPointer.h already has. For the build the new header stood in a local commit that was never pushed and is dropped; it enters the repository as an `add` line of FILES.tsv, and pre-check and gate run on the plain branch.
- **Local classes go.** Constructors, destructors and methods that had their own copy of the class use the shared headers.
- **63 rows become Option S thin rows** (thunks, deleting destructors, and seven destructors): their file only includes the file of the class's constructor (two of CIconText: that of its destructor).
  - of 0x005415F0 (CDynamicList): 0x00541350 0x00541850 0x00541860 0x00541870
  - of 0x005424B0 (CIconText): 0x00543B40 0x00543C70
  - of 0x00544010 (CParticleEffect): 0x00543CF0 0x00544090 0x005440A0 0x005440B0
  - of 0x00545720 (CSpellContainer): 0x00546080 0x00546090 0x005460A0
  - of 0x005460C0 (CComponentContainer): 0x005465B0 0x005465C0 0x005465D0
  - of 0x00546B00 (CZoomingComponent): 0x00546660 0x00546C00 0x00546C10 0x00546C20
  - of 0x00546D30 (CTextContainer): 0x00546EE0 0x00546EF0 0x00546F00
  - of 0x00546F40 (CScrollingComponent): 0x00547240 0x00547250 0x00547260
  - of 0x00547600 (CSwappingStateComponent): 0x005474C0 0x00547980 0x00547990 0x00547AB0
  - of 0x0054C1D0 (CListArrow): 0x0054C340 0x0054C350 0x0054C360
  - of 0x0054E3D0 (CFrontEndScreen): 0x0054E560 0x0054E570 0x0054E580
  - of 0x005517E0 (CTable): 0x00553FD0 0x00553FE0 0x005540D0
  - of 0x00555180 (CScrollableList): 0x005562D0 0x005562E0 0x005562F0
  - of 0x00558540 (CKeyRedefiner): 0x00558660 0x00558B10 0x00558B20 0x00558B30
  - of 0x00558EC0 (CDraggableInto): 0x00558FD0 0x00559020 0x00559030 0x00559040
  - of 0x00559360 (CScrollBarOutside): 0x005595A0 0x005595B0 0x005595C0
  - of 0x00559830 (CScrollBar): 0x0055A380 0x0055A390 0x0055A3A0
  - of 0x0055A9C0 (CDraggable): 0x0055AC50 0x0055AC60 0x0055AC70
  - of 0x0055C650 (CMouseCursor): 0x0055C510 0x0055C8B0 0x0055C8C0 0x0055C8D0
  Each thunk and deleting destructor defined the constructor or destructor a second time, as a strong function, only so that the compiler writes the tables; now that the real functions carry the same names, the link would find two definitions. The compiler writes these functions beside the tables, and constructor and destructor store them. Where Fable.exe expands the destructor in the deleting destructor, constructor and destructor stand in one file, and the destructor's row is thin too.
- **Names.** Ten methods get the names of the PDBs: CDynamicList::InsertChild 0x005414A0, CIconText::SetValue 0x00542140 and MakeUnavailableDynamically 0x00543A90, CSpellContainer::AddChildDynamically 0x00545F00, CZoomingComponent::Initialise 0x00546690 and Pan 0x005466B0, CScrollingComponent::Initialise 0x00547160, CSwappingStateComponent::Initialise 0x00547360, CListArrow::Initialise 0x0054C250 (was ChangeCameraAngle), CMouseCursor::GetSize 0x0055C600 (was GetScaledSize). Each stands in the slot of its class's table that the PDB class record gives this name. The five deleting destructors 0x005460A0, 0x0054E580, 0x005562F0, 0x005595C0 and 0x0055AC70 lose their free stand-ins and get `??_G` of their class: slot 0 of the class's table (RTTI), calling the class's destructor. Their tests are written new, because the old ones tested the stand-in.

VT_GONE.tsv pairs each table name that leaves an object with the name that stands for the same address now. Both sides are the same address of Fable.exe, stored by the same instruction: the first base is CUIInterface (+0), the second CObserver (+4), the third CActionParam (+0x18).

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 101 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** vtgate2.py read each table of each object against Fable.exe, slot by slot, with the results above.
- **Copies.** The pick-any functions that each object holds beside its own were compared with their homes in Fable.exe (pk_all.py). No used copy differs any more, and no unused one. Many differed at HEAD; the row's own bytes are unchanged by the cures:
  - ReleaseData and the destructor of CCountedPointer<CAction> (0x00429160, 0x00429B72) and of CCountedPointer<CComponent>: size-shaped by the two switches named above, or only declared by existing switches of engine/CCountedPointer.h.
  - List functions (0x00545720, 0x00545840, 0x00558540): only declared, by the existing switches `FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY` and `FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL`.
  - 0x005424B0: CCountedPointer<CFontBank>::ReleaseData (0x004057A0) by `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA`, and Reset (0x0041947A, size-shaped) by a specialization with the shared text.
  - 0x00545F00: _Rb_global::_M_increment (0x004292C0) only declared (`FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27`); the map iterator's operator++ (0x00429CFB, size-shaped) by a specialization with the shared text.
  - 0x00555390: CDeletion's two constructors (0x0042BED4, 0x0042CD84) get their shared texts in the size state, and the list<CComponent*> templates (0x0042ABCA and eight more) the size state at the end of the file.
- **Copies outside the kit (step 6b).** No outside copy stands in the list of step 6b, and there is no clash. The objects of 0x005424B0, 0x00543B40 and 0x00543C70 hold a pick-any copy of ~CEnginePrimitiveHandle beside the strong home 0x0041C4A0, as at HEAD; the copy equals the home, and C_PRIMHANDLE_1 makes the home pick-any.
- **Selection change (step 7d).** 96 of 101 rows are unchanged. Five deleting destructors go from strong to pick-any: 0x005460A0 (CSpellContainer), 0x0054E580 (CFrontEndScreen), 0x005562F0 (CScrollableList), 0x005595C0 (CScrollBarOutside) and 0x0055AC70 (CDraggable). They get their real names `??_G...`, and the compiler writes a deleting destructor beside the table, so the language makes it pick-any; no line in HOME_CHANGE.tsv is needed.
- **Tests.** 101 of 101 pass (logs/kit_tests.log). The tests of the thin rows model the behaviour; the object of the row is that of its unit.
- **Rows that include the headers or a changed source (--headers).** 314 landed rows include one of the changed headers or source files. 95 of them see a different text after the preprocessor, and all 95 are rows of this kit. The gate's own step 4b, run alone, says the same: 257 rows outside the kit reach the headers, 0 differ.
- **Local models.** 0 new (local_models.py). The local copies of the UI classes in the rows go away.

**Names closed.** EXPECTED_MOVES.tsv has 67 moves. 65 names go to agree_pdb (52 from split_fixable, most of them class tables) and one, an STLport function at 0x00535B10, to agree_std. 0x0041A8D0 (CSprite::Initialise) goes from split_unknown to split_fixable, because 0x0054C250 now binds the PDB's name; see Open work.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): it reports only the 19 adjustor thunks `??_E...@@WBI@AEPAXI@Z` as names with another PDB signature. The PDBs hold the same thunk with the adjustor of their own layout (`WCA@`, 0x20); Fable.exe subtracts 0x18, and the name states the number that is subtracted. Not a fault.

**LEFT.tsv.** Empty.

**Rows outside the kit that hold one of these tables:** only 0x00542330 and 0x00543B30 (CIconText, see Open work). Searched by table name in the symbols of all 51,928 landed objects and by table address in reloc_bindings.tsv.

**Open work.** Slot 144 of CScrollBarOutside's first table (rows 0x00559360 and 0x00559520) holds the right function 0x0055AEF0 under its PDB name, `?OnUnhovered@CClickable@NUISystem@@MAEXXZ`; the landed row there still stands under a stand-in class, CClickable_Retail. It gets the name in C_UITABLES_3, with CClickable's tables. CSprite::Initialise 0x0041A8D0 has five spellings in landed rows; 0x0054C250 uses the PDB's now, the home and the other callers follow in C_UITABLES_3 with CSprite's tables. The constructor of CIconText 0x00542330 and its thunk 0x00543B30 keep their local classes and their short tables. With the whole class their object needs a copy of ~CEnginePrimitiveHandle, which is a strong function at 0x0041C4A0 today; step 6b stops that. C_PRIMHANDLE_1, the next kit, makes 0x0041C4A0 pick-any (A's MAY list has it), and the two rows follow in the next UI table kit. 0x013B8AC8 is called g_pSelectedKeyRedefiner in the landed tree; Ego_r.pdb has CKeyRedefiner::PActiveRedefiner as a private static. The name changes in a kit of its own with all users. The other class tables of the UI follow in C_UITABLES_3.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 41abb84c80; stage sha f51b0cf9b58acde75ba863b18434b3d0ed49cc47.

## Landing

- Queue subject: land: the class tables of 19 more UI classes are whole
- Body: The tables of 19 NUISystem classes (dynamic list, icon text, spell container, scroll bars, table, key redefiner, mouse cursor and others) have every slot that Fable.exe has. 17 shared headers get an opt-in that declares the overrides, one new header holds two size-shaped pointer bodies. Ten methods and five deleting destructors get their real names. Every own function still equals Fable.exe.
