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
- **The six thunks and the two deleting destructors** 0x0053E8C0, 0x0053E8D0, 0x0053E8E0 (unit 0x0053DFE0), 0x0054E1A0, 0x0054E1B0, 0x0054E1C0 (unit 0x0054E0B0), 0x00550010 and 0x00550020 (unit 0x0054F6E0) become Option S thin rows: the first six of the file of the class's constructor, the two of CText of the file of its destructor, whose object has no copy of a constructor that is strong elsewhere. Each of them defined the constructor or the destructor a second time, as a strong function, only so that the compiler writes the tables. Now that the real functions carry the same names, the link would find two definitions. The compiler writes these functions beside the class's tables, and constructor and destructor both store them. 0x0054E1C0 keeps its /Gr flag.
- **0x0054E0B0, 0x0054F5C0 and 0x0054F6E0** lose their local copies of the class and use the shared headers. Before, each had its own names for the bases, so three names stood for the same table; now each table has the one name the RTTI and the PDBs give it.
- **0x0054FF70 and 0x0054FF80** get their names: `CText::MakeUnavailable` (FableWin.pdb) and `CText::MakeUnavailableDynamically` (both PDBs), slots 92 and 93 of 0x01249CCC. They were `CClass_0054ff70::vfunc_92` and `CClass_0054ff80::vfunc_93`.

VT_GONE.tsv pairs the six old table names of 0x0054E0B0 and 0x0054F5C0 with the names that stand for the same addresses now. Both sides are the same address of Fable.exe, stored by the same constructor at the same place in the object: ComponentInterface = CUIInterface (+0), DrawableInterface and Observer_Retail = CObserver (+4), DraggableInterface and EventSinkInterface = CActionParam (+0x18).

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 16 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** vtgate2.py read each table of each object against Fable.exe, slot by slot, with the results above.
- **Copies.** The pick-any functions that each object holds beside its own were compared with their homes in Fable.exe (pk_all.py). All that are used and known are equal, except the one named below.
  Cured in this kit, the row's own bytes unchanged:
  - 0x0054E0B0 (and its three thin rows): list<CActionParam*>'s constructor 0x0042AB01 is size-shaped in Fable.exe; it gets a specialization with the shared text in the size state. ~CCountedPointer<CAction> (0x00429B72), clear (0x0042A141) and ~_List_base (0x0042AB1C) are only declared, by the switches of the next line.
  - 0x0054DED0: ~CCountedPointer<CAction>, clear and ~_List_base, by existing declare-only switches (`..._RELEASEDATA_DECL_ONLY`, `FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY`, `FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL`): the row calls the homes, as Fable.exe does.
  - 0x0054F6E0: CCountedPointer<CFontBank>::ReleaseData (0x004057A0, speed-shaped) by `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA`, and Reset (0x0041947A, size-shaped) by a specialization with the shared text.
  - 0x0053E4E0: the clear functions of list<CActionParam*> (0x0042A141) and list<long> (0x0042A168) and ~_List_base<long> (0x0042AB73), by specializations with the shared texts in the size state.
  Two copies that differ are left, both in 0x0053E4E0 and both as at HEAD: ~_List_base<CActionParam*> (62 bytes, home 0x0042AB1C 23) is reached only through this object's copy of the deleting destructor of list<CActionParam*>, which nothing in the object calls; ~CCountedPointer<CAction> (53 bytes, home 0x00429B72 5) is used by nothing. They do what their homes do. Open work.
  Cures tried for 0x0053E4E0 0x0042AB1C: the declare-only switch and a declared specialization change the registers of the row's own function (418 and 558 bytes against 606); the size-shaped specialization keeps it, but then the copy of ~list<CActionParam*>, or with a specialization of that too the copy of its deleting destructor (0x0053E860, 82 against 30 bytes), differs instead.
  Cures tried for 0x0053E4E0 0x00429B72: `..._RELEASEDATA_DECL_ONLY` and `..._DTOR_DECL_ONLY` each change the row's own function (823 against 606 bytes).
- **Copies outside the kit (step 6b).** 0 landed objects outside the kit define one of the names given here, and 0 clashes inside it. Six second copies of a thunk or deleting destructor stand in objects of the kit (0x0053E4E0 those of CMenuEntry, 0x0054DED0 those of CFrontEndButton); each is identical to its home. The link of the kit's objects reports no symbol twice.
- **Selection change (step 7d).** 0 changed: all 16 rows were measured, and every home keeps the selection it has at HEAD. No HOME_CHANGE line is needed; the thunks and deleting destructors were pick-any before.
- **Tests.** 16 of 16 pass (logs/kit_tests.log). The tests of the thin rows model the behaviour; the object of the row is that of its unit.
- **Rows that include the headers or a changed source (--headers).** 198 landed rows include one of the three headers. 16 of them see a different text after the preprocessor, and these are the rows of this kit.
- **Local models.** 0 new. The local copies of the UI classes in 0x0054E0B0, 0x0054F5C0 and 0x0054F6E0 go away; 0x0054F6E0 keeps its small CFontManager (one declared method, no shared header), as at HEAD.

**Names closed.** EXPECTED_MOVES.tsv has 8 moves: two stand-in names go to agree_pdb, and the six tables of CFrontEndButton and CText from split_fixable to agree_pdb.

**LEFT.tsv.** Empty.

**Open work.** The other class tables of the UI follow in C_UITABLES_2.

**NONAME lines** (calls to a name without a home, in the objects of the 16 rows): none.

**Signature check** (pdb_sig_check.py): it reports the three adjustor thunks `??_ECMenuEntry`, `??_ECFrontEndButton` and `??_ECText` with `@@WBI@AEPAXI@Z` as names with another PDB signature. The PDBs hold the same thunk with the adjustor of their own layout (`WCA@`, 0x20); Fable.exe subtracts 0x18, and the name states the number that is subtracted. Not a fault.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C ff54c40358; stage sha 44d3ee54f41de8f4ba950630125620a802909ff8.

## Landing

- Queue subject: land: the class tables of the menu entry, the front-end button and the UI text are whole
- Body: CMenuEntry's table has 157 slots, CFrontEndButton's and CText's 151, each slot with the function Fable.exe has there. Three shared headers get an opt-in that declares the overrides; three rows lose their local classes; two functions of CText get their PDB names. Every own function still equals Fable.exe.
