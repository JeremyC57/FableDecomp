# C_SHARED_2A: the functions of the animation lists get their own names

Account C kit (second builder machine). 17 changed rows, three changed headers, one new header, no new row. Built with `respell_batch.py prep / build` at 21fc1e10c2, gated at 65e6ebb97d.

**On top: what needs reading**

- **0x0070E710, the constructor of `CAnimateThing`, changes because eleven rows take its file in.** Its object held the deleting destructor of `C3DAnimationBlendState` with 30 bytes; the home 0x004C3CD0 has 56. Cause: the file only declared the destructor of the class, so the deleting destructor called it. Both PDB files say that the compiler makes the destructor and the copy constructor of the class, and that a programmer wrote the default constructor. The row follows that now, with the switches that the landed 0x004C2DD0 uses for the same class: `C3DANIMATIONBLENDSTATE_GENERATED_SPECIALS_PASS23`, `.._TYPED_DATA`, `.._SHAREDDATA`, `CIVCOUNTEDPOINTER`, `CIVCOUNTEDPOINTER_FROM_RAW`, `DEF_CLASS_BASE` (each with `FABLE_RETAIL_` before it). No switch goes. The row's own function stays equal, and no copy in the object differs any more.
- **Four functions have 25 bytes and the same code, two have 37. The order of the functions tells them apart.** 0x0070B800 `~CAnimSet` and 0x0070B870 `std::_Destroy<CAnimSet>` have the same code; so have 0x0070B990 `~CDelayedAnimation` and 0x0070B9E0 `std::_Destroy<CDelayedAnimation>`. **The place of each class's deleting destructor decides:** the compiler puts the destructor before it and `_Destroy` behind it. The deleting destructors are 0x0070B830 and 0x0070B9B0, and each is the only function of its kind that has its class's code. Section 2 has the order and the count.
- **Eleven functions are thin rows of 0x0070E710, one is a thin row of 0x009A7B70.** The two `_Destroy` rows are explicit instantiations.
- **Eleven homes turn from strong to pick-any:** 0x0070B800, 0x0070B870, 0x0070B8F0, 0x0070B910, 0x0070B990, 0x0070B9E0, 0x0070BA00, 0x0070BA50, 0x0070BA70, 0x0070BD30, 0x009AC870. They are members of templates, functions made from templates, deleting destructors and two compiler-generated destructors, `~CAnimSet` 0x0070B800 and `~CDelayedAnimation` 0x0070B990, and one written constructor, 0x0070BD30 (these three: `HOME_CHANGE.tsv`).
- **0x0070BD30 `CAnimFromFileInfo::CAnimFromFileInfo` keeps its name and becomes pick-any.** The constructor stands in the class in the shared header, so the object of 0x0070E710 holds it at HEAD already, against a strong home. The thin rows would have brought the same clash ten times. It is an inline function of the header: the line table of FableWin.pdb puts it on line 223 of `animate_thing.hpp`. Ego_r.pdb agrees: `animate_thing.obj` has the member functions of the class that stand in the .cpp, but not this one. Nothing in Fable.exe refers to it, and 0x0070E710 has it expanded. In Fable.exe it does not stand with the functions of the lists but behind 0x0070BB80. Both PDB files mark it as written, not as compiler-generated.
- **0x0070B930, 0x0070EC30 and 0x0065A852 keep their names and lose their local classes.** The body of `~CCompleteAnimation` 0x0070B930 is now the one that the compiler makes from the shared class.
- **Headers.** 486 landed rows read the changed headers; the preprocessed text of none outside the kit changes, source or test.
  - `engine/EVillageStanceToHero.h`, new: the enumeration with the three enumerators of Ego_r.pdb and FableWin.pdb.
  - `engine/CVillageDef.h` includes it under the switch of the next line; without the switch it keeps its forward declaration (VC7.1) and empty enumeration (other compilers).
  - `engine/CTCVillage.h`: switch `FABLE_RETAIL_CTCVILLAGE_SETENEMYTOHEROSTATUS`, the private declaration and the type of `StanceToHero`. It stands in the class text that 0x0065A852 uses; the other class text of the file keeps every byte.
  - `engine/CAnimSet.h`: switch `FABLE_RETAIL_CANIMSET_CLEAR`, the declaration of `CAnimSet::Clear` 0x00711520.
- **One function has another name in our objects than in its landed row: 0x007119C0, `_M_insert_dispatch` of `list<CAnimSet>`.** 0x0070E710, 0x0070EC30 and the eleven thin rows hold their own copy of it under STLport's full name (with `std::` and the allocator). The landed row has a shorter spelling without them. The copy has the same 74 bytes and calls the same two functions, `malloc` 0x00BFEA0E and the copy constructor of `CAnimSet` 0x00710B80, and at every one of the places where our code calls it, Fable.exe calls 0x007119C0. At HEAD the object of 0x0070E710 has the same; the other rows bring 24 such calls: 12 in the copy constructor of `list<CAnimSet>`, 11 in the constructor of `CAnimateThing`, one in `ClearAllAnims`. C_SHARED_3 gives the row the full name.
- **Clean portable C++.** No assembler, no `volatile`. In 0x0065A852 the two `#pragma optimize` round the function (size mode on, and back to the mode of the command line) stand in `#ifdef _MSC_VER`.
- **Used copies that differ from their home: 2 at HEAD, 0 now, 0 new.** The other one: 0x0065A852 held `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound` compiled for size. Size mode stands only around the function now.

## 1. What changes, and why

**Problem.** The functions of the two animation lists stood under names such as `CActiveFile::OnReadFinished`, `CNavigatorQueue` or `CUnprovenRecord`, each with a small class of its own.

**Change.** Section "On top". No function changes a byte.

## 2. Evidence

- All 17 rows are equal to Fable.exe.
- Unwind rows of renamed parents: 0.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: 17 OK.
- Checks before the gate, with the kit applied at af1aa63090: pre-check PASS; step 4: 24 of 24 rows; step 4c: 76 references, 0 BAD, 2 calls whose name is not that of the home (listed at the top); step 4d: 17 rows, 0 differ; step 6b: exit code 0, 0 clashes; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- Behaviour tests, `logs/kit_tests.log`: 17 rows, 0 not PASS. Every row has a test that links its own object; 55 deliberate errors in copies of the objects, 53 caught (the other two: section 3).
- Class records of Ego_r.pdb and FableWin.pdb: the destructors of `CAnimSet`, `CCompleteAnimation`, `CDelayedAnimation` and `C3DAnimationBlendState` are compiler-generated.

**The order.** The compiler, given the shared classes, puts these functions out in this order and with these sizes. Fable.exe has them in the same order without a gap. Nothing refers to the functions marked "none".

| Address | Function | Bytes | Calls in Fable.exe | PDB files |
|---|---|---|---|---|
| 0x0070B800 | `CAnimSet::~CAnimSet` | 37 | none | Ego_r, FableWin |
| 0x0070B830 | deleting destructor of `CAnimSet` | 57 | none | none |
| 0x0070B870 | `std::_Destroy<CAnimSet>` | 37 | none | none |
| 0x0070B8A0 (not in the kit) | `std::_List_base<CAnimSet>::clear` | 80 | 23 | other library |
| 0x0070B8F0 | `std::_List_base<CAnimSet>::~_List_base` | 25 | none | none |
| 0x0070B910 | `std::list<CAnimSet>::~list` | 25 | none | FableWin |
| 0x0070B930 | `CCompleteAnimation::~CCompleteAnimation` | 89 | 0x0070BB57 | Ego_r, FableWin |
| 0x0070B990 | `CDelayedAnimation::~CDelayedAnimation` | 25 | none | FableWin |
| 0x0070B9B0 | deleting destructor of `CDelayedAnimation` | 45 | none | none |
| 0x0070B9E0 | `std::_Destroy<CDelayedAnimation>` | 25 | none | none |
| 0x0070BA00 | `std::_List_base<CDelayedAnimation>::clear` | 77 | 0x0070BA53 0x0070BA73 0x0070BB3E 0x0070EC55 | other library |
| 0x0070BA50 | `std::_List_base<CDelayedAnimation>::~_List_base` | 25 | none | none |
| 0x0070BA70 | `std::list<CDelayedAnimation>::~list` | 25 | none | FableWin |

The object of 0x0070E710 has all of them but the two `_Destroy`, because the shared list calls the destructor directly. A trial with STLport's own text of `clear`, which calls `_Destroy`, puts `_Destroy` behind the deleting destructor of its class.

**The count.** 138 functions of Fable.exe have the code of the 25-byte functions. They fall into 67 groups by the `clear` they call. 65 groups have two members, `~_List_base` and `~list`; the group of 0x0070BA00 is one of them. Two groups have four: that of 0x0070B8A0, and that of 0x00AEC840 (0x00AEB970, 0x00AEC910, 0x00AEC980, 0x00AEC9D0), which this kit does not touch. In the group of 0x0070B8A0 they are these two, and for the class whose only member is that list its destructor and its `_Destroy`. The 37 bytes of `~CAnimSet` stand at 0x0070B800 and 0x0070B870 only. 0x0070B830, 0x0070B930, 0x0070BA00 and 0x0070EC30 are each the only function with their code; of three functions with the code of 0x0070B9B0 it is the only one that calls 0x0070B8A0.

**The other rows.** 0x009AC870: deleting destructor of `CBankFileManager` (Ego_r.pdb), slot 0 of the class table 0x0129B018, calls `~CBankFileManager` 0x009A7B70. 0x0070EC30 `CAnimateThing::ClearAllAnims` and 0x0065A852 `CTCVillage::SetEnemyToHeroStatus`: names as at HEAD, in both PDB files.

**Used copies that this kit calls wrong, checked against the calls of Fable.exe:**

| Copy at HEAD | In the row | Fable.exe has there | Symbols of the name in the PDB files | Homes of the name |
|---|---|---|---|---|
| deleting destructor of `C3DAnimationBlendState` | 0x0070E710, through the class table that the constructor stores | slot 0 of the class table 0x01239838: 0x004C3CD0 | one | one, 0x004C3CD0 |
| `CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound` | 0x0065A852 | 0x0040F020, called at 0x0065A87B | two: const and not const | not const: 0x0040F020. Const: 0x004365B0 |

**Users of the old names.** The objects of all landed rows were read: the seven stand-in names for `clear` 0x0070B8A0 are used by 0x0070B8F0, 0x0070B910, 0x0070B930, 0x0070B990, 0x0070B9B0, 0x0070B9E0, 0x0070BA00 and 0x0070EC30, those for 0x0070BA00 by 0x0070BA50, 0x0070BA70 and 0x0070EC30. All are in the kit. Nobody uses the old names of the other rows. No landed row or test takes the file of 0x0070E710 in today.

## 3. Not checked, and open work

- **0x007119C0 and 0x00711E30** (`_M_insert_dispatch` of `list<CAnimSet>`, `_M_create_node` of `list<CDelayedAnimation>`) keep stand-in names. The objects of 0x0070E710 and 0x0070EC30 hold equal copies under the real names. A later kit takes them.
- **`CTCVillage::StanceToHero` stays an array of four bytes for every reader but 0x0065A852,** the only row that sets the switch.
- **Own forms of `EVillageStanceToHero`** stand in 0x004E850A, 0x004E82C7 (with a made-up enumerator `VILLAGE_STANCE_DEFAULT`), 0x004E854B and the test of 0x004E82C7. The same later kit.
- Two deliberate errors are not caught: in 0x0070E710 and 0x0070EC30, at the same place, a link of a list header is written to a wrong place, in a header that is written again and given back at once. Nothing can see it.
- The order of functions in a linked image.

- **Inlining keywords, each measured alone in 0x0065A852:** `FABLE_RETAIL_CTHING_GETTC_EXPANDED` (forceinline on `CThing::GetTC`) is needed: 111 bytes without it, not 156. It stays by the owner's rule in EXTRA_RULES; the row has its `// Inline-budget:` line. The marks in the branches of `FABLE_RETAIL_CTHING` and `FABLE_RETAIL_CTCVILLAGE` have no effect on it; they stand in shared headers and stay.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 1 copies. Each stands in the object at HEAD with the same bytes; what it does differently was not run. Nothing in the objects refers to them.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` | 0x004118C0 | 1: 0x0065A852 | none |

## Landing
- Queue subject: `land: the functions of the animation lists get their own names (C_SHARED_2A)`
- Body: `Destructors, clear and _Destroy of two animation lists stood under names such as OnReadFinished. Their order in Fable.exe is the order in which the compiler makes them. CAnimateThing's constructor no longer holds a wrong copy of a deleting destructor. 17 rows change, three headers and a new one. No function changes a byte.`
