TITLE='CWorld and its interface CIDrawWorld write their whole class tables, NROWS rows'
SUBJECT='land: CWorld and its interface CIDrawWorld write their whole class tables, NROWS rows'
BODY='The constructor and the destructor of CWorld had local copies of the class and of some thirty others, so their objects wrote class tables of one slot where Fable.exe has 14 and 4. The rows use the shared headers now, and every slot has the name of the PDBs.'
PROBLEM='The class table of `CWorld` (0x012390F0) has 14 slots in Fable.exe and that of its base `CIDrawWorld` (0x01238B78) has four; the objects of these rows wrote one, or four with other functions.'
ITEMS=["""**The rows change from local classes to the shared headers (not a plain rename).** 0x004A67D0 and 0x004A6AB0 wrote stand-ins for `CWorld`, `CWorldInit`, `CIDrawWorld`, `CBaseClassNonCopyable`, the managers that `CWorld` owns, `CScopedPtr`, `CCountedPointer`, the containers and the strings. All of them had shared headers already; six small declarations are new, each behind a switch.""",
"""**Order of `CIDrawWorld`'s slots.** engine/CWorld.h has a declaration of its own of `CIDrawWorld` with slots 1 and 2 exchanged, engine/CIDrawWorld.h has the order of Fable.exe (0x012390DC: 0x004AE890, 0x0049E350, 0x0049E1A0) and of Ego_r.pdb. The rows include engine/CIDrawWorld.h first, whose guard switches the other one off.""",
"""**`~CIDrawWorld`** is marked written in both PDBs (as a member; the decorated name `??1CIDrawWorld@@UAE@XZ` stands in one PDB name set only) and is expanded in `~CWorld` and in its own deleting destructor 0x0049C920, so it stands empty in the class.""",
"""**0x0049E220 `LoadWorldFromFile`** is slot 2 of `CWorld`'s table. Its landed name was that of a made-up class with a file pointer; both PDBs have `(CAFile&, long)`. The calls through the file and the world map take the names of the shared classes: `GetPosition`, `LoadFromFile`, `SetPosition`, `PostLoadInit`.""",
"""**The three deleting destructors** 0x0049C920, 0x004AE8D0 and the thunk 0x004AE8A0 are thin rows of `~CWorld`, whose object writes both class tables. 0x004AE8A0 held a copy of the destructor's old text.""",
"""**`PMainMeshBank.Reset(0)`** in `~CWorld`: Fable.exe stores the info word before the data word (0x004A6B14, 0x004A6B17). `ReleaseData` alone stores them the other way round (home 0x0042918C); `Reset` (0x0042FC86) stores the data last.""",
"""**engine/CSystemManager.h** is also changed by C_OTHTAB_1, another switch at another place. This kit comes first; C_OTHTAB_1 is built on the head that has it."""]
OPEN='- engine/CWorld.h keeps its own declaration of `CIDrawWorld` with slots 1 and 2 exchanged for the rows that do not include engine/CIDrawWorld.h; none of them writes the class table. It goes when those rows are read.\n'
WHAT={'FABLE_RETAIL_CMESHBANKMANAGER_MESHDATABANK_POINTER_DTOR_SIZE_BODY':'the destructor for `CMeshDataBank` in the form of its own row, `jmp ReleaseData` (0x00429BF9)',
'FABLE_RETAIL_CIDRAWWORLD_INLINE_DTOR':'the written, empty destructor in the class',
'FABLE_RETAIL_CWORLD_ATMOSBANKLIST':'`AtmosBanksWaitingToCopy` as `std::list<CAtmosCopyInfo>` (Ego_r.pdb), same offset and size',
'FABLE_RETAIL_CMESHBANKMANAGER_FLUSHUNUSEDBANKS':'`FlushUnusedBanks` 0x00A09E70 (all three PDBs)',
'FABLE_RETAIL_CSYSTEMMANAGER_GETMESHBANKMANAGER':'`GetMeshBankManager`, in the class',
'FABLE_RETAIL_SCOPED_PTR_CHECKED_DELETE_FASTCALL_BODY':'`boost::checked_delete` with its body and the calling convention of FableWin.pdb'}
TESTS='No test changes. The test of every row was run with the new text and passes.'
COMMENTS='The rows have new head comments; notes on the local classes are gone.'
