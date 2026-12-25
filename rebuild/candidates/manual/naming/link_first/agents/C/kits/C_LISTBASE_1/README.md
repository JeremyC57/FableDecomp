# C_LISTBASE_1: the list destructor at 0x004046B0 has its STLport name in its last five callers

Account C link-first kit, 11 edited rows: 0x00402510, 0x00501D30, 0x00509A20, 0x006C9490, 0x00756D00, 0x007560C0, 0x007563E0, 0x007AE3D0, 0x008315C0, 0x0088B0C0 and 0x00998250, and 0x00401620, a thin row of 0x00402510 without text of its own. It carries A's decision on C_DISKFILE_2 (coordination log, 2026-12-25 15:35 UTC) and A's finished edit PAIR_756. No landed header is edited; one is new, stlport/fable_list_base_decl.h. One row, 0x00998250, loses a compiler flag (CATALOG_EDITS.tsv).

## What was wrong

- **0x004046B0** is `~_List_base<CStringParserCommentBoundaries>`, the landed home. Five rows called it `~list<CStringParserCommentBoundaries>`. That is another function: Fable.exe has it at 0x00404710, five bytes (`e9 9b ff ff ff`, a jump to 0x004046B0). No landed row holds it and nothing in Fable.exe refers to it.
- **0x007560C0 and 0x007563E0** are the two `clear()` functions of the map `map<CCharString, pair<long, long> >`, byte for byte alike. Their names stood the wrong way round. VC7.1 writes a called function in front of its caller, so the lower one is the tree's own `clear()` and the higher one that of the map. 0x00756D00, the only caller, calls 0x007563E0 for `map.clear()`.
- **0x00501D30** wrote short class tables from its own small classes: CDiskFileWin32 (0x0122D06C) with 4 of 16 slots, CStringParser (0x0122D874) was right already.
- **0x00756D00 and 0x007AE3D0** held copies of the value readers and writers they call, and these copies were not the functions of Fable.exe.

## The rows

| Row | Function | Edit |
|---|---|---|
| 0x00402510 | GFMain | one switch of stlport/fable_containers.h for another: the base destructor's body is visible and is called out of line. The row's text called `~list` before. One comment follows. |
| 0x00501D30 | CWorldMap::GetLevelFilesFromWorldFile | the file, the strings, the parser, the vector and the list come from the shared headers |
| 0x00756D00 | CPersistContext::TransferMap for pairs of longs | the list has its base class (stlport/fable_list_base_decl.h, new); `map::clear()` is the called function; the two value functions have the text of their homes |
| 0x007560C0 | the tree's `clear()` | A's PAIR_756: the name and its explicit instantiation |
| 0x007563E0 | the map's `clear()` | A's PAIR_756: the name and its explicit instantiation |
| 0x007AE3D0 | CPersistContext::TransferMap for bools | the list has its base class (the same new header); the bool reader has the text of its home; `CCharString::NullChar` is protected (see Names) |
| 0x0088B0C0 | GFLoadSkeletalMorphTargetFromFile | one switch: the base destructor is declared only, in place of `~list` |
| 0x006C9490 | CPersistTraits<COpinionDeed*>::TransferIn | one switch, FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQUALSCI of fable_string.h: its copy of the bool reader (0x00403FF0) equals the home |
| 0x008315C0 | CThingAICreature::ConstructFromLevelScript | the same switch for the same copy |
| 0x00509A20 | CWorldMap::GetMapNavigationAreaUpdateInfo | the switch FABLE_RETAIL_CONSOLE_COMMENT_LIST_OWNER_PASS29 and its comment go. It only gave the unused copy of `~list` the 62 bytes of 0x004046B0; now the copy is the jump of 0x00404710. Its two other unused `~list` copies, for `const CThingPhysical*` and for `C2DLineF`, go from 62 to 5 bytes in the same way: each is the jump to its own `~_List_base`. Neither has a landed home. For `C2DLineF`, whose `~_List_base` is 0x005127A0, Fable.exe has this form at 0x00514280 and at 0x00A81C40: five bytes, a jump to 0x005127A0, without any reference and without a row. For `const CThingPhysical*` neither destructor has a landed address |
| 0x00998250 | CAFile::GetAbsoluteFilePath | the row's own small `std::list` goes, the list comes from stlport/fable_containers.h as in 0x00998A30. The flag /Oa goes with it (see Flags) |
| 0x00401620 | CAFile::~CAFile | not edited; its file is the #include of 0x00402510, so it is compiled and proven again |

**Flags.** 0x00998250 is compiled with `/O2 /Oy /W3`, before with `/O2 /Oy /W3 /Oa`. The old list model needed /Oa. With the shared list the function equals Fable.exe with and without /Oa, but only without it are the copies of `~_List_base` (62 bytes) and `~list` (5 bytes) the functions of Fable.exe; with it they have 54 bytes each. The gate takes the flag line from CATALOG_EDITS.tsv.

**The new header.** 0x00756D00 and 0x007AE3D0 bring std classes of their own (allocator, pair, the tree) which stlport/fable_containers.h also has, so the whole header does not fit beside them. They only need `list` as one pointer with its base destructor out of line; the header holds that and nothing else, so the two rows do not model it twice. The build had the header, the booking line and the flag line in one local commit; the gate takes all three from the kit.

## The class tables

| Table | Class | Row | Slots in Fable.exe | At HEAD | Now |
|---|---|---|---|---|---|
| 0x0122D06C | CDiskFileWin32 | 0x00501D30 | 16 | 4 | 16, all right |
| 0x0122D874 | CStringParser | 0x00501D30 | 1 | 1 | 1, all right |

The slots of 0x0122D06C are listed with their names in the README of C_DISKFILE_2. After the two kits no landed row holds that table short.

## Names

| Row | Home | Was | Is |
|---|---|---|---|
| 0x00402510, 0x00501D30, 0x00756D00, 0x007AE3D0, 0x0088B0C0 | 0x004046B0 | `~list<CStringParserCommentBoundaries>` | `~_List_base<CStringParserCommentBoundaries>` |
| 0x00501D30 | 0x0129AAF4 | `?NullChar@CCharString@@2DB` | `?NullChar@CCharString@@1DB` |
| 0x00756D00 | 0x007563E0 | the tree's `clear()` | the map's `clear()` |
| 0x007560C0 | itself | the map's `clear()` | the tree's `clear()` |
| 0x007563E0 | itself | the tree's `clear()` | the map's `clear()` |

`?NullChar@CCharString@@1DB`, protected, stands in all three PDB name sets (Ego_r, FableWin, Ego_d) and is the landed name of 0x0129AAF4. The local CCharString of 0x007AE3D0 had the member private (letter 0). It shows only in the copy of the bool reader, which step 6b read as different from the landed copies for that name alone.

The two `clear()` names are descriptive (basis one-source:callee-tree): no PDB name set lists this STLport instance, both functions call the landed `_M_erase` 0x00755E80 of this tree, and the order in the object decides between them. DESCRIPTIVE.tsv replaces the two lines of HEAD.

TABLE_CHANGES.tsv takes `~list<CStringParserCommentBoundaries>` at 0x004046B0 out. NOHOME_BOOK.tsv books the same name with the shape of 0x00404710, as B_SH_LISTBASE_2 and B_TREE_DTOR_1 did for other lists. The build had this line of rebuild/oracles/nohome_copies.tsv by the local commit; the gate takes it from the kit in step 3n. orphan_check.py graded every landed copy outside the kit against 0x00404710. The first count was 83 copies, 81 equal and 2 different, those of 0x00509A20 and 0x00998250; so the two rows came into the kit. Now it is 81 copies, all equal (logs/orphans.tsv).

OPEN_CALLERS.tsv names one caller outside the kit: 0x00502170 calls 0x00501D30 with a vector class of its own, so its name for the function differs. That is so at HEAD too, and it belongs to a later kit with that class.

rebuild/corrections/function_overrides.tsv still calls 0x004046B0 `std::list<...>::~list` (line 141). No check reads that line; only the Ghidra and bootstrap tools do. It stays as it is here.

## Copies

**Used copies (usedcopies.py).** 0 of the used copies in the 12 objects differ from their home. At HEAD five did:

- `TransferIn` of the pair (0x00755F40) in 0x00756D00: the two longs were read into one local; now each comes through the long-returning `CPersistTraitsSLONG::TransferIn` of engine/CPersistTraits.h, as in the home.
- `TransferOut` of the pair (0x00755A30) in 0x00756D00: each long goes through its own traits object, as in the home.
- `CPersistTraits<bool>::TransferIn` (0x00403FF0) in 0x007AE3D0: the copy took TRUE / YES and FALSE / NO and let anything else pass. Fable.exe takes TRUE / BTRUE and FALSE / BFALSE and reports `Unknown boolean value entry`. The copy has the home's text now and equals it. It is an inline function now, as in the home's file; at HEAD the row defined it a second time as a strong function.
- The same function in 0x006C9490 and 0x008315C0: 472 bytes where Fable.exe has 521, because the inline comparison kept its flags for the temporary strings in a register and not in the stack slot. With the switch both copies are identical to the home (comdat_cmp).

**Unused copy of `~list<CStringParserCommentBoundaries>`** in 0x00401620, 0x00402510, 0x00501D30, 0x00756D00, 0x007AE3D0 and 0x0088B0C0 (and in 0x009EC890, outside the kit): five bytes, equal to Fable.exe's 0x00404710. Nothing in the objects refers to it. That is the line of NOHOME_BOOK.tsv.

**Copies outside the kit (step 6b).** 0 clashes and 0 outside copies that differ. 12 landed objects outside the kit define one of the new names of the rows; all 12 copies are pick-any and identical.

**Selection (step 7d).** No home changes its selection. One copy does: `CPersistTraits<bool>::TransferIn` in 0x007AE3D0 was a second strong function and is pick-any now, identical to the home 0x00403FF0 (which is pick-any at HEAD too).

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 11 edited rows are equal (0x00402510: 3952 bytes, 0x00501D30: 1087, 0x00756D00: 1116, 0x007560C0 and 0x007563E0: 51, 0x007AE3D0: 1104, 0x0088B0C0: 971, 0x006C9490: 1128, 0x008315C0: 2488, 0x00509A20: 3120, 0x00998250: 786), 0x00401620 too (5 bytes), and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tests.** All 12 rows have their test and pass it with the kit's text (kit_tests.log), 0x006C9490 and 0x008315C0 too. The test of 0x007AE3D0 is a model of the function on plain types; its bool reader had the same wrong words as the row's. It has those of Fable.exe now: `BTRUE` in place of `YES`, a new entry with `BFALSE`, and the error for an unknown word is counted. All earlier checks stay. The test of 0x0088B0C0 takes the same switch as its row and loses its stand-in body of `~list`. The tests of the other rows are unchanged; those of 0x00756D00, 0x007560C0 and 0x007563E0 are models too.
- **Rows that include a changed source.** One landed row includes a changed source: 0x00401620, and it is in the kit. No landed header changes.
- **Local models.** local_models.py: 11 row sources, 0 new models. No row lays a new local class over another object (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has one address: 0x004046B0 goes from split_fixable to agree_std, since every landed caller now has the name of the home.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names with another PDB signature.

**LEFT.tsv.** Empty.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 16ea07bb6f; stage sha a40a0427af1b0fcb8fa38397421f9ea4942bbefb.

## Landing

- Queue subject: land: five callers name the list destructor at 0x004046B0 right, and two clear() functions change names
- Body: 0x004046B0 is the destructor of the list's base class, and its last five callers say so now. The two clear() functions of one map had each other's name. The copies of three value readers and writers in four rows are those of Fable.exe now, and 0x00501D30 writes the whole class table of CDiskFileWin32. Two more rows lose a list form that gave a false copy of the list destructor, one of them with its flag /Oa. No landed header changes.
