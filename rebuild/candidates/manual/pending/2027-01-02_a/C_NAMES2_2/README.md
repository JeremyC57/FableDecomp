# C_NAMES2_2: pairs, the sound set helpers and three medians get the names of their own types

Thirteen rows, one of them new, and one shared header. Ten functions change their name. 0x00765CC0 changes only its text, and 0x00497740 only the name of a function that it calls. All tests run the row's own object.

## Read this first

- **One row is new: 0x007685D0, the copy constructor of `CObjectAugmentationSoundSet`.** The owner allowed it, with its `bytes` column, for this one address: "Add that function" (2027-01-02, docs/journal/2026-11/COORDINATION_LOG.md, 1f3da5a154). See "The new row".
- **The bytes do not decide these names.** Each function but 0x00496EE0 has no caller and no stored address in Fable.exe, and its bytes fit several types. The type comes from the object around it; each file says which.
- **Each address keeps a function of its own.** 12 addresses have a function before the kit and 13 after it. The thirteenth is 0x007685D0, which Fable.exe has and the repo did not have. 0x00765CC0 and 0x00768FA0 have the same bytes and stay two functions with two names. No call gets another target.
- **Three lines of link_order_first.tsv have no meaning after this kit.** You take them out at the landing. Home 0x007688E0, copies in 0x00769980, 0x0076A110 and 0x0076AFF0, symbol `??0CObjectAugmentationSoundSet@@QAE@ABV0@@Z`.
- **Five homes go from strong to pick-any:** 0x00765CC0 with your MAY line, and 0x007688E0, 0x00768FA0, 0x00623C10 and 0x00496EE0, which are function templates now and need none. None goes to strong. The new row is pick-any, as the compiler writes it.
- **The name with `int` has one home now.** `pair<CIntelligentPointer<CThing>, int>` was the name of 0x004CBB80 and of 0x0080DEF0. Now only 0x0080DEF0 has it. The three other landed rows with a copy of it, 0x0080D300, 0x0080E200 and 0x008101F0, hold an equal one.

## Names

| Address | Was | Is | Source |
|---|---|---|---|
| 0x004B77A0 | deleting destructor of `SQuestPersistEntry` (made up) | the same of `pair<CCharString, CPersistInfo>` | FableWin.pdb, quest_manager.obj |
| 0x004B86B0 | destructor of `pair<CCharString, CSymbolInfo>` | `std::_Destroy` of `pair<CCharString, CPersistInfo>` | FableWin.pdb, quest_manager.obj |
| 0x006FB730 | deleting destructor of `SSymbolMapEntry` (made up) | the same of `pair<CCharString, CSymbolMap::CSymbolInfo>` | FableWin.pdb |
| 0x004CBB80 | constructor of `pair<CIntelligentPointer<CThing>, int>` | the same with `CTCBase*` | types: FableWin.pdb, thing.obj; the constructor is descriptive |
| 0x007688E0 | copy constructor of `CObjectAugmentationSoundSet` | `std::__default_constructed_aux` of it | descriptive |
| 0x00768FA0 | constructor of `CObjectAugmentationSoundSet` | `std::__default_constructed` of it | descriptive |
| 0x00623C10 | `__median`, outside std | `std::__median<CTestQuest, CTestQuestNameCompare>` | descriptive |
| 0x00496EE0 | `__median`, outside std | `std::__median<CWideString, CCaseInsensitiveStringCompare>` | descriptive |
| 0x00A45A10 | `__median` of a made-up type | `std::__median<C3DSkeletalBoneMorph, ...>` | descriptive |
| 0x00AD0750 | `__median` of a made-up type | `std::__median<COptimisedVertex::CGroup, ...>` | descriptive |

- Descriptive means: no PDB has STLport. DESCRIPTIVE.tsv has the seven lines with their basis.
- 0x004B86B0 is not among them. FableWin.pdb has exactly this name.
- 0x00497740 is the only caller of 0x00496EE0 and calls it by the new name. Its own name, and those of the other six functions of that sort, wait for C_NAMES2_5.
- Nobody in Fable.exe calls 0x007688E0, 0x00768FA0 or 0x00765CC0, and reloc_bindings.tsv has no caller that binds a constructor of the class to one of them.
- SSymbolMapEntry and SQuestPersistEntry stood only in 0x006FB730 and 0x004B77A0 and their tests. They are gone.

## The new row

- **What it is:** 0x007685D0, 37 bytes up to `ret 4`, int3 bytes before and after. It copies the byte `Played`, makes `Sound` with the copy constructor of `CCharString` 0x0099EC30, and copies `Handle`.
- **Name:** FableWin.pdb has `??0CObjectAugmentationSoundSet@@QAE@ABV0@@Z` in tc_object_augmentations.obj. The address rests on three things: the code (a byte, a `CCharString`, four bytes), which in Ego_r.pdb fits only this class of 12 bytes; the place, between `CTCObjectAugmentations::OnSetInLimbo` 0x00768310 and the sound set helper 0x007688E0; and the three equal copies in the map functions of the class. Nothing in Fable.exe calls it, jumps to it or stores its address.
- **Why it is in this kit:** 0x007688E0 had its name until now and copies nothing. Three landed map functions, 0x00769980, 0x0076A110 and 0x0076AFF0, hold an unused copy of the constructor, equal to 0x007685D0. Without a row their name would have no home.
- **Form:** FableWin.pdb marks the constructor as made by the compiler, and it has no source line (logs/log_newrow_name.txt). So the row has no body for it, and it is pick-any.
- **One helper without an address:** the row's file has `CopySoundSet`, which makes the compiler write the constructor. It is private to the file and nothing calls it. The row could be a thin row of 0x00769980 instead, whose object has an equal copy; that belongs to the plan for these helpers.
- **The `bytes` column of NEW_ROWS.tsv** comes from our own object. logs/control/newrow.py fills the call field from self_symbols.tsv and reloc_bindings.tsv and compares with Fable.exe afterwards: 37 of 37 equal (logs/log_newrow.txt). It is the same rule as in C_NEWROWS_1. Manifest and candidates list are written by apply_new_rows.py at the landing, not by hand.

## Changes besides the names

- **Header:** engine/CObjectAugmentationSoundSet.h gets the switch FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_CTOR_INLINE, off by default. It gives the constructor its body, as the row had it. FableWin.pdb has the constructor on line 16 of tc_object_augmentations.hpp. Only 0x00765CC0, 0x007688E0 and 0x00768FA0 set it.
- **Flag:** 0x007688E0 and 0x00768FA0 get /Gr (CATALOG_EDITS.tsv). Their calling convention is fastcall, and as template functions they get it from the flag.
- **List of addresses:** MANIFEST_RELABEL.tsv gives seven rows the module and name that they have now.
- **Comments of neighbours** still name the old types: 0x00768B80, 0x00765D00, 0x006FB460, 0x004B6A80, 0x004CBBB0. They go to the clean-up kit.

## Tests

All 13 are new and run the row's object; none links without it (logs/selflink.txt). Each call also checks the stack and the registers that the caller must find unchanged.

logs/variants.txt: 307 planted mistakes, one instruction at a time, 306 rejected. The one left is in 0x00497740 at +0x5E: a null pointer that only carries a type, which the called function does not read.

## Checks

```
build: 12 rows proven, 11 renames, 8 leafeq, 10 self respells, 11 table lines, 6 predicted moves (tracker check: 4 mismatches, 0 agree->open (FINDINGS.tsv)), 0 lines left
--headers: 74 includers of 2 headers, 3 differ
3d: orphan_check rc 0
orphan check: 6 symbols lose their last address
strong-definition pre-check: 13 row objects, 10 self hits compiled, 0 clashes, 0 HEAD debt, 0 with a declared definer (judged by the link), 0 identical copies of a NODUPLICATES home fixed next (STRONGDEF.txt)
new-self check (S2_CST-2): 13 new selves (0 homes define no copy, 0 anonymous-namespace), 177 candidate objects read (21 landed compiled, 0 not compilable), 27 define the self: 27 identical pick-any copies, 0 T3 pick-any debt, 0 pre-existing outside copies listed (OUTSIDE_COPIES.txt)
OWNLINK C_NAMES2_2: 12 owner objects: new rc=0 LNK2005/LNK1169 lines=0; HEAD rc=145 LNK2005/LNK1169 lines=2; gained 0
CALLTARGETS C_NAMES2_2: 47 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
SLOT_CHECK OK: 0 generated rows, 0 in class-table slots, 0 with a real or possible name
class tables with the kit's name tables: 1 objects, 0 bad
strict leaf + headers: 13 / 13 MATCH or RELOCATION_MATCH with PASS
KIT_TESTS C_NAMES2_2 13 rows, 0 not PASS
PKGATE C_NAMES2_2 PASS
link: 1 row objects + 4 definers: rc=0 LNK2005/LNK1169 lines=0; definers alone: rc=0 LNK2005/LNK1169 lines=0; LNK2005 symbols 0 v 0, new 0
alignment: 12 rows, 0 differ
KIT_C_NAMES2_2_PRECHECK_PASS
```

- The new row has no object at the head, so the checks that compare with the head (alignment, home_change) speak of the other twelve. Its section is aligned to 16, and so is its address.
- logs/copies.txt: all landed rows whose own text names one of these types, 457 rows, compiled at the head. Every copy under a name of this kit is equal to the function that has the name after the kit. The only differing line is 0x007688E0 itself under its old name.
- Header proof: 71 landed rows in 74 files, preprocessed with the header of the head and the new one: 0 differ; with a class planted in the header: 21 differ.
- home_change.py --report, both directions: 12 rows measured, 7 unchanged, 5 changed, 0 not measured. logs/home_change.txt.
- EXPECTED_MOVES.tsv was written before the build, from the names. The line of the new row was in that list before the build with 13 rows, but not yet in EXPECTED_MOVES.tsv; the first pre-check stopped there, and the file has it now. logs/moves_expected.txt is that list, logs/moves_tracker.txt is what the tracker printed: the two lists are equal.
- Stage hash 531f4834fcb646d2416a5d15026fb73f017a3baf (27 files), the sha1 of the lines "path, tab, sha1" in FILES.tsv.

## Not checked

- The game was not built or started with these files, and no plain link of all objects was made.

## Landing

- Queue subject: `land: pairs, sound set helpers and medians have the names of their own types`
- Body: `Ten functions had the name of another function or of a made-up type with the same bytes. Their types now come from the objects of FableWin.pdb and the place in Fable.exe. The constructor of the sound set is inline as in the PDB. The copy constructor of the sound set at 0x007685D0 gets a row. Thirteen tests run the rows' own objects.`
