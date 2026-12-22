# NE3_FIX_1: two item-levitation virtuals, one __find_if, three deleting destructors and the multimap transfer take their proven names

14 rows, 9 tracker moves: 1 split_fixable -> agree_pdb, 2 agree_unverified -> agree_pdb, 1 split_unknown -> agree_pdb, 2 standin -> agree_pdb, 1 agree_descriptive -> agree_pdb, 2 standin -> agree_std (1 descriptive line deleted, 0 added, 0 placement lines).

**Problem.** Seven landed rows carried a near miss: TransferMap for the multimap transfer, a non-virtual spelling, a caller-binding name, find_if for its tag overload, and a hand-written ScalarDeletingDestructor.

**Names.** From the reviewed research list NR3 (link_first/agents/NR/NR3).
- CTCCreatureItemLevitationBase::DropItems 0x007F8390 is virtual in both PDBs (UAE) and sits in slot 29 of the class tables 0x0124156C and 0x012415F4.
- CTCCreatureItemLevitationNymph::LeafUpdate 0x007F84C0 is slot 31 of 0x012415F4, protected virtual in both PDBs. Its descriptive line (UpdateLevitationTarget) is deleted.
- 0x00946D40 is std::__find_if with the input_iterator_tag parameter: `ret 0Ch` with the predicate used in its own argument slot; a separate find_if would pass the tag from its own frame.
- 0x009EFFF0 is the compiler-generated scalar deleting destructor of CConsoleCommand<CConsole>, slot 0 of the RTTI class table 0x0129C4E0. It now calls ~CConsoleCommandBase 0x00414F90 by its real name.
- 0x006BBEE0 is the same function of CConsoleCommand<CGameTimeManager>: its only data reference in retail is slot 0 of the RTTI class table 0x0125D668 (.?AV?$CConsoleCommand@VCGameTimeManager@@@@), and FableWin.pdb has the name (one PDB). It shared its made-up self name with 0x009EFFF0, so it is respelt with it. The CGameTimeManager constructor 0x006BBC30 stores that class table and emits the copies with it. Its local models of the console classes had an extra destructor declaration and only one slot per table; they are gone, the unit uses the shared CConsoleCommandBase.h (504 bytes, unchanged; logs/006bbc30_object.log). Its three class tables and the deleting destructors of CConsoleCommand<CGameTimeManager>, CConsoleCommandBase and CConsoleInputBase now equal retail's, HEAD's did not. Of the callers of ~CConsoleCommandBase only 0x00415050 still binds an own spelling.
- 0x00415050 is the same function of CConsoleClasslessCommand, slot 0 of the RTTI class table 0x0122E65C; FableWin.pdb and Ego_d.pdb have the name. It bound ~CConsoleCommandBase as `Dtor`.
- 0x00414F90 ~CConsoleCommandBase keeps its name. Its body is inline in the class (the deleting destructor 0x00414FC0 expands it, the three above call the copy), so the three rows emit pick-any copies of it
  and this row now does too, instead of a strong definition. Both destructors are written with an empty body in CConsoleCommandBase.h, as retail's two vptr stores show.
- 0x00414FC0, the deleting destructor of CConsoleCommandBase itself, keeps its name and bytes. HEAD defined ~CConsoleCommandBase in it as a strong function, which would clash with the pick-any copies above; it now
  uses the shared header like the others.
- 0x00413C50 and 0x00419D90 (landed console set-up functions, own names and bytes unchanged) emitted a wrong copy of the deleting destructor 0x00415050: it called ~CConsoleClasslessCommand or ~CConsoleInputBase,
  which retail does not have out of line. Their local models now have retail's destructors and slot lists; each object loses its undefined references to those destructors.
- Outside the kit 0x00946D80 moves from standin to agree_std: it is the real std::find_if, and its name was taken by 0x00946D40 until now (EXPECTED_MOVES.tsv).
- 0x009ED190 CConsole::Initialise emits its own copy of that destructor for the class table it stores. Its local template declared `virtual ~CConsoleCommand();`, so the copy called a destructor retail does not have. The declaration is dropped (the destructor is implicit) and the copy equals retail's. Whole object compared, old against new: 52 of 53 defined symbols identical, among them Initialise itself (2,266 bytes) and all four class tables with the same slots; the 53rd is the corrected copy (logs/009ed190_object.log).
- 0x00463334 is CPersistContext::TransferMultiMap<long, CCharString> (both PDBs): its only caller 0x0046329E passes CSoundThemeDef::AtmosGroupMap, a multimap. That row is edited as the caller.

**Edit.** CConsoleCommandBase.h gets three opt-ins, no layout change: FABLE_RETAIL_CCONSOLECOMMANDBASE_INLINE_DTOR (the inline destructor and the class's own functions of slots 2, 3 and 4),
FABLE_RETAIL_CCONSOLECOMMAND (the class template CConsoleCommand<T>; it had stood word for word in several rows) and FABLE_RETAIL_CCONSOLECOMMAND_CTORS (the constructors, as both PDBs spell them, and CConsole only declared,
for a unit that brings its own CConsole). The six landed rows that include the header give the same objects with the old and the new text.
- 0x00414F90, 0x00414FC0, 0x006BBEE0, 0x009EFFF0 and 0x006BBC30 use the one definition. 0x00413C50 and 0x00419D90 have no CConsoleCommand<T> (they build variables and classless commands).
- 0x009ED190 CConsole::Initialise keeps the local template it has at HEAD: it is one piece with that row's own vector (with an out-of-line _M_insert_overflow), map and list models and with CConsoleVariable, and the
  2,266-byte function builds commands through three constructor forms. Moving it means moving all of these models, which this name kit does not do.
- 0x0046329E takes std::multimap from stlport/fable_map.h (no local container declarations; 150 bytes, unchanged).

**Class tables (gate step 6 beforehand).** vtgate2 on every object that defines a `??_7` symbol: 0x00414F90, 0x00414FC0, 0x006BBEE0, 0x009EFFF0 and 0x006BBC30 read GATE2 OK; 0x009ED190 has the verdict of its HEAD object.
NOHOME_BOOK.tsv: the new deleting-destructor rows 0x00415050, 0x006BBEE0 and 0x009EFFF0 store the CConsoleCommandBase class table 0x0122E638, so their leaves reach `??_GCConsoleCommandBase`. Its retail
body is the landed row 0x00414FC0, which already has this name in its Leaf line; the copy grades EQ there and is booked at that address.

0x00413C50, 0x00415050 and 0x00419D90 have a VT_ACCEPT.tsv line each: all their slots read OK (in 0x00413C50 and 0x00419D90 HEAD's did not), and the two extra lines are the wide string "userst.ini" that follows the six slots of 0x0122E65C in retail (logs/vt_<address>.expected).

**Tests.** Unchanged: they link nothing of the row.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00413C50 | caller | `?InitialiseConsoleVariables@@YIXXZ` | caller, see Names |
| 0x00414F90 | name unchanged | `??1CConsoleCommandBase@@UAE@XZ` | pick-any form of the same bytes, see Names |
| 0x00414FC0 | name unchanged | `??_GCConsoleCommandBase@@UAEPAXI@Z` | strong copy of the destructor removed, see Names |
| 0x00415050 | proven | `??_GCConsoleClasslessCommand@@UAEPAXI@Z` | slot 0 of the RTTI class table 0x0122E65C; FableWin.pdb and Ego_d.pdb |
| 0x00419D90 | caller | `?Initialise@NGlobalConsole@@YIXXZ` | caller, see Names |
| 0x0046329E | caller | `?Transfer@CSoundThemeDef@@UAEXAAVCPersistContext@@@Z` | caller, see Names |
| 0x00463334 | proven | `??$TransferMultiMap@JVCCharString@@@CPersistContext@@QAEXPBDAAV?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABJ@Z` | landed CSoundThemeDef::Transfer 0x0046329e calls it for AtmosGroupMap, a multimap<CCharString,long> in Ego_r.pdb; ret 0xc = three arguments |
| 0x006BBC30 | caller | `??0CGameTimeManager@@QAE@AAVCMainGameComponent@@AAVCWorld@@@Z` | caller, see Names |
| 0x006BBEE0 | proven | `??_G?$CConsoleCommand@VCGameTimeManager@@@@UAEPAXI@Z` | slot 0 of the RTTI table 0x0125D668 (CConsoleCommand<CGameTimeManager>); calls ~CConsoleCommandBase 0x00414F90 |
| 0x007F8390 | proven | `?DropItems@CTCCreatureItemLevitationBase@@UAEXXZ` | virtual: class tables 0x0124156c and 0x012415f4 slot 29; both PDB tables agree (landed spelling is QAE) |
| 0x007F84C0 | proven (the list said descriptive; both PDB tables and the slot agree) | `?LeafUpdate@CTCCreatureItemLevitationNymph@@MAEXXZ` | class table 0x012415f4 slot 31; Ego_r.pdb and FableWin.pdb tables of the class agree |
| 0x00946D40 | proven | `??$__find_if@U?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@VCIsCandleNeedingChanging@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@0@U10@0VCIsCandleNeedingChanging@@ABUinput_iterator_tag@0@@Z` | the loop with the predicate used in place and edx unused: STLport __find_if(first, last, pred, const input_iterator_tag&); the tag reference is the only register argument, so ret stays 0Ch |
| 0x009ED190 | caller | `?Initialise@CConsole@@QAEXDW4EInputKey@@PBVCFontBank@@@Z` | caller, see Names |
| 0x009EFFF0 | proven | `??_G?$CConsoleCommand@VCConsole@@@@UAEPAXI@Z` | RTTI class table 0x0129c4e0 (CConsoleCommand<CConsole>) slot 0 |

## Landing
- Queue subject: `land: Two item-levitation virtuals, one __find_if, three deleting destructors and the multimap transfer take their proven names, 9 tracker moves (kit NE3_FIX_1)`
- Body: `DropItems and LeafUpdate take the virtual PDB spellings of their table slots, 0x00946D40 becomes the tag overload std::__find_if, and 0x009EFFF0, 0x006BBEE0 and 0x00415050 the compiler-generated scalar deleting destructors of CConsoleCommand<CConsole>, CConsoleCommand<CGameTimeManager> and CConsoleClasslessCommand; ~CConsoleCommandBase becomes the inline member it is in retail. 0x00463334 is TransferMultiMap<long, CCharString>, as its caller's multimap member shows.`
