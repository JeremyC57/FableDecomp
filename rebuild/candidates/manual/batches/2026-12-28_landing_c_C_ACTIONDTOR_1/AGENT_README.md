# C_ACTIONDTOR_1: 13 rows only declare the deleter of CAction, whose deleting destructor gets its own name

Account C kit (second builder machine). 14 changed rows, no changed header, no new row. Built with `respell_batch.py prep / build` at 21fc1e10c2, gated at 8cec4f35e9.

**On top: what needs reading**

- **0x00428D39 gets its name,** `NUISystem::CAction`'s deleting destructor, `??_GCAction@NUISystem@@QAEPAXI@Z` (FableWin.pdb and Ego_d.pdb). It stood under `VecDel`, a name that several functions with other code have. Nothing in Fable.exe refers to it. Its home turns from strong to pick-any with that, as for every deleting destructor that the compiler makes; home_change.py lists it (NODUPLICATES to ANY, no line in HOME_CHANGE.tsv needed) and ends with exit code 0.
- **13 rows lose copies that did something else than Fable.exe.** They keep a new `CAction` in a `CCountedPointer`, and the address of `CCountedPointer<CAction>::DeleteData` 0x00429F43 is stored in its count block. Their objects brought a copy of `DeleteData` along. In twelve of them it freed the two lists of the action and never ran `~CAction` 0x0053FD00, which deletes the parameters first; in 0x0055B040 it called `~CAction` and differed only by build mode (23 bytes against 21).
- **The cure is one line in each row, a landed switch:** `FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY` of `engine/CCountedPointer.h`. No header changes. With it `DeleteData` is only declared. The copies of `DeleteData`, of the deleting destructor and of `~CAction` leave the 13 objects, and no other copy comes. The rows' own functions stay equal.
- **0x00549B20 and 0x0054B4B0 lose a second line,** the switch `FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE`, which put `__declspec(noinline)` on STLport's `_M_insert_overflow`. Measured alone: without the switch, with the plain body, both rows stay equal (1079 and 1381 bytes), and their whole objects stay the same, function by function. It was not needed.
- **Inlining keywords of the changed rows, each measured alone.** `FABLE_RETAIL_CTHING_GETTC_EXPANDED` (forceinline on `CThing::GetTC`) is needed in 0x006096E0, 0x00622A00, 0x00626110 and 0x00626750: with plain `inline` they have 12800, 845, 1545 and 1713 bytes, not 12832, 877, 1596 and 1771. It stays by the owner's rule in EXTRA_RULES for `GetTC` and the like; each row has its `// Inline-budget:` line now. Because of that rule no inlining flag was searched for. `FABLE_RETAIL_STLP_MAP_COPY_OUTOFLINE` in 0x006096E0 is a declaration without a keyword.
- **Nine double definitions end.** 0x00428B10, `DeleteData` for `CComponent`, is a strong function. At HEAD nine of the rows (0x00601310, 0x006096E0, 0x0060C900, 0x0060EEB0, 0x0061B610, 0x0061E6D0, 0x00622A00, 0x00626110, 0x00626750) hold a pick-any copy of the same name, equal to it. A plain link of any of them with the home reports the name twice (LNK2005). The copies are gone now.
- **Why declaring it is right in each row:** nothing in these rows calls `DeleteData`. Fable.exe stores the address of the landed function: 0x00429F43 in all 13 rows, 0x00428B10 in nine as well, at the places of the table in section 2. In ten rows the row's own function does it for `CAction`, in the other three the constructor of the pointer, 0x0042AA29, does it, called by the row (0x00558E10, 0x0055B040) or reached through `ConstructQuestList` 0x0061B610 (0x00622A00).
- **What a link needs:** the 13 objects refer to `DeleteData` for `CAction`, home 0x00429F43 (pick-any), and nine of them also for `CComponent`, home 0x00428B10 (strong). Both rows are landed under exactly these names. The deleting destructor of `CAction` is no longer named in the 13 objects.
- **The own functions of the 13 rows are not run from their objects by the tests of this kit.** They keep their landed tests, which hold the logic only. Class, callees and own function of these rows do not change, only copies leave. Their own functions are proven by bytes and references alone.
- **Three calls use another name than the landed row they reach, as at HEAD.** 0x006096E0 calls `find` of the map from `CHeroLogBookEntry::ECategory` to `CComponent*` at 0x00615820, 0x0060C900 and 0x0060EEB0 call `vector<CRegion>::push_back` at 0x0051D200. Fable.exe calls the same addresses. The two landed rows stand under stand-in names (`CUnprovenKey_00615820`, `PushBack_CRegion_0051d200`). The kit does not change these calls; naming the two rows is open work.
- **Clean portable C++.** No assembler, no `volatile`. In 0x00428D39 the `#pragma optimize("s", on)` stands in `#ifdef _MSC_VER`. The pragmas of the other rows are those of HEAD.
- **Used copies that differ from their home: 127 at HEAD, 112 now, 0 new.** One goes in each of the 13 rows, and two more in 0x00558E10. The kit does not clean the rows. `logs/OPEN_COPIES.tsv` lists the others.

## 1. What changes, and why

**Problem.** A link that took one of the twelve copies of `DeleteData` would leak the parameters of every action that a counted pointer deletes.

**Change.** Section "On top". No row's own function changes a byte.

## 2. Evidence

- `CAction` has a written destructor in all three PDB files (`??1CAction@NUISystem@@QAE@XZ`). 0x00428D39 calls it, 0x0053FD00, then `operator delete` when bit 0 of the flags is set.
- All 14 rows are equal to Fable.exe.
- Unwind rows of renamed parents: 0.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 7 OK, 7 BETTER.
- Checks before the gate, with the kit applied at af1aa63090: pre-check PASS; step 4: 14 of 14 rows; step 4c: 2,865 references, 0 BAD, 3 calls whose name is not that of the home (listed at the top); step 4d: 14 rows, 0 differ; step 6b: exit code 0, 0 clashes, 15 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 14 rows, 0 not PASS. 0x00428D39 has a new test that links the row's own object; 3 deliberate errors in a copy of its object, 3 caught.

**Every used copy that this kit removes, checked against the calls of Fable.exe:**

| Copy at HEAD | In the rows | Fable.exe has there | Symbols of the name in the PDB files | Homes of the name |
|---|---|---|---|---|
| `CCountedPointer<CAction>::DeleteData` | all 13 | the address 0x00429F43, stored and not called | one | one, 0x00429F43 |
| `std::_List_base<CActionParam*>::~_List_base` and `std::_List_base<long>::~_List_base` | 0x00558E10, inside its copy of `~CAction` | no call: the row does not destroy a list there | none, the PDB files use another library | 0x0042AB1C, 0x0042AB73 |

**Where Fable.exe stores the two addresses.** Followed from the row's own function through the addresses in its code; the first place is given, places inside other functions that the row calls are left out where the row has one of its own.

| Row | stores 0x00429F43 (`CAction`) at | stores 0x00428B10 (`CComponent`) at |
|---|---|---|
| 0x00549B20 | 0x00549EB8 | no use |
| 0x0054B4B0 | 0x0054B652 | no use |
| 0x00558E10 | by the constructor of the pointer 0x0042AA29, at 0x0042AA4D | no use |
| 0x0055B040 | by the constructor of the pointer 0x0042AA29, at 0x0042AA4D | no use |
| 0x00601310 | 0x0060140B and 15 more | 0x00602740 and 1 more |
| 0x006096E0 | 0x00609824 and 12 more | by the constructor of the pointer 0x00429C15, at 0x00429C39 |
| 0x0060C900 | 0x0060D9C5 and 1 more | 0x0060D0B9 and 13 more |
| 0x0060EEB0 | 0x00610245 and 2 more | 0x0060F67B and 15 more |
| 0x0061B610 | 0x0061BD34 and 3 more | 0x0061B675 and 13 more |
| 0x0061E6D0 | 0x0061EE54 and 3 more | 0x0061EA08 and 12 more |
| 0x00622A00 | by the constructor of the pointer 0x0042AA29, at 0x0042AA4D | by the constructor of the pointer 0x00429C15, at 0x00429C39 |
| 0x00626110 | 0x00626571 | 0x006262F5 |
| 0x00626750 | 0x00626B62 and 1 more | 0x00626848 and 1 more |

 The other copies that leave had no use of their own: the deleting destructor of `CAction` and `~CAction` stood behind `DeleteData`, and `DeleteData` for `CComponent` (nine rows) was equal to its home 0x00428B10.

**Used copies that differ, per row** (HEAD, now):

| Row | 0x00549B20 | 0x0054B4B0 | 0x00558E10 | 0x0055B040 | 0x00601310 | 0x006096E0 | 0x0060C900 | 0x0060EEB0 | 0x0061B610 | 0x0061E6D0 | 0x00622A00 | 0x00626110 | 0x00626750 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| HEAD | 8 | 8 | 4 | 3 | 6 | 13 | 12 | 12 | 15 | 13 | 17 | 9 | 7 |
| now | 7 | 7 | 1 | 2 | 5 | 12 | 11 | 11 | 14 | 12 | 16 | 8 | 6 |

They belong to 33 homes; those with most rows: 0x0042AB1C (9), 0x0042AB73 (9), 0x0042AA29 (8), 0x0041C88F (7), 0x00429C15 (6), 0x0042BE50 (6).

## 3. Not checked, and open work

- **Double definitions that stay as at HEAD.** `ConstructQuestList` 0x0061B610 is strong in its own row and in 0x00622A00, which holds the landed text a second time on purpose (its header says why); `ConstructQuestListPC` 0x0061E6D0 is strong in its own row, and 0x006224C0, not in this kit, has a pick-any copy. The kit changes none of these definitions.

- **The 112 used copies of `logs/OPEN_COPIES.tsv`.** Its columns: row, symbol, home, sizes, first difference, kind, and whether the row's own function reaches the copy. "Build mode only" means: the same text gives the bytes of the home when the file is compiled with other optimisation flags (tried: `/O1`, `/O1 /Oy-`, `/O2 /Oy-`, `/O2 /Oy`). 87 are of that kind, 25 are not; for these the flags alone do not give the bytes of the home, and what they do differently was not run. The own function reaches 72, 40 are used by another copy only.
- **0x0053E880, the deleting destructor of `list<long>`, waits together with 0x0053E4E0 `~CMenuEntry`.** The copy in 0x0053E4E0 calls `~list` where the home calls `~_List_base`; that looks like a list destructor that is declared where the shared header has it expanded; the cure comes first. An order pair in `link_order.txt` is inserted by account A on request, only for a copy that cannot be cured, with the emulator's result; today the row stands before the home. Three cures were tried in 0x0053E4E0:
  - size mode at the end of the file: its own function has 453 bytes instead of 606;
  - no specialisation of `~_List_base<long>`: function and copy are equal and the copy calls the right function, but a copy of 0x0042AB73 with other bytes comes, 62 against 23;
  - a specialisation of `~list<long>` beside it: the copy has 82 bytes instead of 30.
- `VecDel` still stands on other functions (`SHARED_NAMES.tsv`).
- The order of functions in a linked image.

- **Keywords in shared headers that have no effect on any own function of these rows:** the forceinline marks in the branches of `FABLE_RETAIL_C2DVECTOR`, `_CTHING`, `_STLP_ALLOC_PROXY_REBIND` (whole objects the same without them), `_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE` and `_CDEFPOINTER_SETDYNAMICCAST_REREAD` (one or two copies in the object change). Many other rows read them; the kit changes no header.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 339 copies. Each stands in the object at HEAD with the same bytes; what it does differently was not run. 112 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 227.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??0?$CCountedPointer@VCAction@NUISystem@@@@QAE@PAVCAction@NUISystem@@@Z` | 0x0042AA29 | 13: 0x00549B20 0x0054B4B0 0x00558E10 0x0055B040 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | 0x00549B20 0x0054B4B0 0x00558E10 0x0055B040 0x006096E0 0x0061B610 0x0061E6D0 0x00622A00 |
| `??0?$_List_base@JV?$allocator@J@std@@@std@@QAE@ABV?$allocator@J@1@@Z` | 0x0042AB58 | 11: 0x00549B20 0x0054B4B0 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | none |
| `??0?$_List_base@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE@ABV?$allocator@PAVCActionParam@NUISystem@@@1@@Z` | 0x0042AB01 | 11: 0x00549B20 0x0054B4B0 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | none |
| `??0CAction@NUISystem@@QAE@XZ` | 0x0042BE50 | 11: 0x00549B20 0x0054B4B0 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | 0x00549B20 0x0054B4B0 0x006096E0 0x0061B610 0x0061E6D0 0x00622A00 |
| `??1?$CCountedPointer@VCAction@NUISystem@@@@QAE@XZ` | 0x00429B72 | 13: 0x00549B20 0x0054B4B0 0x00558E10 0x0055B040 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | 0x006096E0 |
| `??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ` | 0x0042AB73 | 11: 0x00549B20 0x0054B4B0 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | 0x00549B20 0x0054B4B0 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 |
| `??1?$_List_base@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE@XZ` | 0x0042AB1C | 11: 0x00549B20 0x0054B4B0 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | 0x00549B20 0x0054B4B0 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 |
| `??_GCActionParam@NUISystem@@UAEPAXI@Z` | 0x0041C88F | 7: 0x00549B20 0x0054B4B0 0x0055B040 0x00601310 0x006096E0 0x00626110 0x00626750 | 0x00549B20 0x0054B4B0 0x0055B040 0x00601310 0x006096E0 0x00626110 0x00626750 |
| `??_GCActionParamSLONG@NUISystem@@UAEPAXI@Z` | 0x0047CEBD | 4: 0x00549B20 0x0054B4B0 0x00626110 0x00626750 | 0x00549B20 0x0054B4B0 0x00626110 0x00626750 |
| `?_M_create_node@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@IAEPAU?$_List_node@PAVCActionParam@NUISystem@@@2@ABQAVCActionParam@NUISystem@@@Z` | 0x00429FBE | 10: 0x00549B20 0x0054B4B0 0x0055B040 0x00601310 0x006096E0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | none |
| `?_M_insert_overflow@?$vector@V?$CCountedPointer@VCAction@NUISystem@@@@V?$allocator@V?$CCountedPointer@VCAction@NUISystem@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VCAction@NUISystem@@@@ABV3@ABU__false_type@2@I_N@Z` | 0x0054A2A0 | 2: 0x00549B20 0x0054B4B0 | 0x00549B20 0x0054B4B0 |
| `?clear@?$_List_base@JV?$allocator@J@std@@@std@@QAEXXZ` | 0x0042A168 | 11: 0x00549B20 0x0054B4B0 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | 0x00626110 0x00626750 |
| `?clear@?$_List_base@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAEXXZ` | 0x0042A141 | 11: 0x00549B20 0x0054B4B0 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | 0x00626110 0x00626750 |
| `?insert@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCActionParam@NUISystem@@U?$_Nonconst_traits@PAVCActionParam@NUISystem@@@std@@@2@U32@ABQAVCActionParam@NUISystem@@@Z` | 0x0042AADC | 10: 0x00549B20 0x0054B4B0 0x0055B040 0x00601310 0x006096E0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | none |
| `?push_back@?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAEXABQAVCActionParam@NUISystem@@@Z` | 0x0042B646 | 10: 0x00549B20 0x0054B4B0 0x0055B040 0x00601310 0x006096E0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | none |
| `??0?$CCountedPointer@VCComponent@NUISystem@@@@QAE@PAVCComponent@NUISystem@@@Z` | 0x00429C15 | 9: 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | 0x006096E0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 |
| `??1?$CCountedPointer@VCComponent@NUISystem@@@@QAE@XZ` | 0x00429C53 | 9: 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 0x00626750 | 0x00601310 0x00626110 0x00626750 |
| `??_GCActionParamULONG@NUISystem@@UAEPAXI@Z` | 0x0041C8C5 | 2: 0x00601310 0x006096E0 | 0x00601310 0x006096E0 |
| `?ReleaseData@?$CCountedPointer@VCAction@NUISystem@@@@QAEXXZ` | 0x00429160 | 7: 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `?ReleaseData@?$CCountedPointer@VCComponent@NUISystem@@@@QAEXXZ` | 0x004291DE | 7: 0x00601310 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `??$SetStaticCast@VCComponent@NUISystem@@@?$CCountedPointer@VCMesh@NUISystem@@@@QAEXABV?$CCountedPointer@VCComponent@NUISystem@@@@@Z` | 0x0042A2B9 | 1: 0x006096E0 | none |
| `??$SetStaticCast@VCComponent@NUISystem@@@?$CCountedPointer@VCText@NUISystem@@@@QAEXABV?$CCountedPointer@VCComponent@NUISystem@@@@@Z` | 0x0042A2CA | 4: 0x006096E0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `??1?$CDefPointer@VCDefClassBase@@@@QAE@XZ` | 0x0048550C | 1: 0x006096E0 | none |
| `??A?$map@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@U?$less@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@std@@V?$allocator@U?$pair@$$CBW4ECategory@CHeroLogBookEntry@CHeroLogBook@@PAVCComponent@NUISystem@@@std@@@7@@std@@QAEAAPAVCComponent@NUISystem@@ABW4ECategory@CHeroLogBookEntry@CHeroLogBook@@@Z` | 0x00618BE0 | 1: 0x006096E0 | 0x006096E0 |
| `??_GCAnimFilterBase@@UAEPAXI@Z` | 0x0041CCE4 | 1: 0x006096E0 | 0x006096E0 |
| `??_GCAnimFilterNoGroup@@UAEPAXI@Z` | 0x00429A45 | 1: 0x006096E0 | 0x006096E0 |
| `?Release@?$CDefPointer@VCDefClassBase@@@@QAEXXZ` | 0x00485033 | 1: 0x006096E0 | none |
| `?ReleaseData@?$CCountedPointer@VCMesh@NUISystem@@@@QAEXXZ` | 0x00429230 | 1: 0x006096E0 | none |
| `?ReleaseData@?$CCountedPointer@VCText@NUISystem@@@@QAEXXZ` | 0x0042925C | 4: 0x006096E0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `?Reset@?$CCountedPointer@VCComponent@NUISystem@@@@QAEXPAVCComponent@NUISystem@@@Z` | 0x00429C6F | 6: 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | 0x006096E0 0x0060C900 0x0060EEB0 |
| `?ShareData@?$CCountedPointer@VCMesh@NUISystem@@@@QAEXPAVCMesh@NUISystem@@PAVCCPPointerInfo@@@Z` | 0x0042943A | 1: 0x006096E0 | none |
| `?ShareData@?$CCountedPointer@VCText@NUISystem@@@@QAEXPAVCText@NUISystem@@PAVCCPPointerInfo@@@Z` | 0x00429460 | 4: 0x006096E0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` | 0x004292C0 | 7: 0x006096E0 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 0x00626110 | 0x00626110 |
| `?push_back@?$vector@JV?$allocator@J@std@@@std@@QAEXABJ@Z` | 0x00485FF3 | 1: 0x006096E0 | none |
| `??$SetStaticCast@VCComponent@NUISystem@@@?$CCountedPointer@VCList@NUISystem@@@@QAEXABV?$CCountedPointer@VCComponent@NUISystem@@@@@Z` | 0x0042A2DB | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `??0?$pair@$$CBKVCUIState@NUISystem@@@std@@QAE@ABKABVCUIState@NUISystem@@@Z` | 0x0042AA96 | 2: 0x0060C900 0x0060EEB0 | none |
| `??0CUIState@NUISystem@@QAE@ABV01@@Z` | 0x00429E29 | 2: 0x0060C900 0x0060EEB0 | 0x0060C900 0x0060EEB0 |
| `??1?$CCountedPointer@VCList@NUISystem@@@@QAE@XZ` | 0x00429D8E | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `??A?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAEAAVCUIState@NUISystem@@ABK@Z` | 0x0042D5B1 | 2: 0x0060C900 0x0060EEB0 | 0x0060C900 0x0060EEB0 |
| `??E?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAEAAU01@XZ` | 0x00429CFB | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 |
| `?CreateMapMarkers@CTCInventoryMap@@QAEXPAVCComponent@NUISystem@@AAV?$vector@VCRegion@@V?$allocator@VCRegion@@@std@@@std@@@Z` | 0x005FF190 | 2: 0x0060C900 0x0060EEB0 | 0x0060C900 0x0060EEB0 |
| `?ReleaseData@?$CCountedPointer@VCList@NUISystem@@@@QAEXXZ` | 0x00429288 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `?ShareData@?$CCountedPointer@VCList@NUISystem@@@@QAEXPAVCList@NUISystem@@PAVCCPPointerInfo@@@Z` | 0x00429486 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `?_M_create_node@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@ABU?$pair@$$CBKVCUIState@NUISystem@@@2@@Z` | 0x0042BDF0 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `?_M_create_node@?$list@JV?$allocator@J@std@@@std@@IAEPAU?$_List_node@J@2@ABJ@Z` | 0x00429FE3 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` | 0x004294E2 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `?_M_insert@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBKVCUIState@NUISystem@@@2@0@Z` | 0x0042CB08 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 |
| `?_M_insert_overflow@?$vector@VCRegion@@V?$allocator@VCRegion@@@std@@@std@@IAEXPAVCRegion@@ABV3@ABU__false_type@2@I_N@Z` | 0x0051CF10 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 |
| `?insert@?$list@JV?$allocator@J@std@@@std@@QAE?AU?$_List_iterator@JU?$_Nonconst_traits@J@std@@@2@U32@ABJ@Z` | 0x0042AB33 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `?insert@?$map@KVCUIState@NUISystem@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBKVCUIState@NUISystem@@@2@@Z` | 0x0042D4D3 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `?insert_unique@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBKVCUIState@NUISystem@@@2@@Z` | 0x0042D2C6 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 |
| `?insert_unique@?$_Rb_tree@KU?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Select1st@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBKVCUIState@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBKVCUIState@NUISystem@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBKVCUIState@NUISystem@@@2@@Z` | 0x0042CEE3 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 |
| `?push_back@?$list@JV?$allocator@J@std@@@std@@QAEXABJ@Z` | 0x0042B687 | 5: 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `??$_M_insert_dispatch@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Const_traits@PAVCComponent@NUISystem@@@std@@@std@@@?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEXU?$_List_iterator@PAVCComponent@NUISystem@@U?$_Nonconst_traits@PAVCComponent@NUISystem@@@std@@@1@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Const_traits@PAVCComponent@NUISystem@@@std@@@1@1ABU__false_type@1@@Z` | 0x0042B4C3 | 2: 0x0061B610 0x00622A00 | 0x0061B610 0x00622A00 |
| `??$insert@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Const_traits@PAVCComponent@NUISystem@@@std@@@std@@@?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEXU?$_List_iterator@PAVCComponent@NUISystem@@U?$_Nonconst_traits@PAVCComponent@NUISystem@@@std@@@1@U?$_List_iterator@PAVCComponent@NUISystem@@U?$_Const_traits@PAVCComponent@NUISystem@@@std@@@1@1@Z` | 0x0042B945 | 2: 0x0061B610 0x00622A00 | none |
| `??0?$_List_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@ABV?$allocator@PAVCComponent@NUISystem@@@1@@Z` | 0x0042ABAF | 2: 0x0061B610 0x00622A00 | none |
| `??0?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@ABV01@@Z` | 0x0042BF06 | 2: 0x0061B610 0x00622A00 | none |
| `??0?$map@VCCharString@@VC2DVector@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VC2DVector@@@std@@@4@@std@@QAE@ABV01@@Z` | 0x00518E80 | 3: 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `??0CDeletion@NUISystem@@QAE@ABV01@@Z` | 0x0042CD84 | 2: 0x0061B610 0x00622A00 | none |
| `??0CDeletion@NUISystem@@QAE@XZ` | 0x0042BED4 | 2: 0x0061B610 0x00622A00 | none |
| `??0CRegion@@QAE@ABV0@@Z` | 0x0051A900 | 3: 0x0061B610 0x0061E6D0 0x00622A00 | 0x0061B610 0x0061E6D0 0x00622A00 |
| `??1?$CCountedPointer@VCGraphicDataBank@@@@QAE@XZ` | 0x004194B5 | 3: 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `??1?$_List_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@XZ` | 0x0042ABCA | 2: 0x0061B610 0x00622A00 | 0x0061B610 0x00622A00 |
| `?ReleaseData@?$CCountedPointer@VCGraphicDataBank@@@@QAEXXZ` | 0x00419108 | 3: 0x0061B610 0x0061E6D0 0x00622A00 | none |
| `?_M_create_node@?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@IAEPAU?$_List_node@PAVCComponent@NUISystem@@@2@ABQAVCComponent@NUISystem@@@Z` | 0x0042A008 | 2: 0x0061B610 0x00622A00 | none |
| `?_M_insert_overflow@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@IAEXPAV?$CIntelligentPointer@VCThing@@@@ABV3@ABU__false_type@2@I_N@Z` | 0x004AC940 | 3: 0x0061B610 0x0061E6D0 0x00622A00 | 0x0061B610 0x0061E6D0 0x00622A00 |
| `?clear@?$_List_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEXXZ` | 0x0042A18F | 2: 0x0061B610 0x00622A00 | none |
| `?insert@?$list@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE?AU?$_List_iterator@PAVCComponent@NUISystem@@U?$_Nonconst_traits@PAVCComponent@NUISystem@@@std@@@2@U32@ABQAVCComponent@NUISystem@@@Z` | 0x0042AB8A | 2: 0x0061B610 0x00622A00 | none |
| `??$__copy@PAV?$CIntelligentPointer@VCThing@@@@PAV1@H@std@@YIPAV?$CIntelligentPointer@VCThing@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z` | 0x004AA610 | 1: 0x00622A00 | none |
| `??4?$CIntelligentPointer@VCThing@@@@QAEAAV0@ABV0@@Z` | 0x004A9760 | 1: 0x00622A00 | none |
| `?_M_insert_overflow@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@IAEXPAPAVCComponent@NUISystem@@ABQAV34@ABU__true_type@2@I_N@Z` | 0x00485DBC | 1: 0x00622A00 | 0x00622A00 |
| `?erase@?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAEPAV?$CIntelligentPointer@VCThing@@@@PAV3@0@Z` | 0x004AC0F0 | 1: 0x00622A00 | 0x00622A00 |
| `?push_back@?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAEXABQAVCComponent@NUISystem@@@Z` | 0x00486024 | 1: 0x00622A00 | none |
| `??A?$map@JPAVCComponent@NUISystem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@4@@std@@QAEAAPAVCComponent@NUISystem@@ABJ@Z` | 0x005949C3 | 1: 0x00626110 | 0x00626110 |
| `?insert@?$map@JPAVCComponent@NUISystem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJPAVCComponent@NUISystem@@@std@@@2@@2@U32@ABU?$pair@$$CBJPAVCComponent@NUISystem@@@2@@Z` | 0x00594821 | 1: 0x00626110 | none |

## Landing
- Queue subject: `land: 13 rows only declare the deleter of CAction, whose deleting destructor gets its own name (C_ACTIONDTOR_1)`
- Body: `Twelve objects held a deleter that never ran the destructor of CAction, so the parameters of an action would have leaked. The rows only declare it now; the home is 0x00429F43. 14 rows change, no header. No row's own function changes a byte.`
