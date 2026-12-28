# C_MINIEXIT_1: the map markers' exit names (0x0064DD9A) use FableWin's GetTCOfLeafType and bring no differing copy; two searches and the pair's functions come from the shared headers

Account C link-first kit, 9 rows in two families: **exits** (0x0064DD9A 0x00518DC0 0x00617CA0 0x00618E60) and **pair** (0x0065470C 0x00654DD4 0x00654EB6 0x00655828 0x00656837), the functions of `pair<C3DVector, CCharString>` and its vector that 0x0064DD9A uses. No shared header changed, two names.

**On top.**

- 0x0064DD9A holds 16 copies at HEAD that differ from their homes; its object refers to 13 of them. In this kit it holds none.
- 0x00656837 keeps one differing copy, the pair's scalar deleting destructor: see "Copies that differ".
- Two explicit inline specializations of templates, with the templates' own text, only to give them another setting than the end of the file: the pair's constructor in 0x0064DD9A and `__destroy_aux` in 0x00656837. Both come out pick-any with the bytes of their homes.
- All 9 tests link the row's object.

**Rows with real source changes:** all but 0x00518DC0, where one switch changes. 0x0064DD9A keeps its function's text; what changes are the switches and the settings round it.

## Exits

**What was wrong.**

- 0x0064DD9A used the older body of `CThing::GetTCOfLeafType<T>` in engine/CThing.h and `#pragma optimize("s", on)` before its includes. So every header function and every template in the object was compiled for size. In Fable.exe only the function itself, push_back, erase and the pair's constructor are.
- 0x00617CA0 and 0x00618E60 stood on local classes, with the made-up class `CThingSearchToolsMethods` and the made-up container `CResultList` in their names.

**The rule behind it.** VC7.1 compiles every instance of a template with the `optimize` setting at the end of the file, wherever it is used or instantiated. An inline function that is no template takes the setting at its definition. An explicit specialization takes the setting at its definition too.

**What to read.** 0x0064DD9A:

- `#pragma optimize("s", on)` stands behind the includes and is taken back after the function. The filter's operator, both searches, the list's base, PeekTCDriver, LowerBound and the bitset test get the default setting that their homes have.
- push_back 0x00656EF2 and erase 0x00656837 are only declared (FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE, FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE).
- HasTC in PeekTC is expanded by force (FABLE_RETAIL_CTHING_HASTC_FORCEINLINE): Fable.exe calls `bitset<274>::test` itself at 0x0064DF03. Plain inline leaves a call of HasTC, 579 bytes for 580. The Inline-budget line names it.
- The pair's constructor 0x0065470C is compiled for size in Fable.exe, and the function must see its body: without it the own function differs. So it is specialized under the size setting.

0x00617CA0 and 0x00618E60 are thin rows of 0x0064DD9A. 0x00518DC0 takes FABLE_RETAIL_CTHING_GETTCOFLEAFTYPE_HASTC in place of the older switch.

## Pair

**What was wrong.** Each of the five rows had `C3DVector`, `CCharString`, `pair` and a piece of STLport written out.

**What to read.**

- 0x0065470C and 0x00654DD4: explicit instantiations of the pair's two constructors under the size setting.
- 0x00655828: explicit instantiation of `__copy`. Its object holds the pair's operator= 0x00654EB6, which is a thin row of it.
- 0x00656837: explicit instantiation of `vector<...>::erase(first, last)`, with `__destroy_aux` 0x00440BD0 specialized under the default setting that its home has. Tried before that:

| form of `__destroy_aux` | result |
|---|---|
| the header's own text, its instantiation before or after the size setting or at the end | erase equal, `__destroy_aux` 29 bytes, home 36 |
| the same with the default setting back at the end | erase differs, 57 bytes for 55; so do `__copy` and operator= |
| only declared | erase 55 bytes, but `lea eax, [ebp + 0Fh]` in place of `lea eax, [ebp + 0Bh]` at 0x00656857 |
| `template<> inline __declspec(noinline)`, taken | both equal |

## Names

| Address | New | Old |
|---|---|---|
| 0x00617CA0 | `CThingSearchTools::GetAllThings<CThing, list<const CThing*>, CThingFilter_HasTC>(...) const` | the same function name on `CThingSearchToolsMethods`, container `CResultList` |
| 0x00618E60 | `CThingSearchTools::GetAllThings<CThing, list<const CThing*>, CThingFilter_HasTCOfLeafType<CTCActionUseScriptedHook> >(...) const` | the same |

- Both new names are in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
- The five names of the pair do not change. No PDB lists them, because the PDB builds use another STL; the names follow from the templates of STLport 4.6, and each has a line in descriptive_names.tsv. Ego_d.pdb has the same classes with the other STL's signatures, for example erase with iterator classes and operator= with `&&`.

## One name, one home

For every copy that differed at HEAD: each name has one home in our records, and the calls in Fable.exe go there. "Expanded" means that Fable.exe has the function's instructions in place, so nothing is called; the object only carries the copy.

| Copy in 0x0064DD9A | Home | In Fable.exe | Now |
|---|---|---|---|
| the filter's operator | 0x00518DC0 | called at 0x00618EA7 in 0x00618E60 | equal |
| GetAllThings, HasTC filter | 0x00617CA0 | called at 0x0064DDF4 | equal |
| GetAllThings, hook filter | 0x00618E60 | called at 0x0064DECA | equal |
| `_List_base(allocator)` | 0x00615520 | called at 0x0064DDDA, 0x0064DEB7 | equal |
| `~_List_base` | 0x00615540 | called at 0x0064DFCA, 0x0064DFD2 | equal |
| `PeekTCDriver<const CTCDRegionExit>` | 0x00617D30 | called at 0x0064DE2C, its one call | equal |
| `bitset<274>::test` | 0x00410DE0 | called at 0x0064DF03 | equal |
| `CVectorMap::LowerBound() const` | 0x004365B0 | called at 0x0064DF18 | equal |
| `CVectorMap::LowerBound()` | 0x0040F020 | called at 0x00518DE3 in the filter's operator | equal |
| `vector::erase(first, last)` | 0x00656837 | called at 0x0064DDB2 | only called |
| `CBasicString<char>::operator==(const CBasicString&)` | 0x004A93C0 | expanded in the filter's operator | equal |
| `CThing::IsIncludedInThingScans` | 0x0048BC40 | expanded in both searches | equal |
| `CThing::HasTC` | 0x004118C0 | expanded | equal |
| `_List_iterator_base::_M_incr` | 0x0041C7A0 | expanded | equal |
| `_List_iterator_base::operator!=` | 0x0041C7C0 | expanded | equal |
| the pair's scalar deleting destructor | 0x009D83E0 | not called anywhere | not in the object |

- **Other signatures in the PDBs.** Only `CBasicString<char>::operator==` has an overload, for `const char*`; the filter compares two strings. LowerBound is two functions, const and not const, each with its own home.
- **0x00656837:** operator= 0x00654EB6, `__copy` 0x00655828 and `__destroy_aux` 0x00440BD0 had differing copies at HEAD and are equal now. Each has one home; Fable.exe calls them at 0x0065583C, 0x0065684D and 0x0065685D.
- **0x00518DC0** loses its copy of `GetTC<CTCBase>` 0x005943A2, which had 112 bytes for 73. **0x00617CA0 and 0x00618E60** had a differing copy of IsIncludedInThingScans, equal now.

## Tests

- **All nine link the row's object.** At HEAD only that of 0x0064DD9A did; the eight others ran a copy of the function that was written in the test.
- **0x0064DD9A** is HEAD's test. push_back and erase are supplied by the test, since the row only calls them. New checks: erase is called once, for all old labels, and both searches go to the world's search tools.
- **0x00617CA0 and 0x00618E60:** twenty things, sixteen of them with each combination of the four state bits. A thing gets a node only when the scans include it and the filter accepts it. The nodes are asked for in number, size (12 bytes), order and links, with guard words behind each; the filter must not be asked for the other things. malloc is the test's own.
- **0x00518DC0** is asked for eight cases: the interface bit, the class name with the same length and with another one, an empty name, a shared text, and one component only.
- **Control.** One instruction at a time was changed in the row's object (a jump turned round, a constant or a field's offset raised by 4) and the test linked with it: 121 changed objects, 112 fail. The 9 that pass do the same as the function:

| row | changed instruction | why the function does the same |
|---|---|---|
| 0x0064DD9A | the size of the stack frame | 4 bytes that nothing uses |
| 0x0064DD9A 0x00518DC0 | the end of the component map, and the id that the found entry is compared with | HasTC is true before, so LowerBound finds the entry of that id |
| 0x00518DC0 | `mov bl, 1` is 5 | only tested for 0 |
| 0x00617CA0 0x00618E60 | `test cl, 1` is 5; cl is the state byte turned round | the bit of 4 was tested to be set before, so it is 0 in cl |
| 0x00656837 | the null pointer that carries the distance type is 4 | `__copy` does not read it |

## Proof

- **Bytes.** All 9 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** No object of the kit holds a class table.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** No home changes its selection.
- **Strong copies (foreignsel.py).** 276 functions of other rows are defined in the nine objects, all pick-any but one: 0x00617CA0 and 0x00618E60 are thin rows and define their unit, 0x0064DD9A.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 9 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** No shared header changes, so no other row is touched.
- **Call targets (step 4c).** 46 references read, 0 to a wrong address or value. calltgt.sh, which reads an older list of names, shows two calls in 0x0064DD9A and its two thin rows: PeekTCDriver goes to 0x00617D30 and the list's base to 0x00615520, which are landed under other names (see "Open work"). The bytes are equal; the six lines are allowed for this kit.
- **Things (ROWDATA).** 9 rows read, 1 thing compared, 0 rows differ.
- **Local models.** local_models.py: 9 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 7 addresses that got a name: 4 end as agree_descriptive, 3 end as agree_pdb.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): four names of the pair, the two constructors, operator= and erase. The PDBs have the other STL's signatures for them; ours are those of STLport 4.6 and the names of HEAD.

**LEFT.tsv.** No line: the build proved all 9 rows that have a HEAD object.

**Not checked.** The game was not run.

## Copies that differ

- **0x00656837** holds the scalar deleting destructor of `pair<C3DVector, CCharString>`. It is as the home 0x009D83E0 but for `pop ecx` in place of `add esp, 4` after the call of operator delete. At HEAD the row has another copy, with a frame pointer, which differs as well.
- Only `std::_Destroy<pair<C3DVector, CCharString> >(pointer)` in the same object refers to it, and nothing refers to that one: `__destroy_aux` has it expanded. The compiler writes the two because `_Destroy` says `p->~T()`. No reference in erase, `__copy`, operator= or `__destroy_aux` leads there.
- It is compiled at the end of the file, under the size setting that erase, `__copy` and operator= need.
- No class table slot holds the copy (the pair has no class table), and no function that the row uses calls it.
- The proof line stands in DIFFCOPY_OK.txt: the emulator runs home and copy with the same result, and finds each of the 4 mistakes put in (logs/control).
- Cures tried for 0x00656837 0x009D83E0: with the default setting back at the end of the file erase differs, 57 bytes for 55, and so do `__copy` and operator=. With `first->~T()` in the loop of `__destroy_aux` in place of `_Destroy(&*first)` the copy stays, and stays different; so it does with `_Destroy` specialized under the default setting.

## Open work

- **0x00656D5E** (`_M_insert_overflow` of the same vector), **0x006555CE** and **0x006555F9** still have local classes. A first try of 0x00656D5E from the shared header has 183 bytes, Fable.exe 174.
- **0x004A3740** (`CWorld::UpdateRegionLoad`) is the last row that uses the older body of GetTCOfLeafType: with the new one it has 8908 bytes, Fable.exe 8948.
- **0x00617D30 and 0x00615520** are landed under other names: `GetTCDriver_CTCDExperienceOrb` and `DoublyLinkedList_InitializeHead`. By their only callers, all in 0x0064DD9A, they are `CThing::PeekTCDriver<const CTCDRegionExit>` and the constructor of `_List_base<const CThing*>`; reloc_bindings.tsv has these names for the calls. The bytes are equal. The two rows need the right names in a later kit.
- The comment of 0x0064DD9A names two lines of Ego_d.pdb's line table, 1198 and 1229, whose debug code is larger than the call that Fable.exe keeps. As at HEAD.

**Gate.** The full gate passed on FullDecomp-C 68725ce226; stage sha f62a860239e4b26908f57b39b6570c7a6663ce3a.

## Landing

- Queue subject: land: the mini-map's exit names use FableWin's GetTCOfLeafType without a differing copy; two thing searches and five functions of pair<C3DVector, CCharString> come from the shared headers
- Body: 9 rows. 0x0064DD9A held 16 pick-any copies that differ from Fable.exe, because its size setting stood before the includes and VC7.1 compiles templates with the setting at the end of the file; now it holds none. 0x00617CA0 and 0x00618E60 are GetAllThings of CThingSearchTools under their PDB names and thin rows of it. 0x00518DC0 takes FableWin's body of GetTCOfLeafType. The two constructors, the assignment, __copy and erase of pair<C3DVector, CCharString> are instances of the shared STLport header.
