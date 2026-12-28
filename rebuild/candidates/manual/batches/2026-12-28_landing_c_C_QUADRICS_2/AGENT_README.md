# C_QUADRICS_2: the functions of the quadric mesh optimiser are defined once each

Account C link-first kit, 26 rows, two shared headers, three names. It is the old resting kit C_QUADRICS_2 (built from B's hand-over), refreshed on the present tree: the drafts were compiled again, every row has its name line, and the last rows with classes of their own moved to the shared headers.

**On top.**

- **Tests of five rows are models:** 0x00AC92C0 0x00AC96E0 0x00ACA830 0x00ACCBF0 0x00ACDB80. Each runs a copy of its function that is written in the test, does not link the row's object and shows nothing about its source.
- **PopFrontContraction**, lib_3d_quadric_optimiser_internals.cpp 1062-1066, is written strong by the 13 objects of unit 1; its place is 0x00AC8820, which is unreferenced, without a row by the owner's decision of 2026-12-18 (UNREFERENCED_INCOMPLETE_02.tsv); HEAD's 0x00ACD960 already writes it. All 13 write the same 26 bytes, which stand in Fable.exe at that one place, with the call to `erase` 0x00AD3C30. No other source of the tree has its body. Nothing in Fable.exe calls it or holds its address: Optimise 0x00ACD960 has it expanded.
- **Two landed headers change,** by additions that are off by default. No row outside the kit sets the new names.
- Unwind rows of renamed parents: 0. Three functions change their name (0x00920F90 0x00AC7FF0 0x00AD04E0), and no unwind row names one of them as its parent.
- **A clash that HEAD has, cured here:** 0x00AD4C40, the default constructor of CUniqueVertex, was a strong function, and 0x00ACDB80 writes the same name as a pick-any copy. The constructor is made by the compiler: the class records of Ego_r.pdb and FableWin.pdb mark it so, FableWin has no line for it, and the bytes agree: the two lists at +4 and +0x10 are set and Exists at +0 is not, as in a constructor nobody wrote. The row is now the object of its one caller, `vector<CUniqueVertex>::resize(n)` 0x00AD8310 (call at 0x00AD831A), where the compiler makes it as pick-any (HOME_CHANGE.tsv, on A's MAY list). No other object writes it strong: the new-self check read 333 candidate objects, and every copy it found is an identical pick-any one.
- **Inferred and fitted places in 0x00AC8C80 and 0x00AC7200:** see "ComputeVertexCost" below.
- **B's hand-over kit B_QUADRICS_2** (20 rows and the open 0x00AC8C80) is contained completely; nothing of it is left. C added 0x00AC7200, 0x00AD4C40, 0x00AD8310, 0x00920F90 and 0x00920FF0.

## What was wrong

Fable.exe has these functions in one object file, lib_3d_quadric_optimiser_internals.obj by both PDBs. Our rows had one file each and needed the neighbours visible to get the bytes, so many of them carried a second body of a neighbour, a strong function under the neighbour's real name. Eight of those had other bytes than the neighbour's own row.

## What to read

- **Unit 1 is the file of 0x00AC92C0** (ComputeContraction). It defines thirteen functions; twelve rows include it:

| Row | Function |
|---|---|
| 0x00AC6CE0, 0x00AC6D50, 0x00AC6E80, 0x00AC70F0 | CQuadric: Clear, EvaluateError, operator+=, GetInverseMatrixPart |
| 0x00AC6F50 | COptimisedFace::RemapIndex |
| 0x00AC7FF0 | COptimisedVertex::GetGroupDifference |
| 0x00AC7750, 0x00AC82A0, 0x00AC8A60, 0x00AC96E0, 0x00ACCBF0, 0x00ACD960 | COptimisedPrimitive: ComputeOptimalVertexPlacement, ComputeSubContractionCost, UpdateCost, UpdateContractions, PerformSubContraction, Optimise |

- **Unit 2 is the file of 0x00ACA830** (Initialise). It also defines MakeOrthogonal 0x00AC7200, GetFaceNormal 0x00AC7CB0, ComputeVertexCost 0x00AC8C80 and FindAdjacentFaces 0x00AC9A60, whose rows include it.
- **0x00AD8310** is `resize(n)` of vector<CUniqueVertex>; the row 0x00AD4C40 (the constructor of CUniqueVertex) includes it.
- **Six single rows:** 0x00ACA5F0 (LimitGroupCount), 0x00ACDB80 (the constructor), and four instances of STLport templates: 0x00AD04E0 and 0x00AD4010 for bone groups, 0x00920F90 and 0x00920FF0 for C3DVector.
- **Rows with real source changes** (the others move a body or a class without changing it): 0x00AC8C80, 0x00AC7200, 0x00ACA5F0, 0x00ACDB80, 0x00AD4010, 0x00AD04E0, 0x00920FF0, 0x00920F90, 0x00AD4C40, 0x00AD8310.

## ComputeVertexCost 0x00AC8C80 and MakeOrthogonal 0x00AC7200

- The text follows the unoptimised FableWin.exe (0x034C7FE0, .cpp lines 1375-1452, and 0x034C7F20, lines 1356-1370) with its local names. The lengths that the old row wrote out as formulas are calls of C3DVector::GetMagnitude again, and the shared headers replace the row's own vector, set and iterator code. GetFaceNormal, MakeOrthogonal and ComputeVertexCost stand together in the unit, as in the original file (lines 1341-1452).
- **Inferred:** an index check before each of the three uses of `Faces`. FableWin's CArray::At (0x034D0650) has the check "index<size()"; here it is the shared FABLE_RETAIL_ASSERT with its dead arm and writes no code. It sets the order of three squared lengths (the first at 0x00AC8DB5). Two of the three are enough, one is not; with none, 22 lines differ in the order of products.
- **Fitted:** MakeOrthogonal's dot product is written as running sums in X, Y, Z order, where FableWin calls C3DVector::Dot. Cures tried: with the call, each of the seven Dot texts of the shared header that were tried serves at best either 0x00AC7200 or the pair 0x00ACA830 / 0x00AC9A60, never all three; 21 other spellings around the call and 13 arrangements of one to five dead asserts do not cure it.
- **Inline-budget:** one `#pragma inline_depth(0)` round one statement, the first `itr++`. Fable.exe calls the iterator's postfix operator there (0x00AC8F49 to 0x00AD0A70) and expands the `itr++` of the loop that follows, so neither a flag for the row nor a body that is only declared can do it. FableWin has the first `itr++` in the head of that loop.
- `reserve` of the list of normals (call at 0x00AC8CCB) has to be visible, because the compiler then keeps the list's end in a register; the shared body gives the pick-any copy the 147 bytes of its home 0x00920FF0. The unit's options for it are the same three as in 0x00AD4010, with the body of `_M_allocate_and_copy`.

## What changes

- **Why two units.** The two groups need two different indexers of CArray (engine/CArray.h, FABLE_RETAIL_CARRAY). With one text for both, one group does not match. Fable.exe had one file; what separates the groups there is not known.
- **Five rows on shared headers.** 0x00920F90 and 0x00920FF0 had a vector class of their own and use stlport/fable_containers.h now. 0x00ACA5F0, 0x00AD04E0 and 0x00AD4010 had an STLport and a vertex class of their own. They use stlport/fable_containers.h, stlport/fable_map.h and engine/QuadricOptimiserTypes.h now. `reserve` is the shared one over `_M_allocate_and_copy`, so the copy in 0x00ACA5F0 has the 114 bytes of its row 0x00AD4010.
- **0x00ACDB80:** the shared STLport options give its copy of `COptimisedVertex::operator=` the bytes of 0x00AD7050. `_M_fill_insert` 0x00AD85D0 is only declared.
- **Opt-ins,** off by default:

| header | opt-in | what it adds |
|---|---|---|
| engine/QuadricOptimiserTypes.h | FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_CGROUP | the nested class COptimisedVertex::CGroup with its constructor and `CompareWeight` 0x00AC6B40 (Ego_r.pdb, FableWin.pdb) |
| engine/QuadricOptimiserTypes.h | FABLE_RETAIL_QUADRIC_CINDEXLIST_SIZE | `CIndexList::Empty` and `GetSize`, inline (FableWin.pdb) |
| engine/COptimisedPrimitive.h | FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_REMAININGVERTICES | the declaration of `GetRemainingVertices` 0x00AC8840, private |
| engine/COptimisedPrimitive.h | FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_UPDATECONTRACTIONS | the declaration of `UpdateContractions` 0x00AC96E0, private |

- **noinline.** At HEAD the files of six of these rows (0x00AC7750 0x00AC8A60 0x00AC8C80 0x00AC92C0 0x00AC96E0 0x00ACA5F0) mark functions with `__declspec(noinline)`. One mark is left, on `CQuadric::operator+=` in unit 1, named in an Inline-budget line: 0x00AC92C0 calls it at 0x00AC936B and 0x00AC938C, and without the mark it has 1,369 bytes for 1,045. No other function of the unit needs one.
- **Compiler flags.** All rows of a unit have the unit's flags (CATALOG_EDITS.tsv). 0x00AC7CB0, 0x00AC8C80 and 0x00AC9A60 get /Gr like 0x00ACA830 (0x00AC7200 has it); 0x00ACCBF0 loses /Gr like 0x00AC92C0. The bytes of 0x00AC7CB0, 0x00AC9A60 and 0x00ACCBF0 are the same with both; 0x00AC8C80 was not compiled without /Gr in the unit.

**Inline functions,** by the line table of FableWin.pdb (coordinator/srclines.py), all in lib_3d_quadric_optimiser_internals.hpp: the constructor of COptimisedVertex::CGroup, line 86; `CIndexList::Empty`, line 49 (0x034C86B0); `CIndexList::GetSize`, line 50 (0x034C4D70).

## Names

- **0x00AC7FF0** is `COptimisedVertex::GetGroupDifference(const COptimisedVertex&) const` (?GetGroupDifference@COptimisedVertex@QuadricOptimiserInternals@@QBEMABV12@@Z in all three PDBs). The row had the function in a namespace of its own, with its own tree and map classes.
- **0x00AD04E0** is `_M_allocate_and_copy<CGroup*>`; the row said `const CGroup*`. Its only call in Fable.exe is at 0x00AD403B in `reserve` 0x00AD4010, and STLport's `reserve` passes `_M_start` and `_M_finish`, which are not const. No PDB has this instance.
- **0x00920F90** is `_M_allocate_and_copy<C3DVector*>` (??$_M_allocate_and_copy@PAVC3DVector@@@...). The row had a member function that is not a template, from a vector class of its own. The only call in Fable.exe is at 0x00921035 in `reserve` 0x00920FF0. The PAV form and the PBV form are two instances with two addresses: the one with `const C3DVector*` is 0x0075B800, called at 0x0075B922 in `operator=`. No other row uses the old name (reloc_bindings.tsv has it for 0x00920FF0 only).

## One name, one home

For every copy that differed at HEAD (19, in nine rows): each name has one home in our records, and the calls in Fable.exe go there. None of the names has an overload that a row could mean instead. The bytes are those of the copy at HEAD and of the home.

| Row | Copy | Home | Bytes | In Fable.exe | Now |
|---|---|---|---|---|---|
| 0x00AC7750 | `CQuadric::GetInverseMatrixPart` | 0x00AC70F0 | 231 / 237 | called at 0x00AC7809 | equal |
| 0x00AC8A60 | `_M_insert` of the tree of `multimap<float, CCountedPointer<CVertexPairContraction> >` | 0x00AD4540 | 216 / 216 | called at 0x00AD54E4 in `insert_equal` | equal |
| 0x00AC8C80 | `COptimisedPrimitive::GetFaceNormal` | 0x00AC7CB0 | 346 / 350 | called at 0x00AC8CF9 | equal |
| 0x00AC8C80 | `COptimisedPrimitive::MakeOrthogonal` | 0x00AC7200 | 273 / 255 | called at 0x00AC8E95, 0x00AC8EAA, 0x00AC8F7C, 0x00AC8FA8 | equal |
| 0x00AC8C80 | `vector<C3DVector>::reserve` | 0x00920FF0 | 184 / 147 | called at 0x00AC8CCB | equal |
| 0x00AC8C80 | `vector<C3DVector>::_M_insert_overflow` | 0x0066E370 | 257 / 270 | called at 0x00AC8D64 | equal |
| 0x00AC92C0 | `COptimisedVertex::GetGroupDifference` | 0x00AC7FF0 | 21 / 381 | called at 0x00AC82FD in 0x00AC82A0 | equal |
| 0x00AC92C0 | `COptimisedPrimitive::ComputeSubContractionCost` | 0x00AC82A0 | 180 / 192 | called at 0x00AC9628 | equal |
| 0x00AC96E0 | `COptimisedPrimitive::ComputeContraction` | 0x00AC92C0 | 23 / 1045 | called at 0x00AC9731 | equal |
| 0x00AC96E0 0x00ACD960 | `COptimisedPrimitive::UpdateCost` | 0x00AC8A60 | 132 / 121 | called at 0x00AC973F and 0x00ACDA61 | equal |
| 0x00AC8C80 0x00AC96E0 0x00ACA830 | `_Rb_global<bool>::_M_increment` | 0x004292C0 | 54 / 44 | not used by the three | equal |
| 0x00ACA5F0 | `vector<COptimisedVertex::CGroup>::reserve` | 0x00AD4010 | 130 / 114 | called at 0x00ACA616 | equal |
| 0x00ACA830 | `_Rb_global<bool>::_M_decrement` | 0x004294E2 | 64 / 57 | not used by the row | equal |
| 0x00ACA830 | `map<unsigned long, CContractionReference>::operator[]` | 0x00AD64C0 | 169 / 158 | called at 0x00ACC2DE and 0x00ACC346 | only called |
| 0x00ACDB80 | `COptimisedVertex::operator=` | 0x00AD7050 | 200 / 196 | called at 0x00AD715F in 0x00AD7120 | equal |
| 0x00ACDB80 | `vector<COptimisedVertex>::_M_fill_insert` | 0x00AD85D0 | 342 / 325 | called at 0x00AD8790 and 0x00AD8800 | only called |

## Tests

- **20 rows have a new test that links the row's object:** 0x00920F90 0x00920FF0 0x00AC7200 0x00AC8C80 0x00AD4C40 0x00AD8310 0x00AC6CE0 0x00AC6D50 0x00AC6E80 0x00AC6F50 0x00AC70F0 0x00AC7750 0x00AC7CB0 0x00AC7FF0 0x00AC82A0 0x00AC8A60 0x00ACA5F0 0x00ACD960 0x00AD04E0 0x00AD4010. At HEAD they were models. The numbers are chosen so that the wanted results are exact; only the rows with a square root (GetFaceNormal, MakeOrthogonal, ComputeVertexCost) have a tolerance. The test of ComputeVertexCost compares with an own computation in double over more than 2,000 cases with 0 to 5 faces and five shapes of the tree, reads the list of normals when its block is given back, and wants that block freed exactly once: a copy that never frees it and one that frees it twice fail. The unit's other callees end the test with an error if they are reached. UpdateCost, LimitGroupCount and Optimise work on real trees that the test makes; only the balancing, std::sort and the three functions that Optimise asks are the test's own.
- **Control.** In the objects of these rows one instruction at a time was changed (a jump turned round, a constant raised by 4, a field's offset by 4 or for a double by 8) and the test linked with it: 585 changed objects, 527 fail. The 58 that pass do the same as the function:

| rows | changed objects | why the function does the same |
|---|---|---|
| 0x00AC70F0 0x00AC7750 | 4 | a wider or less aligned stack frame |
| 0x00AC7750 0x00AC7CB0 0x00AC82A0 0x00ACD960 | 5 | the test of the FPU's status word differs only for numbers that are not comparable |
| 0x00AC7200 0x00AC8C80 | 17 | the test of the FPU's status word, as above |
| 0x00AC7CB0 0x00AC7200 0x00AC8C80 | 4 | a mask bit that is never set, or the lowest bits of a number that is only compared with the limit |
| 0x00AC8C80 | 2 | the start value of the cost becomes the fourth smallest number above 0; the argument of the postfix ++ is not read |
| 0x00AC8C80 | 4 | two arguments of _M_insert_overflow, which is not reached; two at the penalty, which is written over at once |
| 0x00AD4C40 | 2 | the place of a 0 that is written over later |
| 0x00920F90 | 1 | an address that is only compared with 0 |
| 0x00920FF0 | 4 | the division by 12 as a multiplication: the changed bits do not count for lists this short |
| 0x00AC8A60 0x00ACD960 | 7 | the branch for "the last holder is gone", at places where the tree or the local pointer still holds the contraction |
| 0x00ACD960 | 2 | a value that nobody reads, and a word of a node that is freed next |
| 0x00ACA5F0 | 2 | arguments of _M_insert_overflow, which is not reached: reserve has made room for all groups |
| 0x00ACA5F0 | 4 | how many turns the loop over four elements at a time takes; the loop for the rest takes the others |

- **0x00AC9A60:** the file of its row holds Initialise too, so the test supplies the functions that Initialise calls; each asserts if it is reached. Its own checks are the same as at HEAD.
- The five other tests are models, as at HEAD: see on top.

## Proof

- **Bytes.** All 26 rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Tables.** 0 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py).
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home. The 26 built objects were read once more with homes.py: no copy differs.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 1 homes, 0x00AD4C40, go from strong to pick-any. 1 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00AD4C40). No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 26 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers (--headers).** 66 landed rows outside the kit include one of the 2 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Call targets (step 4c).** 302 references read, 0 to a wrong address or value. One callee, `DetectFoldOver` 0x00ACD900 in 0x00ACD960, has another name in its own row than in the call, as at HEAD (see "Open work").
- **Things (ROWDATA).** 26 rows read, 56 things compared, 0 rows differ.
- **Local models.** local_models.py: 26 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 3 addresses that got a name: 2 end as agree_descriptive, 1 end as agree_pdb.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names with another signature than in the PDBs.

**LEFT.tsv.** No line: the build proved all 26 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- **0x00AD4A70**, the destructor of CUniqueVertex: a strong function at HEAD, and the class records of both PDBs mark it as compiler-made with the same bit as the constructor. The same cure is due there; it is not part of this kit.
- **0x00ACD900**, `DetectFoldOver`, is no row of this kit. Its landed row names the class without its namespace; the call in 0x00ACD960 has the name with the namespace, and reloc_bindings.tsv binds that to 0x00ACD900.
- The two fitted or inferred places of 0x00AC7200 and 0x00AC8C80, and the five model tests.

**Gate.** The full gate passed on FullDecomp-C 21fc1e10c2; stage sha 0d68eb3a0d9d31168b64d462a44b71f3076bf2e8.

## Landing

- Queue subject: land: the quadric mesh optimiser's functions are defined once each, in two files
- Body: 26 rows. 16 rows of lib_3d_quadric_optimiser_internals.obj include the files of ComputeContraction 0x00AC92C0 and Initialise 0x00ACA830 instead of carrying second bodies of their neighbours. 19 copies with other bytes than their landed rows are gone, and the clash of 0x00AD4C40 with 0x00ACDB80 is cured. 0x00AC7FF0 gets its PDB name, 0x00AD04E0 and 0x00920F90 the instance that the only caller uses.
