# C_UITABLES_1: the class tables of the menu entry, the front-end button and the UI text are whole

Account C link-first kit, 16 rows, from A's list of faulty class tables (GROUPS2.tsv, group UI). It holds every row whose object writes a table of NUISystem::CMenuEntry, NUISystem::CFrontEndButton or NUISystem::CText.

## What was wrong

A class table is written with the class. The shared headers of these three classes declared only the slots that some row calls, so the compiler filled the others with the function of the base class, and the table ended too early. Three rows had local classes with a few stand-in slots. No own function was wrong; the tables were.

| Class | Table | Slots before | Wrong before | Slots now | Wrong now |
|---|---|---|---|---|---|
| CMenuEntry (0x0053DFE0, 0x0053E4E0, 0x0053E8C0, 0x0053E8D0, 0x0053E8E0) | 0x0124662C | 150 | 22 | 157 | 0 |
| | 0x01246604 (CObserver, +4) | 8 | 1 | 8 | 0 |
| | 0x012465FC (CActionParam, +0x18) | 1 | 0 | 1 | 0 |
| CFrontEndButton (0x0054DED0, 0x0054E1A0, 0x0054E1B0, 0x0054E1C0) | 0x01249554 | 150 | 9 | 151 | 0 |
| | 0x01249530 (CObserver) | 8 | 1 | 8 | 0 |
| | 0x01249528 (CActionParam) | 1 | 0 | 1 | 0 |
| CFrontEndButton (0x0054E0B0, local class) | the same three | 4, 6, 4 | all | 151, 8, 1 | 0 |
| CText (0x00550010, 0x00550020) | 0x01249CCC | 151 | 8 | 151 | 0 |
| CText (0x0054F6E0, local class) | 0x01249CCC | 2 | 1 | 151 | 0 |
| CText (0x0054F5C0, local class) | 0x01249CCC, 0x01249CA4, 0x01249C9C | 1, 1, 1 | all | 151, 8, 1 | 0 |

"Wrong now" counts the state after the kit. Slots 23 and 88 of 0x01249CCC, `CText::GetSize` 0x0054FF30 and `CText::CanScroll` 0x0054ECB0, got their PDB names with C_R3PLAIN_1, which has landed; no VT_ACCEPT record is needed.

The lengths were read in Fable.exe: a table ends before the next one that a constructor stores. rtti-vtables-full.tsv has the same numbers.

## What changes

- **Three shared headers** get one switch each, off by default: `FABLE_RETAIL_CMENUENTRY_OVERRIDES` (engine/NUISystem_CMenuEntry.h), `FABLE_RETAIL_CFRONTENDBUTTON_OVERRIDES` (engine/NUISystem_CFrontEndButton.h) and `FABLE_RETAIL_CTEXT_OVERRIDES` (engine/CText.h). Each declares the slots in which the class's table differs from that of its base, with the address of each function in Fable.exe. The names are those of Ego_r.pdb and FableWin.pdb. Layouts do not change. The size checks of the headers keep their old line numbers (`FABLE_STATIC_ASSERT_AT`), so rows without the switch see the same text as before.
- **0x0053DFE0, 0x0053E4E0 and 0x0054DED0** (a constructor and two destructors) get the switch.
- **The six thunks and the two deleting destructors** 0x0053E8C0, 0x0053E8D0, 0x0053E8E0, 0x0054E1A0, 0x0054E1B0, 0x0054E1C0, 0x00550010, 0x00550020 defined the class's constructor or destructor a second time, as a strong function, only so that the compiler writes the tables. Now that the real functions carry the same names, two strong definitions would clash in the link. These rows now hold the landed MakeOne form: the constructor is forced inline, MakeOne in an anonymous namespace constructs one object, and the destructor is only declared. In the three CFrontEndButton rows the constructor of `_List_base<CActionParam*>` is specialized with its shared text in the size state, so that its copy equals 0x0042AB01.
- **0x0054E0B0, 0x0054F5C0 and 0x0054F6E0** lose their local copies of the class and use the shared headers. Before, each had its own names for the bases, so three names stood for the same table; now each table has the one name the RTTI and the PDBs give it.
- **0x0054FF70 and 0x0054FF80** get their names: `CText::MakeUnavailable` (FableWin.pdb) and `CText::MakeUnavailableDynamically` (both PDBs), slots 92 and 93 of 0x01249CCC. They were `CClass_0054ff70::vfunc_92` and `CClass_0054ff80::vfunc_93`.

VT_GONE.tsv pairs the six old table names of 0x0054E0B0 and 0x0054F5C0 with the names that stand for the same addresses now. Both sides are the same address of Fable.exe, stored by the same constructor at the same place in the object: ComponentInterface = CUIInterface (+0), DrawableInterface and Observer_Retail = CObserver (+4), DraggableInterface and EventSinkInterface = CActionParam (+0x18).

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 16 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** vtgate2.py read each table of each object against Fable.exe, slot by slot, with the results above.
- **Copies.** COPIES
  Cured in this kit, the row's own bytes unchanged:
  - 0x0054E0B0: ~CCountedPointer<CAction> (0x00429B72), list<CActionParam*> clear (0x0042A141), constructor (0x0042AB01) and destructor (0x0042AB1C), which are size-shaped in Fable.exe: `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY`, and `#pragma optimize("s", on)` at the end of the file. VC7.1 compiles the template members of a file with the state at its end; the row's own function keeps /O2.
  - 0x0054DED0: the same three functions of the pointer and the list, by existing declare-only switches (`..._RELEASEDATA_DECL_ONLY`, `FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY`, `FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL`): the row calls the homes, as Fable.exe does.
  - 0x0054F6E0: CCountedPointer<CFontBank>::ReleaseData (0x004057A0, speed-shaped) by `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA`, and Reset (0x0041947A, size-shaped) by a specialization with the shared text.
  - 0x0053E4E0: the clear functions of list<CActionParam*> (0x0042A141) and list<long> (0x0042A168) and ~_List_base<long> (0x0042AB73), by specializations with the shared texts in the size state.
  - The thunk and deleting-destructor rows: the short copies of ~CFrontEndButton and ~CText are gone.
  Two copies that differ are left, both in 0x0053E4E0 and both as at HEAD: ~_List_base<CActionParam*> (62 bytes, home 0x0042AB1C 23) is reached only through this object's copy of the deleting destructor of list<CActionParam*>, which nothing in the object calls; ~CCountedPointer<CAction> (53 bytes, home 0x00429B72 5) is used by nothing. They do what their homes do. Open work.
  Cures tried for 0x0053E4E0 0x0042AB1C: the declare-only switch and a declared specialization change the registers of the row's own function (418 and 558 bytes against 606); the size-shaped specialization keeps it, but then the copy of ~list<CActionParam*>, or with a specialization of that too the copy of its deleting destructor (0x0053E860, 82 against 30 bytes), differs instead.
  Cures tried for 0x0053E4E0 0x00429B72: `..._RELEASEDATA_DECL_ONLY` and `..._DTOR_DECL_ONLY` each change the row's own function (823 against 606 bytes).
- **Copies outside the kit (step 6b).** OUTSIDE
- **Selection change (step 7d).** SELX
- **Tests.** TESTX
- **Rows that include the headers or a changed source (--headers).** INCL
- **Local models.** LOCALS

**Names closed.** EXPECTED_8: two stand-in names go to agree_pdb, and the six tables of CFrontEndButton and CText from split_fixable to agree_pdb.tsv: 8: two stand-in names go to agree_pdb, and the six tables of CFrontEndButton and CText from split_fixable to agree_pdb.

**LEFT.tsv.** Empty.

**Open work.** The other class tables of the UI follow in C_UITABLES_2.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the class tables of the menu entry, the front-end button and the UI text are whole
- Body: CMenuEntry's table has 157 slots, CFrontEndButton's and CText's 151, each slot with the function Fable.exe has there. Three shared headers get an opt-in that declares the overrides; three rows lose their local classes; two functions of CText get their PDB names. Every own function still equals Fable.exe.
