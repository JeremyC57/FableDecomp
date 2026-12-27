# C_ANIMENTRY_1: CAnimationEntry's destructor and assignment have one form, 35 rows

Account C link-first kit, from the shared addresses that had more than one name. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Two homes go from strong to pick-any**, 0x00450BBA and 0x00471A09, with the proof in HOME_CHANGE.tsv and in the paragraphs on them below.
- **Every copy of the two functions in the 35 objects equals its home** (comdat_cmp.py: IDENTICAL). At HEAD 28 copies of the destructor and nine of the assignment did not.
- **The new text in CAnimationEntry.h**: bodies under `optimize("s")`, marked "scaffolding, not retail". Fable.exe has these functions in the small form of another source file. The header stops with #error when FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES stands without the two switches of the assignment it needs.
- **Two names come from STLport, not from a PDB**: `std::swap` 0x005E1020 and `std::__unguarded_partition` 0x005E2100. The evidence stands below.
- **0x0129AAF4 has one name with this kit**, `CCharString::NullChar`: 0x005DCF70 held the last other one.
- **GetDefaultGroupName's body** is a reading of the code (see the paragraph on it below).

## 1. What changes

35 rows. 5 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_ANIMENTRY_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00450BBA | `CIVPointerRecord::~CIVPointerRecord(void)` | `CAnimationEntry::~CAnimationEntry(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005DCF70 | `void NErase005dcf70::Manager::RemoveMatching(NErase005dcf70::CCharString const &)` | `void CAnimationSet::Remove(CCharString const &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x005E1020 | `void swap(pair<unsigned long, CAnimationEntry> &, pair<unsigned long, CAnimationEntry> &)` | `void std::swap<std::pair<unsigned long, CAnimationEntry>>(std::pair<unsigned long, CAnimationEntry> &, std::pair<unsigned long, CAnimationEntry> &)` | descriptive: one-source:caller-binding |
| 0x005E2100 | `pair<unsigned long, CAnimationEntry> * __unguarded_partition(pair<unsigned long, CAnima...` | `std::pair<unsigned long, CAnimationEntry> * std::__unguarded_partition<std::pair<unsigned long, CAnimationEntry> *, std::pair<unsigned long, CAnimationEntry>, CKeyPair...` | descriptive: one-source:caller-binding |
| 0x005E3C60 | `void CAnimationPairVector::resize(unsigned long)` | `void std::vector<std::pair<unsigned long, CAnimationEntry>>::resize(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004B7980 | `bool CDefString::operator==(CCharString const &) const` | 0x005DCF70 |
| 0x005E0E20 | `std::pair<unsigned long, CAnimationEntry> & std::pair<unsigned long, CAnimationEntry>::operator=(std::pair<unsigned l...` | 0x005E1020 |
| 0x005E18B0 | `std::pair<unsigned long, CAnimationEntry> * std::__copy<std::pair<unsigned long, CAnimationEntry> *, std::pair<unsign...` | 0x005DCF70 |
| 0x005E39E0 | `void std::vector<std::pair<unsigned long, CAnimationEntry>>::resize(unsigned int, std::pair<unsigned long, CAnimation...` | 0x005DD440, 0x005E3C60 |
| 0x0099EAE0 | `CCharString::~CCharString(void)` | 0x005DCF70 |
| 0x0099EC30 | `CCharString::CCharString(CCharString const &)` | 0x005DCF70 |
| 0x009D49B0 | `CCharString CDefStringTable::GetString(long) const` | 0x005DCF70 |
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x005DCF70 |
| 0x013CA828 | `CDefStringTable GDefStringTable` | 0x005DCF70 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x005E1020 - -> /O2 /Oy /W3 /Gr, 0x005E2100 - -> /O2 /Oy /W3 /Gr.

**Not a plain rename.** 0x00450BBA stood under the made-up name `??1CIVPointerRecord@@QAE@XZ` on a class of its own. So 28 landed objects called `??1CAnimationEntry@@QAE@XZ` a name without a home, and each brought its own copy: 24 with 28 bytes and four with 17, for 26 in Fable.exe. Nine objects brought a copy of the assignment that differs from its home 0x00471A09. 0x005DCF70 wrote its classes out by hand in a namespace `NErase005dcf70`, under the made-up name `Manager::RemoveMatching`, and gave seven shared addresses names in that namespace, among them `CCharString::NullChar` (0x0129AAF4). Thirteen rows wrote CAnimationEntry, its pair, its counted pointer or STLport's templates out by hand. The kit has 35 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x0122FFCC | `CAnimFilterBase` | 3 | 3 | 1 | 3 | 1 | 0x00938380 |

**Renamed homes.** 2 homes change their name. 0 of the new names are in the PDBs. Not in this spelling in a PDB: 0x005E1020 0x005E2100; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x005E1020 | `?swap@@YIXAAU?$pair@KVCAnimationEntry@@@@0@Z` | `??$swap@U?$pair@KVCAnimationEntry@@@std@@@std@@YIXAAU?$pair@KVCAnimationEntry@@@0@0@Z` |
| 0x005E2100 | `?__unguarded_partition@@YIPAU?$pair@KVCAnimationEntry@@@@PAU1@0U1@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z` | `??$__unguarded_partition@PAU?$pair@KVCAnimationEntry@@@std@@U12@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@0U10@V?$CKeyPairCompareLess@KVCAnimationEntry@@@@@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00450BBA | CIVCountedPointeeBase CIVCountedPointer CIVPointerRecord | none |
| 0x00471A09 | CAnimComponentMap CAnimationEntry CDefString CIVCountedPointeeBase CIVCountedPointer | none |
| 0x005DCF70 | Buffer CCharString CCharStringData CDefString CDefStringTable Entry Manager Resource random_access_iterator_tag | none |
| 0x005DD440 | CAnimComponentMap CAnimPair CAnimVector CAnimationEntry CAnimationSet CDataInputStream CDefString CIVCountedPointerAnimComponentMap CMemoryDataInputStream | none |
| 0x005E0E20 | CAnimComponentMap CAnimationEntry CDefString CIVCountedPointeeBase CIVCountedPointer pair | none |
| 0x005E1020 | CAnimComponentMap CAnimationEntry CDefString CIVCountedPointer CKeyPairCompareLess pair | none |
| 0x005E1740 | CAnimComponentMap CAnimationEntry CDefString CIVCountedPointer _STLP_alloc_proxy _Vector_base __false_type allocator pair random_access_iterator_tag vector | none |
| 0x005E1820 | CAnimComponentMap CAnimationEntry CDefString CIVCountedPointeeBase CIVCountedPointer pair | none |
| 0x005E18B0 | CAnimComponentMap CAnimationEntry CDefString CIVCountedPointeeBase CIVCountedPointer pair random_access_iterator_tag | none |
| 0x005E2100 | CAnimComponentMap CAnimationEntry CDefString CIVCountedPointer CKeyPairCompareLess pair | none |
| 0x005E2E50 | CAnimComponentMap CAnimationEntry CDefString CIVCountedPointer CKeyPairCompareLess pair | none |
| 0x005E32F0 | CAnimComponentMap CAnimationEntry CDefString CIVCountedPointer _STLP_alloc_proxy _Vector_base __false_type allocator pair random_access_iterator_tag vector | none |
| 0x005E38C0 | CAnimationEntry CArray CDefString CIVCountedPointer CKeyPairCompareLess CVectorMap _STLP_alloc_proxy _Vector_base __false_type allocator pair vector | none |
| 0x005E3B50 | CAnimComponentMap CAnimationEntry CDefString CIVCountedPointer CKeyPairCompareLess pair | none |
| 0x005E3C60 | CAnimComponentMap CAnimationEntry CAnimationPairVector CCountedVirtual CDefString CIVCountedPointer_AnimComponentMap CRefCounted SAnimationPair | none |
| 0x00843A80 | CAnimationEntry CCreatureActionBase CCreatureAction_PlayAnimation CIVCountedPointeeBase CIVCountedPointer | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CAnimationEntry.h | FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY | CAnimationEntry.h: the destructor alone, for rows that bring no copy of the assignment | 11 rows |
| engine/CAnimationEntry.h | FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES | CAnimationEntry.h: the destructor and the assignment under optimize("s"), so that a copy of either equals its home | 19 rows |
| engine/CAnimationEntry.h | FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES | not new: the switch of CIVCountedPointeeBase.h / CIVCountedPointer.h; CAnimationEntry.h only reads it, to choose the matching form of the release | 0x0069EF80 0x0069F0F0 0x0069FFD0 0x006A0150 0x00843A80 0x00938380 |
| engine/CAnimationEntry.h | FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22 | not new: the switch of CIVCountedPointeeBase.h / CIVCountedPointer.h; CAnimationEntry.h only reads it, to choose the matching form of the release | 0x005E1CB0 0x005E21F0 0x005E2320 0x005E2FB0 0x005E3550 |
| engine/CAnimationEntry.h | FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE | not new: the switch of CIVCountedPointer.h; CAnimationEntry.h only checks that it is set | 21 rows |
| engine/CAnimationEntry.h | FABLE_RETAIL_STLP_DESTROY_PAIR_ULONG_CANIMATIONENTRY_SIZE_BODY | CAnimationEntry.h: the destroy of one list entry under optimize("s"), so that the copy in 0x005DCF70 equals its home 0x00451C83 | 0x005DCF70 |
| engine/CAnimationSet.h | FABLE_RETAIL_CANIMATIONSET_REMOVE | CAnimationSet.h: Remove, and GetDefaultGroupName with its body | 0x005DCF70 |

**0x00450BBA is ~CAnimationEntry.** The name stands in all three PDBs. FableWin.pdb has it at 0x019F5FC4 on line 80 of animation_set.hpp, in the object of definition_manager. It goes from strong to pick-any, with a line in HOME_CHANGE.tsv.

**0x00471A09, the assignment of CAnimationEntry, is made by the compiler.** Both PDBs with class records mark it so, and FableWin.pdb has no source line for it (0x019F9EFB, definition_manager.obj). It goes from strong to pick-any, with a line in HOME_CHANGE.tsv.

**The specialisation of Release for CAnimComponentMap in engine/CAnimationEntry.h is a form, not a finding.** `CIVCountedPointer<CAnimComponentMap>::Release` and the destructor of that pointer stand there as forced inline specialisations, because the size-mode inliner expands them into the two functions only when they are one level deep. No PDB shows such functions of their own, and no object of the kit writes a copy of either (step 6b compares every copy). What they do is what engine/CIVCountedPointer.h does.

**Three functions of the vector have to stand visible in 0x005DD440 and 0x005E3C60.** Fable.exe has all three as functions of their own and calls them:
  - `resize(n, value)` 0x005E39E0, called at 0x005DD4BE (0x005DD440) and at 0x005E3C87 (0x005E3C60);
  - `_M_fill_insert` 0x005E32F0, called at 0x005E3A3F in 0x005E39E0;
  - `_M_insert_overflow` 0x005E31F0, called at 0x005E3437 in 0x005E32F0.

  The one-argument `resize(n)` is expanded in 0x005DD440 and is 0x005E3C60 itself. With all three visible the compiler sees that none of them keeps the address of the default entry; it then loads the entry's component pointer straight into ecx, as at 0x005DD4C3 and 0x005E3C8C. With a declaration only, both functions differ from Fable.exe by a few instructions. The copies of the three in the two objects equal their homes.

**0x005E1020 is `std::swap` and 0x005E2100 is `std::__unguarded_partition`,** both for `std::pair<unsigned long, CAnimationEntry>`, the element of CAnimationSet::Anims. They are templates of STLport 4.6 (stl/_algobase.h, stl/_algo.c), and the code is what the shared header's text of them compiles to. No PDB can have these two names: Ego_d.pdb and FableWin.pdb come from builds with another library, whose own swap for pairs is spelt `??$swap@KVCAnimationEntry@@@std@@`. The callers say which they are: 0x005E3B50 (`__introsort_loop`) calls 0x005E2100 at 0x005E3C04 and binds the std name at HEAD, and 0x005E2100 calls 0x005E1020 at 0x005E213A where STLport has `iter_swap(first, last)`. The same templates for other elements are landed: 0x004B7800 and 0x004DA6FC, 0x00470F5F and 0x004713F2. Both get a line in DESCRIPTIVE.tsv. The old names, without `std`, are bound by no other row: `?swap@@` only by 0x005E2100, and the global `__unguarded_partition` by nobody.

**0x005E3C60 is `vector<pair<unsigned long, CAnimationEntry> >::resize(n)`,** a name that stands in all three PDBs. At HEAD it was `CAnimationPairVector::resize`, a class that does not exist.

**/Gr for 0x005E1020 and 0x005E2100** (CATALOG_EDITS.tsv): the shared text of these templates has no calling convention of its own, and Fable.exe passes their first two arguments in ecx and edx.

**0x005DCF70 is CAnimationSet::Remove.** `?Remove@CAnimationSet@@QAEXABVCCharString@@@Z` stands in all three PDBs. Nothing in Fable.exe calls it (no E8 or E9 leads there) and nothing stores its address. It has no line in self_symbols.tsv at HEAD; the kit enters it under this name.

**The end of the list in 0x005DCF70 is a defect of Fable.exe's own code, not of the reconstruction.** The walk moves on before the erase (0x005DD02E..0x005DD035). The erase closes the gap and lowers the end by one entry (0x005DD046..0x005DD04E). The compare at 0x005DD06E then looks at a place one too far. So the entry behind an erased one is not looked at, and when the last entry is erased the walk passes the end of the list. The row does the same. The test does not erase the last entry.

**GetDefaultGroupName's body is a reading of the code, not of a PDB.** The name and the access come from all three PDBs. The local `name` in the body explains the two strings: 0x005DCFD9 gets the text of DefaultGroup, 0x005DCFE7 makes a second CCharString from it, 0x005DCFF0 destroys the first.

**Helpers that Fable.exe does not have.** A compiler-generated or inline function is written out only where something uses it. 0x00450BBA, 0x00471A09 and 0x005E0E20 each have one small template in an unnamed namespace for that (`destroy`, `assign`, `assign`).

**Four rows are thin** (0x005E36B0, 0x0084AAC0, 0x006A08B0, 0x006A08F0): their functions come from the files of 0x005E38C0, 0x00843A80, 0x0069F0F0 and 0x0069FFD0, and their own texts do not change.

**Tests.** Fifteen tests are written anew and link the row's object: those of 0x00450BBA, 0x00471A09 and 0x005DCF70, and those of twelve rows that wrote their classes out by hand (0x005E0E20, 0x005E1020, 0x005E1740, 0x005E1820, 0x005E18B0, 0x005E2100, 0x005E2E50, 0x005E32F0, 0x005E36B0, 0x005E38C0, 0x005E3B50, 0x005E3C60). 40 controls were run, each with one error in the function or in the shared header that holds its body, at least one for each of the fifteen, and the tests failed on every one of them. The twelve watch the counts: every component map must end with one count for each entry that holds it, and be deleted once, at zero. The other twenty rows keep the tests of HEAD; these run on a model of their own and do not link the row (open work).

**Comments.** The head comments of the thirteen rewritten rows name the callees by their shared names and no longer describe local classes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 2, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; wrong as at HEAD in 0x00938380.
- Slot names against the homes: all 569 slots of the 6 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00938380: `??_GCAnimFilterBase@@UAEPAXI@Z` (home 0x0041CCE4, 31 bytes)

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x0099EAE0: 0x00591F62, 0x006D41F0.
- The switches with `optimize("s")` in CAnimationEntry.h go when the files that write 0x00450BBA, 0x00451C83 and 0x00471A09 in Fable.exe stand as units: then the linker takes the copy of the right file by itself.
- The twenty tests that do not link their row should be written anew.
- 0x0056A980 calls the constructor 0x00843A80 with a CThing* as first argument, where its own row and 0x009574D0 have CThingCreatureBase&. It is so at HEAD; the kit does not touch 0x0056A980.
- 0x00451505 and 0x005E1AB0 are functions of Fable.exe without a row. The first adds four to the pointer and jumps to the destructor 0x00450BBA; by its form it is the destructor of a pair with a 4-byte key and a CAnimationEntry. It does not stand in UNCATALOGUED_STARTS.tsv. The second is a single jump to the swap 0x005E1020; it stands in that list.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 35.
- Behaviour tests (`logs/kit_tests.log`): 35 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 35 rows pass, 0 stop.
- Call targets (step 4c): C_ANIMENTRY_1: 122 references, 0 BAD, 0 BAD VALUE, 6 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_ANIMENTRY_1: 35 rows read, 1 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 35 row objects, 0 clashes; 16 new self names, 49 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_ANIMENTRY_1 renamed homes 15 call sites 46 groups to look at 7
- Local classes (`local_models.py`): 31 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 254 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 5 homes, 0x00450BBA, 0x00471A09, 0x005E1020, 0x005E2100, 0x005E3C60, go from strong to pick-any: 3 template functions and members of class templates (0x005E1020, 0x005E2100, 0x005E3C60), 2 with the reason in HOME_CHANGE.tsv (0x00450BBA, 0x00471A09).
- Full gate, all steps, on this stage: GATES_PASS on 7018e0d698 (`logs/land_check.log`).

## Landing

- Queue subject: land: the destructor and the assignment of CAnimationEntry get their home, and every object that brings a copy brings the right one; CAnimationSet::Remove (35 rows)
- Body: 0x00450BBA is ~CAnimationEntry and 0x005DCF70 is CAnimationSet::Remove, both on the shared headers now. The assignment 0x00471A09 is the compiler's own. 28 landed files brought a copy of the destructor and nine a copy of the assignment that differ from Fable.exe's; all of them bring the right one now, and the rows that wrote the entry and STLport's templates out by hand use the shared headers.
