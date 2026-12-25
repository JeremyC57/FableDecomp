# C_LISTBASE_1: the list destructor at 0x004046B0 has its STLport name in its last four callers

Account C link-first kit, 6 edited rows: 0x00402510, 0x00501D30, 0x00756D00, 0x007560C0, 0x007563E0 and 0x007AE3D0. It carries A's decision on C_DISKFILE_2 (coordination log, 2026-12-25 15:35 UTC) and A's finished edit PAIR_756. No header is edited, no compiler flag changes.

## What was wrong

- **0x004046B0** is `~_List_base<CStringParserCommentBoundaries>`, the landed home. Four rows called it `~list<CStringParserCommentBoundaries>`. That is another function: Fable.exe has it at 0x00404710, five bytes (`e9 9b ff ff ff`, a jump to 0x004046B0). No landed row holds it and nothing in Fable.exe refers to it.
- **0x007560C0 and 0x007563E0** are the two `clear()` functions of the map `map<CCharString, pair<long, long> >`, byte for byte alike. Their names stood the wrong way round. VC7.1 writes a called function in front of its caller, so the lower one is the tree's own `clear()` and the higher one that of the map. 0x00756D00, the only caller, calls 0x007563E0 for `map.clear()`.
- **0x00501D30** wrote short class tables from its own small classes: CDiskFileWin32 (0x0122D06C) with 4 of 16 slots, CStringParser (0x0122D874) was right already.
- **0x00756D00 and 0x007AE3D0** held copies of the value readers and writers they call, and these copies were not the functions of Fable.exe.

## The rows

| Row | Function | Edit |
|---|---|---|
| 0x00402510 | GFMain | one switch of stlport/fable_containers.h for another: the base destructor's body is visible and is called out of line. The row's text called `~list` before. One comment follows. |
| 0x00501D30 | CWorldMap::GetLevelFilesFromWorldFile | the file, the strings, the parser, the vector and the list come from the shared headers |
| 0x00756D00 | CPersistContext::TransferMap for pairs of longs | the list has its base class; `map::clear()` is the called function; the two value functions have the text of their homes |
| 0x007560C0 | the tree's `clear()` | A's PAIR_756: the name and its explicit instantiation |
| 0x007563E0 | the map's `clear()` | A's PAIR_756: the name and its explicit instantiation |
| 0x007AE3D0 | CPersistContext::TransferMap for bools | the list has its base class; the bool reader has the text of its home |

## The class tables

| Table | Class | Row | Slots in Fable.exe | At HEAD | Now |
|---|---|---|---|---|---|
| 0x0122D06C | CDiskFileWin32 | 0x00501D30 | 16 | 4 | 16, all right |
| 0x0122D874 | CStringParser | 0x00501D30 | 1 | 1 | 1, all right |

The slots of 0x0122D06C are listed with their names in the README of C_DISKFILE_2. After the two kits no landed row holds that table short.

## Names

| Row | Home | Was | Is |
|---|---|---|---|
| 0x00402510, 0x00501D30, 0x00756D00, 0x007AE3D0 | 0x004046B0 | `~list<CStringParserCommentBoundaries>` | `~_List_base<CStringParserCommentBoundaries>` |
| 0x00501D30 | 0x0129AAF4 | `?NullChar@CCharString@@2DB` | `?NullChar@CCharString@@1DB` |
| 0x00756D00 | 0x007563E0 | the tree's `clear()` | the map's `clear()` |
| 0x007560C0 | itself | the map's `clear()` | the tree's `clear()` |
| 0x007563E0 | itself | the tree's `clear()` | the map's `clear()` |

The two `clear()` names are descriptive (basis one-source:callee-tree): no PDB name set lists this STLport instance, both functions call the landed `_M_erase` 0x00755E80 of this tree, and the order in the object decides between them. DESCRIPTIVE.tsv replaces the two lines of HEAD.

TABLE_CHANGES.tsv takes `~list<CStringParserCommentBoundaries>` at 0x004046B0 out. NOHOME_BOOK.tsv books the same name with the shape of 0x00404710, as B_SH_LISTBASE_2 and B_TREE_DTOR_1 did for other lists.

@@OPENC@@
## Copies

**Used copies (usedcopies.py).** 0 of the used copies in the 6 objects differ from their home. At HEAD three did:

- `TransferIn` of the pair (0x00755F40) in 0x00756D00: the two longs were read into one local; now each comes through the long-returning `CPersistTraitsSLONG::TransferIn` of engine/CPersistTraits.h, as in the home.
- `TransferOut` of the pair (0x00755A30) in 0x00756D00: each long goes through its own traits object, as in the home.
- `CPersistTraits<bool>::TransferIn` (0x00403FF0) in 0x007AE3D0: the copy took TRUE / YES and FALSE / NO and let anything else pass. Fable.exe takes TRUE / BTRUE and FALSE / BFALSE and reports `Unknown boolean value entry`. The copy has the home's text now and equals it.

**Unused copy of `~list<CStringParserCommentBoundaries>`** in 0x00402510, 0x00501D30, 0x00756D00 and 0x007AE3D0 (and in 0x009EC890, outside the kit): five bytes, equal to Fable.exe's 0x00404710. Nothing in the objects refers to it. That is the line of NOHOME_BOOK.tsv.

**Copies outside the kit (step 6b).** @@OUTSIDE@@

**Selection (step 7d).** @@SELG@@

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 6 are equal (3952, @@LEN501@@, 1116, 51, 51 and 1104 bytes), and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tests.** @@TESTS@@ The test of 0x007AE3D0 is a model of the function on plain types; its bool reader had the same wrong words as the row's. It has those of Fable.exe now: `BTRUE` in place of `YES`, a new entry with `BFALSE`, and the error for an unknown word is counted. All earlier checks stay. The tests of the other rows are unchanged; those of 0x00756D00, 0x007560C0 and 0x007563E0 are models too.
- **Rows that include a changed source.** @@INCL@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIGS@@

**LEFT.tsv.** @@LEFTX@@

**Not checked.** The game was not run.

## Landing

- Queue subject: land: four callers name the list destructor at 0x004046B0 right, and two clear() functions change names
- Body: 0x004046B0 is the destructor of the list's base class, and its last four callers say so now. The two clear() functions of one map had each other's name. The copies of three value readers and writers in two of these rows are those of Fable.exe now, and 0x00501D30 writes the whole class table of CDiskFileWin32. No header and no flag changes.
