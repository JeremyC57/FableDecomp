# C_NENGINE_1: 108 rows of the ability, village, hero-appearance, camera, lip-sync and decal code use the shared classes

Account C kit, made on C's second machine. It joins three planned kits, **C_NENGINE_1, C_NENGINE_2 and C_NENGINE_3**, because they change the same files; column "Part" of the table in section 1 says where a row comes from. 108 rows, 104 of them with new text, 101 new tests, 6 shared headers (one is new; the switches of the other five are off by default). No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 06a2017d4c, gated at 8637904324.

**Used copies that differ from their home** (all 108 rows, trial objects)

| | HEAD | now |
|---|---|---|
| in total | 63 | 4 |
| of these new, or with other bytes than at HEAD | | 0 |

**On top: what needs reading**

- **0x0065D507, 0x0065D533, 0x0065D5A0 and 0x0065DA6B are `CCountedPointer<..>::ReleaseData`, not the destructor.** Ego_r.pdb, Ego_d.pdb and FableWin.pdb have `ReleaseData` for all four types. The destructor is `{ ReleaseData(); }`: 5 bytes, a jump to these addresses, at 0x0065E1D6, 0x0065E219, 0x0065E2DB and 0x0065E684. 29 rows of the kit called the four functions by the destructor's name; all of them say `ReleaseData` now. No row outside the kit binds the old names. No landed row has one of the four destructors as its own function; the copies of the one of `CCountedPointer<CVillageTaskHorn>` in eleven rows of the kit are the 5 bytes at 0x0065E2DB and are booked there (NOHOME_BOOK.tsv); the copies of the other three equal their addresses too (swarm/bookown.py).
- **0x0065FFCA joins with one line, 0x0065F96D is its thin row** (`std::find_if` and `__find_if` over the horn tasks): `FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY` in front of CCountedPointer.h, the switch that the other Horn rows have. At HEAD their unused copy of the destructor had the body of `ReleaseData` written into it, 44 bytes instead of 5. Their own functions and all other copies are the same as at HEAD. Both have a new test on the object. The local classes of 0x0065FFCA are those of HEAD and stay open work. So are two unused copies in both rows that differ from their homes, with the bytes of HEAD: `_M_incr` 0x0041C7A0 and `operator!=` 0x0041C7C0 of the list iterator.
- **One old copy outside the kit differs from its home (DIFFCOPY_OK.txt).** 0x00BEFBC0 `CVectorMap<pair<long, long>, CEngineTextureDecal>::Insert` has its real name now; the landed row 0x00BECDE0 holds a copy of it with push_back expanded (161 bytes, home 93). Nothing in its object refers to the copy, and its bytes are HEAD's. Open work of 0x00BECDE0, not of this kit.
- **The appearance modifiers, five rows:** 0x00706370, 0x007066A0, 0x00706880 and 0x00706950 held pick-any copies of `GetDef<CThingObjectDef>` (home 0x0042B040) and `GetSubDef<CAppearanceModifierDef>` (home 0x0057FF92) with 27 to 36 bytes, stand-ins that called functions which do not exist. They have the homes' bytes now (98 and 162), pick-any as before. In **0x00706B50** both stay strong, as at HEAD, because other rows that are not in this kit define them strongly too; their bytes are the homes' now.
- **C_NCURE_6 and C_NCURE_8 have landed.** Copies in 0x005F64DD, 0x005F4B30 and 0x0070B1C0 met homes that get their whole names here; with the texts of those two kits at HEAD step 6b finds 0 clashes.
- **Fifteen rows join** because of names (section 2): three homes that rows of the kit call, eleven rows whose copies differed from homes that get their real names, or that call one by the old name, and 0x00594F78, which was written under the made-up name that 0x0065E935 loses. In 0x00594F78 the `delete keyboard` stands in a helper that is never called; it makes the compiler write the deleting destructor.
- **The four used copies that still differ are HEAD's,** all in 0x0075E4C0, and stay open work: its own strong `CPersistContext::Transfer` for float 0x00410620, long 0x00410BE0, CCharString 0x004109A0 and C3DVector 0x004859AD. The row joins for `_M_insert_overflow` 0x0075F860 and stands on the shared classes now. The shared body of `Transfer` (engine/CPersistContext.h) does not compile for it yet: `CPersistTraits<C3DVector>` and `<CCharString>` lack what the body asks. That is a kit of its own.
- **Four rows get compiler flags** (CATALOG_EDITS.tsv): 0x00A4B020, 0x00A4B1D0 and 0x006E54D0 `/Gr`, because without it 0x00A4B020 is not equal; 0x0070B240 `/d2inlT48`: Fable.exe expands the copy constructor of the blend list in the two helpers 0x0070AA50 and 0x0070AAF0 and calls it in 0x0070B240 itself. T46 and T50 give the same; without the flag 18 other forms gave either the function or its copies, not both.
- **46 names stand in no PDB** (raw search of the three PDB files for all 106 symbols, logs/pdb_names.tsv): instances of STLport templates, whose inner helpers the PDBs do not have, and three deleting destructors. 27 of them have a line in DESCRIPTIVE.tsv that says which function calls them; 19 had the same name at HEAD already and stay as they are. The line of 0x0047B330 goes: `CHeroLogBook::CHeroLogBookEntry`'s deleting destructor is in Ego_d.pdb and FableWin.pdb.
- **Selections: 17 functions go from strong to pick-any,** all of them templates, members of class templates or deleting destructors: 0x0047B330 0x00594F78 0x005F8C0A 0x005F9F37 0x0065E935 0x0065FE9A 0x0065FF8E 0x00709030 0x00709090 0x007093C0 0x00709510 0x00709580 0x0075F130 0x0075FAA0 0x00B2EF70 0x00BEF9C0 0x00BEFBC0. HOME_CHANGE.tsv is not needed.
- **New inline controls, each between `#ifdef _MSC_VER` and `#endif`:**
  - 005f4c45: `optimize("y", off)` at the end of the file, so that the copy of push_back 0x005FA3A5 has the frame pointer of its home.
  - 005fa10a: `optimize("y", off)` after the two helpers (below), for the function itself.
  - 007066a0: `optimize("s", on)` at the end of the file, the mode of the template copies.
  - 00706b50: `optimize` lines round the two lookups (size, frame pointer) and at the end of the file (size, for the template copies).
  - CEngineTextureMorph: `optimize` inside the block of the new switch, for the body of the copy constructor 0x005BB9FA.
  - 0x0065B854: forceinline of `CThing::HasTC` through the landed switch FABLE_RETAIL_CTHING_HASTC_FORCEINLINE; no new pragma (reason: next but one).
- **Helper bodies that stand in a row.** 0x005FA10A has two of STLport's helpers as full specializations, `__uninitialized_copy` (home 0x005F79F7) and `__uninitialized_fill_n` (home 0x005F7A1D): as plain instantiations their copies come out with a frame pointer, unlike the homes. Both are `__fastcall`, as the homes are; without it 0x005FA10A differs from Fable.exe at byte 0x3A (it passes the arguments on the stack). HEAD's `__declspec(noinline)` on them was not needed and is gone. The same holds for the `noinline` and `auto_inline(off)` lines of 0x0065B854 (`std::find`, `std::__find`) and the `auto_inline(off)` of 0x0075E4C0: without them the objects have the same functions with the same bytes and call targets. In 0x00706B50 `auto_inline(off)` round the two lookups stays: without it the function differs at byte 2.
- **The unused copy of `CThing::HasTC` in 0x0065B854 equals its home now** (0x004118C0, 58 bytes; HEAD 12). 0x0065B854 calls `bitset<274>::test`, the home has it expanded. Two landed switches give both: HasTC is expanded in the function down to that call, and `test` gets its body behind the last include (stlport/fable_thing_bitset.h), so the copies of HasTC and of `test` 0x00410DE0 have their homes' bytes. The own function is the same with and without.
- **Four functions lose locals that only steered the compiler;** each stays equal without them. FableWin.pdb lists the locals of the originals: 0x00706950 has the two definition pointers only (HEAD had a named world, a named position for each of the three messages and a raw pointer), 0x0075E4C0 has `anim` and `anim_name` but no world, 0x005F4C45 has the iterator only, 0x007066A0 has `flags_without_moustache` and no copy of the area flags.
- **61 addresses move in the name tracker,** announced in EXPECTED_MOVES.tsv and measured by the pre-check on the input; none goes down. Two of them are no rows of the kit but lose a second name through it: 0x0070B1C0 and 0x00A49C60 (section 4).

The three tests of the owner, in one line each: *matches retail:* own functions, their call targets, tables and strings are those of Fable.exe in 108 of 108 rows. *Behaves as retail:* 101 rows have a test that runs their own function from the object of the row. *Clean portable C++:* HEAD's files of the 106 rows without 0x0065F96D and 0x0065FFCA define 554 classes, structs and enums of their own, now none is left (swarm/localdefs.py, logs/local_classes.tsv). 465 of the 554 had a definition in a shared header. No asm, no volatile.

## 1. The rows

`CModifierEntry` and `CModifierGraphic` are nested in `CTCHeroAttachableAppearanceModifiers`, `CKeyCamera` in `CTCCameraPointScriptedSpline`.

| Row | Function | Bytes | Part | What changes |
|---|---|---|---|---|
| 0x0047B330 | `CHeroLogBook::CHeroLogBookEntry`, deleting destructor | 48 | 2 | name; shared class instead of a made-up one |
| 0x00594F78 | `CVirtualKeyboard`, deleting destructor | 28 | joined (section 2) | name (HEAD: a free function `CLandscapeBackgroundPatch_ScalarDeletingDestructor`); written by the compiler for the shared class |
| 0x005EE0E7 | `CTCInventoryAbilities::SetAllAbilitiesAsAvailable` | 79 | 1 | name; shared classes |
| 0x005F4C45 | `CTCInventoryAbilities::GetAvailableAbilityDefs` | 74 | 1 | name; shared classes |
| 0x005F83D7 | `vector<CDefPointer<const CHeroAbilityDef> >::_M_allocate_and_copy` | 50 | 2 | name; local class templates give way to the shared STLport |
| 0x005F847F | `std::__copy<const CDefPointer<const CHeroAbilityDef>*, ..>` | 71 | joined (section 2) | whole name; joined (section 2) |
| 0x005F8C0A | `std::__copy_ptrs<const CDefPointer<const CHeroAbilityDef>*, ..>` | 21 | 1 | name; local class templates give way to the shared STLport |
| 0x005F9F37 | `vector<CDefPointer<const CHeroAbilityDef> >::_M_clear` | 35 | 1 | name (HEAD: OnReadFinished); local class templates give way to the shared STLport |
| 0x005F9F5A | `vector<CDefPointer<const CHeroAbilityDef> >::operator=` | 177 | 1, 2 | local class templates give way to the shared STLport |
| 0x005FA10A | `vector<CDefPointer<const CHeroAbilityDef> >::_M_insert_overflow` | 176 | 1, 2 | two copies were wrong |
| 0x005FA3A5 | `vector<CDefPointer<const CHeroAbilityDef> >::push_back` | 56 | 1, 2 | local class templates give way to the shared STLport |
| 0x0065B854 | `CTCVillage::AddThingToVillage` | 1502 | 1, 2 | shared classes; 17 copies were wrong |
| 0x0065BE6C | `CTCVillage::UpdateHornTasks` | 336 | 2 | calls `ReleaseData` by its name |
| 0x0065D507 | `CCountedPointer<CVillageTaskPatrol>::ReleaseData` | 44 | 2 | name (HEAD: the destructor); one shared body |
| 0x0065D533 | `CCountedPointer<CVillageTaskPickCrops>::ReleaseData` | 44 | 2 | name (HEAD: the destructor); one shared body |
| 0x0065D5A0 | `CCountedPointer<CVillageTaskHorn>::ReleaseData` | 44 | 2 | name (HEAD: the destructor); one shared body |
| 0x0065DA6B | `CCountedPointer<CVillageTaskBase>::ReleaseData` | 44 | 2 | name (HEAD: the destructor); one shared body |
| 0x0065E935 | `CCountedPointer<CVillageTaskHorn>`, deleting destructor | 28 | 2 | name; shared class |
| 0x0065E951 | `CCountedPointer<CVillageTaskPatrol>`, deleting destructor | 28 | 2 | shared class |
| 0x0065E96D | `CCountedPointer<CVillageTaskPickCrops>`, deleting destructor | 28 | 2 | shared class |
| 0x0065EA75 | `std::__find_if`, torch tasks, CIsThingInvolvedWithTask | 97 | 1, 2 | whole name; local class templates give way to the shared STLport |
| 0x0065EAD6 | `std::__find_if`, list of CVillageTaskTorch, CIsTask | 90 | 2 | local class templates give way to the shared STLport |
| 0x0065EB30 | `std::__find_if`, list of CVillageTaskHorn, CIsTask | 90 | 2 | local class templates give way to the shared STLport |
| 0x0065EB8A | `std::__find_if`, list of CVillageTaskPatrol, CIsTask | 90 | 2 | local class templates give way to the shared STLport |
| 0x0065EBE4 | `std::__find_if`, list of CVillageTaskPickCrops, CIsTask | 90 | 2 | local class templates give way to the shared STLport |
| 0x0065EC3E | `std::__find_if`, list of CVillageTaskSecuritySweep, CIsTask | 90 | 2 | local class templates give way to the shared STLport |
| 0x0065EC98 | `std::__find_if`, list of CVillageTaskCarryCrate, CIsTask | 90 | 2 | local class templates give way to the shared STLport |
| 0x0065EDBA | `CVillageTaskHorn::CVillageTaskHorn` | 50 | 2 | unchanged; thin row of 0x0065BE6C |
| 0x0065EDF0 | `CVillageTaskHorn`, deleting destructor | 28 | 2 | unchanged; thin row of 0x0065BE6C |
| 0x0065EE0C | `CVillageTaskHorn::~CVillageTaskHorn` | 33 | 2 | unchanged; thin row of 0x0065BE6C |
| 0x0065F116 | `CIsHornTaskWithThisHorn::operator()` | 42 | 2 | name; shared classes, the expression of FableWin.exe |
| 0x0065F943 | `std::find_if`, torch tasks, CIsThingInvolvedWithTask | 42 | 1 | whole name; local class templates give way to the shared STLport |
| 0x0065F96D | `std::__find_if`, horn tasks, CIsHornTaskWithThisHorn | 62 | joined | unchanged; thin row of 0x0065FFCA |
| 0x0065F9E0 | `std::find_if`, list of CVillageTaskTorch, CIsTask | 42 | joined (section 2) | its copy of `__find_if` calls `ReleaseData` by its name |
| 0x0065FA0A | `std::find_if`, list of CVillageTaskHorn, CIsTask | 42 | joined (section 2) | its copy of `__find_if` calls `ReleaseData` by its name |
| 0x0065FA34 | `std::find_if`, list of CVillageTaskPatrol, CIsTask | 42 | joined (section 2) | its copy of `__find_if` calls `ReleaseData` by its name |
| 0x0065FA5E | `std::find_if`, list of CVillageTaskPickCrops, CIsTask | 42 | joined (section 2) | its copy of `__find_if` calls `ReleaseData` by its name |
| 0x0065FA88 | `std::find_if`, list of CVillageTaskSecuritySweep, CIsTask | 42 | joined (section 2) | its copy of `__find_if` calls `ReleaseData` by its name |
| 0x0065FAB2 | `std::find_if`, list of CVillageTaskCarryCrate, CIsTask | 42 | joined (section 2) | its copy of `__find_if` calls `ReleaseData` by its name |
| 0x0065FE69 | `_List_base<CCountedPointer<CVillageTaskHorn> >::clear` | 49 | 2 | local class templates give way to the shared STLport |
| 0x0065FE9A | `_List_base<CCountedPointer<CVillageTaskPatrol> >::clear` | 49 | 1, 2 | name; local class templates give way to the shared STLport |
| 0x0065FECB | `_List_base<CCountedPointer<CVillageTaskPickCrops> >::clear` | 49 | 2 | local class templates give way to the shared STLport |
| 0x0065FF5E | `CTCVillage::IsThingInTaskList<CVillageTaskTorch>` | 48 | 1 | whole name; shared classes |
| 0x0065FF8E | `CTCVillage::IsTaskTaken<CVillageTaskTorch>` | 60 | 1 | whole name; shared classes |
| 0x0065FFCA | `std::find_if`, horn tasks, CIsHornTaskWithThisHorn | 64 | joined | one switch line: its unused copy of the destructor becomes that of 0x0065E2DB |
| 0x00660141 | `list<CCountedPointer<CVillageTaskHorn> >::erase` | 42 | 2 | local class templates give way to the shared STLport |
| 0x0066016B | `list<CCountedPointer<CVillageTaskPatrol> >::erase` | 42 | 2 | local class templates give way to the shared STLport |
| 0x00660195 | `list<CCountedPointer<CVillageTaskPickCrops> >::erase` | 42 | 2 | local class templates give way to the shared STLport |
| 0x00660240 | `list<CCountedPointer<CVillageTaskTorch> >::remove_if<CIsTask>` | 88 | 2 | local class templates give way to the shared STLport |
| 0x00660298 | `list<CCountedPointer<CVillageTaskHorn> >::remove_if<CIsTask>` | 88 | 2 | local class templates give way to the shared STLport |
| 0x006602F0 | `list<CCountedPointer<CVillageTaskSecuritySweep> >::remove_if<CIsTask>` | 88 | 2 | local class templates give way to the shared STLport |
| 0x00660348 | `list<CCountedPointer<CVillageTaskCarryCrate> >::remove_if<CIsTask>` | 88 | 2 | local class templates give way to the shared STLport |
| 0x00660787 | `CTCVillage::RemoveThingFromTaskList<CVillageTaskTorch>` | 118 | 2 | member template of the shared header |
| 0x00660894 | `CTCVillage::RemoveThingFromTaskList<CVillageTaskHorn>` | 118 | 2 | member template of the shared header |
| 0x0066090A | `CTCVillage::RemoveThingFromTaskList<CVillageTaskPatrol>` | 118 | 2 | member template of the shared header |
| 0x00660980 | `CTCVillage::RemoveThingFromTaskList<CVillageTaskPickCrops>` | 118 | 2 | member template of the shared header |
| 0x006609F6 | `CTCVillage::RemoveThingFromTaskList<CVillageTaskSecuritySweep>` | 118 | 2 | member template of the shared header |
| 0x00660A6C | `CTCVillage::RemoveThingFromTaskList<CVillageTaskCarryCrate>` | 118 | 2 | member template of the shared header |
| 0x00660AE2 | `CTCVillage::RemoveThingFromTask<CVillageTaskTorch>` | 123 | 2 | member template of the shared header |
| 0x00660B5D | `CTCVillage::RemoveThingFromTask<CVillageTaskHorn>` | 123 | joined (section 2) | member template of the shared header; its copies were wrong |
| 0x00660BD8 | `CTCVillage::RemoveThingFromTask<CVillageTaskPatrol>` | 123 | joined (section 2) | member template of the shared header; its copies were wrong |
| 0x00660C53 | `CTCVillage::RemoveThingFromTask<CVillageTaskPickCrops>` | 123 | joined (section 2) | member template of the shared header; its copies were wrong |
| 0x00660CCE | `CTCVillage::RemoveThingFromTask<CVillageTaskSecuritySweep>` | 123 | 2 | member template of the shared header |
| 0x00660D49 | `CTCVillage::RemoveThingFromTask<CVillageTaskCarryCrate>` | 123 | 2 | member template of the shared header |
| 0x006CB010 | `vector<CCompositeBlendDesc>::push_back` | 179 | 1 | whole name; one copy was wrong |
| 0x006E54D0 | `CLipSyncFrameData::~CLipSyncFrameData` | 49 | 2 | name (HEAD: `~vector<CLipSyncPhoneme>`); thin row of 0x00A4B020 |
| 0x00706370 | `CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifier` | 187 | 2 | whole name; shared classes; both lookups |
| 0x007066A0 | `CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifiersCoveringBodyArea` | 345 | 1 | whole name; shared classes; both lookups |
| 0x00706880 | `CTCHeroAttachableAppearanceModifiers::AddAppearanceModifier` | 202 | 2 | shared classes; both lookups |
| 0x00706950 | `CTCHeroAttachableAppearanceModifiers::AddAppearanceModifierWithReplace` | 446 | 1, 2 | shared classes; both lookups |
| 0x00706B50 | `CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierListWithCoversBodyAreaFlags` | 315 | 1, 2 | whole name; shared classes; both lookups, strong as at HEAD |
| 0x00706D10 | `CTCHeroAttachableAppearanceModifiers::CTCHeroAttachableAppearanceModifiers` | 226 | 1, 2 | shared class |
| 0x00706E00 | `CTCHeroAttachableAppearanceModifiers::~CTCHeroAttachableAppearanceModifiers` | 182 | 2, 3 | shared class |
| 0x00706EC0 | `CTCHeroAttachableAppearanceModifiers::Copy` | 46 | 2 | shared class |
| 0x00708600 | `vector<CModifierEntry>::erase` | 63 | 2 | whole name; local class templates give way to the shared STLport |
| 0x00709030 | `std::__uninitialized_copy<const vector<CModifierEntry>*, ..>` | 46 | 2 | name; local class templates give way to the shared STLport |
| 0x00709090 | `std::__copy<const vector<CModifierEntry>*, ..>` | 66 | 2 | name; local class templates give way to the shared STLport |
| 0x007092B0 | `vector<vector<CModifierEntry> >::_M_allocate_and_copy` | 78 | 2 | whole name; local class templates give way to the shared STLport |
| 0x007093C0 | `vector<vector<CModifierEntry> >::vector(size_type)` | 117 | 2 | whole name; local class templates give way to the shared STLport |
| 0x007094D0 | `std::_Destroy<vector<CModifierEntry>*>` | 41 | 2 | whole name; local class templates give way to the shared STLport |
| 0x00709510 | `vector<vector<CModifierEntry> >::_M_clear` | 57 | 2 | name; local class templates give way to the shared STLport |
| 0x00709580 | `vector<vector<CModifierEntry> >::~vector` | 57 | 2 | name; local class templates give way to the shared STLport |
| 0x00709660 | `vector<vector<CModifierEntry> >::operator=` | 278 | 2 | whole name; three copies were wrong |
| 0x00709970 | `CTCHeroAttachableAppearanceModifiers`, deleting destructor | 30 | 2, 3 | thin row of 0x00706E00 |
| 0x0070A570 | `CTCTextureDecal::PeekEngineDecals` | 518 | 1, 2, 3 | local class templates give way to the shared STLport; two copies were wrong |
| 0x0070A860 | `_Rb_tree::find`, map<long, CEngineTextureDecal> | 71 | 2 | member template of the tree; local class templates give way to the shared STLport |
| 0x0070AAF0 | `std::__uninitialized_fill_n<CEngineTextureDecal*, ..>` | 135 | joined (section 2) | whole name; joined (section 2) |
| 0x0070B240 | `vector<CEngineTextureDecal>::_M_insert_overflow` | 218 | 1 | whole name; two copies were wrong |
| 0x0070B350 | `vector<CEngineTextureDecal>::push_back` | 75 | 1 | local class templates give way to the shared STLport |
| 0x0075E460 | `CTCCameraPointScriptedSpline::EditUpdateInsert` | 91 | 1 | name (HEAD: InsertSample of a made-up class); shared classes |
| 0x0075E4C0 | `CTCCameraPointScriptedSpline::OnSerialseLeaf` | 2316 | joined (section 2) | shared classes; two copies are only declared now |
| 0x0075EF00 | `CKeyCamera::operator=` | 111 | 1 | the class is nested in CTCCameraPointScriptedSpline |
| 0x0075F0E0 | `std::__copy_backward<CKeyCamera*, ..>` | 72 | 1 | the same |
| 0x0075F130 | `std::__copy<CKeyCamera*, ..>` | 71 | joined (section 2) | name; local class templates give way to the shared STLport |
| 0x0075F180 | `CKeyCamera::CKeyCamera(position, direction, ..)` | 107 | 1 | the same |
| 0x0075F1F0 | `CKeyCamera::CKeyCamera(const CKeyCamera&)` | 122 | 1 | the same |
| 0x0075F3E0 | `std::__uninitialized_copy<CKeyCamera*, ..>` | 46 | 1, 2 | the same |
| 0x0075F860 | `vector<CKeyCamera>::_M_insert_overflow` | 283 | 1, 2 | the same |
| 0x0075FAA0 | `vector<CKeyCamera>::push_back` | 59 | 1 | name; local class templates give way to the shared STLport |
| 0x0075FAE0 | `vector<CKeyCamera>::insert` | 230 | 1 | the same |
| 0x00A495F0 | `CLipSyncSampleData::ReadFromFile` | 1261 | 3 | only its copies change |
| 0x00A4B020 | `vector<CLipSyncFrameData>::_M_fill_insert` | 300 | 2 | local class templates give way to the shared STLport; compiled with /Gr |
| 0x00A4B1D0 | `vector<CLipSyncFrameData>::resize(size_type)` | 36 | 3 | local class templates give way to the shared STLport; one copy was wrong; compiled with /Gr |
| 0x00B2E830 | `_Rb_tree::_M_lower_bound`, map<pair<long, long>, CEngineTextureMorph> | 53 | joined (section 2) | whole name; joined (section 2) |
| 0x00B2EF70 | `_Rb_tree::_M_create_node`, the same map | 64 | 1 | name; local class templates give way to the shared STLport |
| 0x00B2F5E0 | `map<pair<long, long>, CEngineTextureMorph>::operator[]` | 171 | 1 | whole name; one copy was wrong |
| 0x00BEF9C0 | `vector<pair<pair<long, long>, CEngineTextureDecal> >::push_back` | 87 | 1 | name; local class templates give way to the shared STLport |
| 0x00BEFBC0 | `CVectorMap<pair<long, long>, CEngineTextureDecal>::Insert` | 93 | 1 | name (HEAD: AddEntry of a made-up class); shared class |

**The village rows** use one text for each member of the six task lists: the bodies of `RemoveThingFromTask` and `RemoveThingFromTaskList` stand once in engine/CTCVillage.h, the predicate `CIsThingInvolvedWithTask` in its own new header.

**Names of HEAD that were wrong or made up,** among 51 that change: `OnReadFinished` of an `AutoTinyActiveFile` (0x005F9F37), `CLipSyncDataBank_0075e460::InsertSample` (0x0075E460), `CLandscapeBackgroundPatch_ScalarDeletingDestructor` (0x0065E935 and 0x00594F78), `IsListedNodeActive` (0x0065FF8E), `CEntryTable_00befbc0::AddEntry` (0x00BEFBC0), `CRetailTree_00b2ef70::BuyNode` (0x00B2EF70), `Forward_CForwarder` (0x005F8C0A) and eight more with the address in the name.

## 2. The rows that join, and one destructor

- **Three homes that rows of the kit call:** 0x005F847F, 0x0070AAF0, 0x00B2E830.
- **Ten rows whose copies differed from a home that has its real name now.** Step 6b compares every copy of such a name. 0x00660B5D, 0x00660BD8 and 0x00660C53 take the one body of `RemoveThingFromTask` from the shared header; the six `find_if` 0x0065F9E0, 0x0065FA0A, 0x0065FA34, 0x0065FA5E, 0x0065FA88 and 0x0065FAB2 call `ReleaseData` by its name in their copy of `__find_if`; 0x0075E4C0 only declares `_M_insert_overflow` of its two vectors.
- **0x0075F130 `std::__copy<CKeyCamera*, ..>`** calls `CKeyCamera::operator=` 0x0075EF00, whose class is nested now.
- **0x00594F78 is `CVirtualKeyboard`'s deleting destructor** (Ego_d.pdb and FableWin.pdb; it calls ~CVirtualKeyboard 0x00851720). Its file defined a free function with the made-up name of 0x0065E935, which has no address any more.
- **0x005F847F `std::__copy`** has the form with const sources, `<const CDefPointer<..>*, CDefPointer<..>*, int>`. Both live calls (0x005F9FBD, 0x005F9FDB) are the copy arms of `vector::operator=` 0x005F9F5A, whose STLport text passes `const_pointer`; the pair vector's `__copy` 0x005F8C63 has the same form. reloc_bindings.tsv has it already; the source had the other form.
- **0x0070AAF0 and 0x00B2E830** had HEAD's short names; the callers 0x0070B240 and 0x00B2F5E0 use the whole ones.
- **0x006E54D0 is `CLipSyncFrameData::~CLipSyncFrameData`** (Ego_d.pdb and FableWin.pdb). Its only caller, 0x00A4B020, destroys its local frame with it (call at 0x00A4B11C). HEAD called it `~vector<CLipSyncPhoneme>`; 0x006E53D0 and 0x006E5430 have the same bytes.

## 3. Shared headers

| Header | New switch | For | Readers with it off |
|---|---|---|---|
| engine/CTCHeroAttachableAppearanceModifiers.h | `.._ENTRY_CTOR` | constructor of `CModifierEntry` (FableWin.pdb), inline; the switches `.._EDIT` and `.._CMODIFIERENTRY_VISIBLE` that the rows use too are at HEAD already | 52, 0 differ |
| engine/CTCInventoryAbilities.h | `FABLE_RETAIL_CTCINVENTORYABILITIES_AVAILABLEDEFS` | two members, declared | 149, 0 differ |
| engine/CTCVillage.h | `FABLE_RETAIL_CTCVILLAGE_TASKLIST_MEMBERS` | three member templates, private, declared | 231, 0 differ |
| | `.._REMOVE_TASK_BODY`, `.._REMOVETHINGFROMTASKLIST_BODY` | the bodies of two of them | |
| engine/CEngineTextureMorph.h | `FABLE_RETAIL_CENGINETEXTUREMORPH_COPY_SIZE_BODY` | the copy of the copy constructor is its home's, 0x005BB9FA | 575, 0 differ |
| engine/CTCCameraPointScriptedSpline.h | `.._ONSERIALSELEAF` | `OnSerialseLeaf`, declared, and five inline members of `CKeyCamera` more visible or added (`SetEvent` and `SetAnimationSpeed`: FableWin.pdb, Ego_d.pdb) | 15, 0 differ |
| engine/CIsThingInvolvedWithTask.h | new file | class of Ego_r.pdb and FableWin.pdb | no reader outside the kit |

## 4. The tables

The kit takes these lines of rebuild/oracles/reloc_bindings.tsv away itself (TABLE_CHANGES.tsv); nothing is left for account A.

| Address | Name that goes | Name that stands there |
|---|---|---|
| 0x0065D507 | `??1?$CCountedPointer@VCVillageTaskPatrol@@@@QAE@XZ` | `?ReleaseData@?$CCountedPointer@VCVillageTaskPatrol@@@@QAEXXZ` |
| 0x0065D533 | `??1?$CCountedPointer@VCVillageTaskPickCrops@@@@QAE@XZ` | `?ReleaseData@?$CCountedPointer@VCVillageTaskPickCrops@@@@QAEXXZ` |
| 0x0065D5A0 | `??1?$CCountedPointer@VCVillageTaskHorn@@@@QAE@XZ` | `?ReleaseData@?$CCountedPointer@VCVillageTaskHorn@@@@QAEXXZ` |
| 0x0065DA6B | `??1?$CCountedPointer@VCVillageTaskBase@@@@QAE@XZ` | `?ReleaseData@?$CCountedPointer@VCVillageTaskBase@@@@QAEXXZ` |
| 0x006E54D0 | `??1?$vector@VCLipSyncPhoneme@@V?$allocator@VCLipSyncPhoneme@@@std@@@std@@QAE@XZ` | `??1CLipSyncFrameData@@QAE@XZ` |
| 0x00A49C60 | `??0CLipSyncFrameData@@QAE@ABV0@@Z` | `??0?$vector@VCLipSyncPhoneme@@V?$allocator@VCLipSyncPhoneme@@@std@@@std@@QAE@ABV01@@Z` |

Three of the names that go are right names of functions that no landed row has as its own. Landed rows hold copies of them, so NOHOME_BOOK.tsv books each at the address whose bytes and call targets the copies have; all twelve copies in rows outside the kit are equal there (orphan_check.py).

- The four destructors `??1?$CCountedPointer@..` are at 0x0065E1D6, 0x0065E219, 0x0065E2DB and 0x0065E684 (5 bytes each, a jump to `ReleaseData`).
- 0x00A49C60 is the copy constructor of `vector<CLipSyncPhoneme>`. That of CLipSyncFrameData is 0x00A4A870 (19 bytes), which calls it. 0x00A4A4F0 has the same bytes and belongs to `CArray<CLipSyncPhoneme>`.
- `~vector<CLipSyncPhoneme>` has the bytes of 0x006E54D0, 0x006E53D0 and 0x006E5430; which of them is its own body is not known.
- Homes that 0x0065B854 calls by their real names and that still have a made-up name of their own: 0x0065E5A4 (`std::find`), 0x006604D1, 0x00660505, 0x00660553, 0x0066056D, 0x006605BB and 0x00660FC9 (`list::push_back`). They are rows of later kits.

## 5. Evidence

On the built objects (stage of this kit, the objects of the LAND_BUILDER run):

- Against Fable.exe alone, every byte and the target of every relocation: exe.py 108 of 108 equal, retail.sh 108 EQUAL.
- LAND_PRE=1: KIT_C_NENGINE_1_PRECHECK_PASS; LAND_BUILDER=1: KIT_C_NENGINE_1_BUILDER_PASS (logs/land_check.log), 61 moves, 0 addresses gain a spelling outside; tests 108 rows, 0 not PASS (logs/kit_tests.log).
- Steps 7c and 7d on the objects of HEAD and of the build: 108 pass, 0 stop. Call targets: 576 references, 0 BAD, 6 to homes that still have a made-up name of their own.
- home_change.py --report: 108 measured, 17 changed, 91 unchanged.
- The booked names equal their addresses in every object of the kit (NOHOME_BOOK.tsv), and the 39 copies of the other three `~CCountedPointer` equal 0x0065E1D6, 0x0065E219 and 0x0065E684.

Before the build and by source:

- **Own functions against Fable.exe alone** (copiesonly.py --retail): 108 of 108 rows equal, all call targets proven (logs/retail.tsv).
- **Before the build, on trial objects at 06a2017d4c:** step 6b finds 0 clashes (logs/step6b.txt); 0 new local models; the 26 class tables of eight rows have the right function in every slot; 108 of 108 tests pass and none of the 101 new ones links without the object of its row; 998 rows read a changed header and none outside the kit gets another text; 576 call targets, 0 wrong, six of them in 0x0065B854 go to homes that still have a made-up name of their own (section 4); no used copy differs that was unused or absent at HEAD.
- **Pairs of HEAD in step 6b: eleven, on seven names** (logs/step6b.txt), with the same name, home, row and selections as at HEAD. They are the two lookups of the appearance modifiers: `GetSubDef<CAppearanceModifierDef>` pick-any in 0x00706370, 0x007066A0, 0x00706880 and 0x00706950 beside its strong home 0x0057FF92, and strong in 0x00706B50; `GetDef<CThingObjectDef>` strong in 0x00706B50 beside its pick-any home 0x0042B040. Another kit makes the lookup homes and their strong holders pick-any. The other five are in 0x0075E4C0: its four strong `Transfer` copies beside their pick-any homes, and the pick-any copy of `CKeyCamera::GetEvent` beside its strong home 0x0075C9B0. One copy outside the kit differs from a home that gets its name here: `CVectorMap<pair<long, long>, CEngineTextureDecal>::Insert` 0x00BEFBC0 in 0x00BECDE0, unused, the bytes of HEAD.
- **Seven class tables leave the object of 0x0065B854** (VT_GONE.tsv): those of `CIntelligentPointer<T>` for six T and of `CBaseIntelligentPointer`. HEAD's file expanded their constructors with wrong copies; the constructors are called now, as in Fable.exe. The rows of the deleting destructors, 0x004A9710, 0x004D6931, 0x0050F3A0, 0x0065D7BA, 0x0065E17C, 0x0065D863 and 0x00A01C50, emit the seven tables, each with the right slot (vtgate2.py).
- **Tests.** 101 rows have a new test that links the row's object; HEAD's tests held a model of the function in most cases. Each of the 98 from the first pass fills about 1 KB of the stack with 0x5B before the call, those of 0x0065F96D and 0x0065FFCA too, that of 0x00594F78 with 0x5A (not those of 0x0065E935, 0x0065E951 and 0x0065E96D, whose functions keep no value of their own on the stack), and compares results, every call in its order, and what is allocated and freed. Five of HEAD's tests ran the row's own object already (0x0065FA0A, 0x0065FA34, 0x0065FA88, 0x0065FAB2 and 0x00660B5D); all their cases are in the new ones: a task before the range, a `false` whose upper three bytes are set, the pointer released last. MODEL_TESTS.tsv lists the 7 rows that keep HEAD's test (section 6).
- **Error control of the 101 tests,** on the trial objects (logs/error_control.txt): each conditional jump of the own function was turned round once, one bit of the displacements or numbers was changed (stores, and in functions with few of them every field and number; in `test` and `and` always the number), and every store to memory was taken out once: 1,701 errors, 1,587 noticed. Each test notices at least one. The other 114 cannot matter at their place; the log gives the reason for each: a store that a later one overwrites (25), the address of a result or an empty tag that nobody reads (28), another number than 1 for `true` (12), a default value that saving never reads (13), and the rest one by one.

## 6. Left out, and not checked

- **0x005BBC4E, 0x005BBB7D and 0x005BACEC** (`operator[]`, `insert` and `_M_lower_bound` of `map<EClothingSuitPart, bool>`) stay as at HEAD, with short names. With its whole name 0x005BBC4E meets the copies in 0x005B76D1 and 0x005B8743, the two screens of the clothing inventory, which are 78 bytes long instead of 69 and are used. Each of these two rows has 14 more used copies that differ; they need a cure of their own first.

- The order of functions in a linked image.
- 0x005EE0E7, 0x0075EF00, 0x0075F0E0, 0x0075F180, 0x0075F1F0, 0x0075F3E0 and 0x00A495F0 keep HEAD's tests, which hold a model of the function: only names or copies change in them, their own code is HEAD's (swarm/copiesonly.py).

## Later

- **LATER_ROWS: engine/CAppearanceModifierDef.h, member `AppearanceType`.** The header has `long`; the PDB layout (ghidra_out/struct_layouts_egor.tsv, +88) has `EHeroAttachableAppearanceModifierType`. 0x00706950 needs a cast because of it. The type changes the text of every reader of the header, so it is a step of its own.

## Landing
- **Link order, one pair:** the copy in 0x00BECDE0 stands before its home 0x00BEFBC0 in link_order.txt (lines 40378 and 40431 at 8637904324), and both are pick-any after the kit; link.exe would keep the copy. The landing writes the pair:
  `python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/order_link.py --write 00befbc0:00becde0`
- Queue subject: `land: 108 rows of the ability, village, appearance, camera and decal code use the shared classes (C_NENGINE_1)`
- Body: `They were written on local models under stand-in names. They are instances of the shared STLport headers or use the shared classes now. No own function changes a byte.`
