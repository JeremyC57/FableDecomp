# NE3_FIX_1: two item-levitation virtuals, one __find_if, two deleting destructors and the multimap transfer take their proven names

9 rows, 7 tracker moves: 1 split_unknown -> agree_pdb, 2 standin -> agree_pdb, 1 agree_unverified -> agree_pdb, 1 agree_descriptive -> agree_pdb, 2 standin -> agree_std (1 descriptive line deleted, 0 added, 0 placement lines).

**Problem.** Six landed rows carried a near miss: TransferMap for the multimap transfer, a non-virtual spelling, a caller-binding name, find_if for its tag overload, and a hand-written ScalarDeletingDestructor.

**Names.** From the reviewed research list NR3 (link_first/agents/NR/NR3).
- CTCCreatureItemLevitationBase::DropItems 0x007F8390 is virtual in both PDBs (UAE) and sits in slot 29 of the class tables 0x0124156C and 0x012415F4.
- CTCCreatureItemLevitationNymph::LeafUpdate 0x007F84C0 is slot 31 of 0x012415F4, protected virtual in both PDBs. Its descriptive line (UpdateLevitationTarget) is deleted.
- 0x00946D40 is std::__find_if with the input_iterator_tag parameter: `ret 0Ch` with the predicate used in its own argument slot; a separate find_if would pass the tag from its own frame.
- 0x009EFFF0 is the compiler-generated scalar deleting destructor of CConsoleCommand<CConsole>, slot 0 of the RTTI class table 0x0129C4E0. It now calls ~CConsoleCommandBase 0x00414F90 by its real name.
- 0x006BBEE0 is the same function of CConsoleCommand<CGameTimeManager>: its only data reference in retail is slot 0 of the RTTI class table 0x0125D668 (.?AV?$CConsoleCommand@VCGameTimeManager@@@@), and FableWin.pdb has the name (one PDB). It shared its made-up self name with 0x009EFFF0, so it is respelt with it. The CGameTimeManager constructor 0x006BBC30 emits a copy for the class table it stores; its local template had the same extra destructor declaration as 0x009ED190 below, dropped in the same way: 22 of 23 defined symbols of the object identical, the 23rd is the corrected copy (logs/006bbc30_object.log). Of the callers of ~CConsoleCommandBase only 0x00415050 still binds an own spelling.
- Outside the kit 0x00946D80 moves from standin to agree_std: it is the real std::find_if, and its name was taken by 0x00946D40 until now (EXPECTED_MOVES.tsv).
- 0x009ED190 CConsole::Initialise emits its own copy of that destructor for the class table it stores. Its local template declared `virtual ~CConsoleCommand();`, so the copy called a destructor retail does not have. The declaration is dropped (the destructor is implicit) and the copy equals retail's. Whole object compared, old against new: 52 of 53 defined symbols identical, among them Initialise itself (2,266 bytes) and all four class tables with the same slots; the 53rd is the corrected copy (logs/009ed190_object.log).
- 0x00463334 is CPersistContext::TransferMultiMap<long, CCharString> (both PDBs): its only caller 0x0046329E passes CSoundThemeDef::AtmosGroupMap, a multimap. That row is edited as the caller.

**Edit.** CConsoleCommandBase.h gets one guarded declaration (the out-of-line destructor), no layout change.

**Tests.** Unchanged: they link nothing of the row.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x0046329E | caller | `?Transfer@CSoundThemeDef@@UAEXAAVCPersistContext@@@Z` | caller, see Names |
| 0x00463334 | proven | `??$TransferMultiMap@JVCCharString@@@CPersistContext@@QAEXPBDAAV?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@ABJ@Z` | landed CSoundThemeDef::Transfer 0x0046329e calls it for AtmosGroupMap, a multimap<CCharString,long> in Ego_r.pdb; ret 0xc = three arguments |
| 0x006BBC30 | caller | `??0CGameTimeManager@@QAE@AAVCMainGameComponent@@AAVCWorld@@@Z` | caller, see Names |
| 0x006BBEE0 | proven | `??_G?$CConsoleCommand@VCGameTimeManager@@@@UAEPAXI@Z` | slot 0 of the RTTI class table 0x0125D668, FableWin.pdb; made-up self shared with 0x009EFFF0 |
| 0x007F8390 | proven | `?DropItems@CTCCreatureItemLevitationBase@@UAEXXZ` | virtual: class tables 0x0124156c and 0x012415f4 slot 29; both PDB tables agree (landed spelling is QAE) |
| 0x007F84C0 | proven (the list said descriptive; both PDB tables and the slot agree) | `?LeafUpdate@CTCCreatureItemLevitationNymph@@MAEXXZ` | class table 0x012415f4 slot 31; Ego_r.pdb and FableWin.pdb tables of the class agree |
| 0x00946D40 | proven | `??$__find_if@U?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@VCIsCandleNeedingChanging@@@std@@YI?AU?$_List_iterator@V?$CIntelligentPointer@VCThing@@@@U?$_Const_traits@V?$CIntelligentPointer@VCThing@@@@@std@@@0@U10@0VCIsCandleNeedingChanging@@ABUinput_iterator_tag@0@@Z` | the loop with the predicate used in place and edx unused: STLport __find_if(first, last, pred, const input_iterator_tag&); the tag reference is the only register argument, so ret stays 0Ch |
| 0x009ED190 | caller | `?Initialise@CConsole@@QAEXDW4EInputKey@@PBVCFontBank@@@Z` | caller, see Names |
| 0x009EFFF0 | proven | `??_G?$CConsoleCommand@VCConsole@@@@UAEPAXI@Z` | RTTI class table 0x0129c4e0 (CConsoleCommand<CConsole>) slot 0 |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 9 rows, none new.

**Definers.** Each new self was compared with every landed unit that defines it, before the build: two definers, 0x009ED190 and 0x006BBC30, both corrected in this kit and now identical. They were found by the declaration that causes the fault: a text search of rebuild/src/compiled for `~CConsoleCommand()` and `CConsoleCommand@VCConsole@@@@UAE@XZ` (`grep -rl`) has exactly these two hits.

## Landing
- Queue subject: `land: Two item-levitation virtuals, one __find_if, two deleting destructors and the multimap transfer take their proven names, 7 tracker moves (kit NE3_FIX_1)`
- Body: `DropItems and LeafUpdate take the virtual PDB spellings of their table slots, 0x00946D40 becomes the tag overload std::__find_if, and 0x009EFFF0 and 0x006BBEE0 the compiler-generated scalar deleting destructors of CConsoleCommand<CConsole> and CConsoleCommand<CGameTimeManager>. 0x00463334 is TransferMultiMap<long, CCharString>, as its caller's multimap member shows.`
