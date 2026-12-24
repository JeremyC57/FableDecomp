# C_QUADRICS_2: the functions of the quadric mesh optimiser are defined once each

Account C kit (builder CB2), built from B's hand-over: 20 rows, 1 shared header, 2 names. Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at BASEHASH. It follows B_QUADRICS_1, which has landed, and needs no open kit.

## 1. What changes, and why

**Problem.** Retail compiled these functions in one file: both PDBs have them in lib_3d_quadric_optimiser_internals.obj. Our rows had one file each and needed the neighbours visible to get retail's bytes, so many of them carried a second body of a neighbour. Those bodies were strong functions under the neighbour's real name, and six of them had other bytes than the neighbour's own row.

**Unit 1 is the file of 0x00AC92C0 (ComputeContraction).** It defines thirteen functions. Twelve rows have no text of their own any more and include that file (`OPTION_S.tsv`):

| Row | Function |
|---|---|
| 0x00AC6CE0, 0x00AC6D50, 0x00AC6E80, 0x00AC70F0 | CQuadric: Clear, EvaluateError, operator+=, GetInverseMatrixPart |
| 0x00AC6F50 | COptimisedFace::RemapIndex |
| 0x00AC7FF0 | COptimisedVertex::GetGroupDifference |
| 0x00AC7750, 0x00AC82A0, 0x00AC8A60, 0x00AC96E0, 0x00ACCBF0, 0x00ACD960 | COptimisedPrimitive: ComputeOptimalVertexPlacement, ComputeSubContractionCost, UpdateCost, UpdateContractions, PerformSubContraction, Optimise |

**Unit 2 is the file of 0x00ACA830 (Initialise).** It also defines GetFaceNormal 0x00AC7CB0 and FindAdjacentFaces 0x00AC9A60; these two rows include it.

**Why two units.** The two groups need two different indexers of CArray (`engine/CArray.h`, FABLE_RETAIL_CARRAY). With one text for both, one group does not match. Retail had one file; what separates the groups there is not known.

**Four single rows.** They lose their differing copies of other rows' functions:

- 0x00ACA5F0 and 0x00AD4010: `reserve` of the group vector is written as in STLport 4.6, over `_M_allocate_and_copy`, so the copy in 0x00ACA5F0 has the 114 bytes of its row 0x00AD4010.
- 0x00AD04E0: see names.
- 0x00ACDB80: the shared STLport options give its copy of ??4COptimisedVertex the bytes of 0x00AD7050. `_M_fill_insert` 0x00AD85D0 is only declared.

**Names.**

- 0x00AC7FF0 is ?GetGroupDifference@COptimisedVertex@QuadricOptimiserInternals@@QBEMABV12@@Z (Ego_r 0x00C60AF0, FableWin 0x034C1490). The row had the same function in a namespace of its own, with its own tree and map classes. It uses the shared classes and the shared STLport map now.
- 0x00AD04E0 is `_M_allocate_and_copy<CGroup*>`; the row said `const CGroup*`. Its only caller in Fable.exe is `reserve` (0x00AD403B), and STLport's `reserve` passes `_M_start` and `_M_finish`, which are not const. No PDB set has this instance.

**Compiler flags.** All rows of a unit are compiled with the unit's flags (`CATALOG_EDITS.tsv`). 0x00AC7CB0 and 0x00AC9A60 get /Gr like 0x00ACA830. 0x00ACCBF0 loses /Gr like 0x00AC92C0. The bytes of all three functions are the same with both flags.

**Shared header.** engine/COptimisedPrimitive.h gets two switches, off by default, with one declaration each: FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_REMAININGVERTICES (GetRemainingVertices, both PDBs) and FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_UPDATECONTRACTIONS (UpdateContractions, both PDBs). 38 landed rows reach this header. Their preprocessed text is the same with HEAD's header and with the kit's (0 differing lines).

**Changed against B's hand-over.** GetGroupDifference had a private copy of the tree classes and a cast to reach them. It is plain STLport code now. Unit 2 defines FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY, so its copies of `_M_decrement` equal 0x004294E2. The flag line of 0x00ACCBF0 and the test of 0x00AC9A60 are new.

## 2. Copies

**Differing copies that this kit removes or cures** (state at HEAD):

| Row | Function | Its row | Bytes in the copy / in the row | Used in the object |
|---|---|---|---|---|
| 0x00AC7750 | `?GetInverseMatrixPart@CQuadric@QuadricOptimiserInternals@@QBE?AVCMatrix3x4@@XZ` | 0x00AC70F0 | 231 / 237 | yes |
| 0x00AC92C0 | `?GetGroupDifference@COptimisedVertex@QuadricOptimiserInternals@@QBEMABV12@@Z` | 0x00AC7FF0 | 21 / 381 | yes, through another function |
| 0x00AC92C0 | `?ComputeSubContractionCost@COptimisedPrimitive@QuadricOptimiserInternals@@AAEMABVCSubContraction@2@ABVC3DVector@@@Z` | 0x00AC82A0 | 180 / 192 | yes |
| 0x00AC96E0 | `?ComputeContraction@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXAAVCVertexPairContraction@2@@Z` | 0x00AC92C0 | 23 / 1045 | yes |
| 0x00AC96E0 | `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` | 0x004292C0 | 54 / 44 | no |
| 0x00AC96E0 | `?UpdateCost@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXABV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@Z` | 0x00AC8A60 | 132 / 121 | yes |
| 0x00ACA5F0 | `?reserve@?$vector@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@V?$allocator@VCGroup@COptimisedVertex@QuadricOptimiserInternals@@@std@@@std@@QAEXI@Z` | 0x00AD4010 | 130 / 114 | yes |
| 0x00ACA830 | `?_M_increment@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` | 0x004292C0 | 54 / 44 | no |
| 0x00ACA830 | `?_M_decrement@?$_Rb_global@_N@std@@SAPAU_Rb_tree_node_base@2@PAU32@@Z` | 0x004294E2 | 64 / 57 | no |
| 0x00ACA830 | `??A?$map@KVCContractionReference@QuadricOptimiserInternals@@U?$less@K@std@@V?$allocator@U?$pair@$$CBKVCContractionReference@QuadricOptimiserInternals@@@std@@@4@@std@@QAEAAVCContractionReference@QuadricOptimiserInternals@@ABK@Z` | 0x00AD64C0 | 169 / 158 | yes |
| 0x00ACD960 | `?UpdateCost@COptimisedPrimitive@QuadricOptimiserInternals@@AAEXABV?$CCountedPointer@VCVertexPairContraction@QuadricOptimiserInternals@@@@@Z` | 0x00AC8A60 | 132 / 121 | yes |
| 0x00ACDB80 | `??4COptimisedVertex@QuadricOptimiserInternals@@QAEAAV01@ABV01@@Z` | 0x00AD7050 | 200 / 196 | yes, through another function |
| 0x00ACDB80 | `?_M_fill_insert@?$vector@VCOptimisedVertex@QuadricOptimiserInternals@@V?$allocator@VCOptimisedVertex@QuadricOptimiserInternals@@@std@@@std@@QAEXPAVCOptimisedVertex@QuadricOptimiserInternals@@IABV34@@Z` | 0x00AD85D0 | 342 / 325 | yes, through another function |

In the kit no object has a copy with other bytes than its landed row.

**Outside copies.** OUTSIDE

**COMDAT selection.** 0x00AC7FF0 becomes a strong function (it was "one only"): both PDBs have it in one object file. 0x00AD04E0 becomes a strong function too; the row has an explicit instantiation of it, as before under the other name. The other 18 rows keep their selection.

**Local models that stay.** 0x00ACA5F0, 0x00AD04E0 and 0x00AD4010 keep their own STLport and vertex classes. They are from HEAD.

## 3. Open work

0x00AC8C80, ComputeVertexCost, belongs to the same file and is not in this kit. At HEAD it still has strong second bodies of GetFaceNormal (346 bytes, row 350) and of MakeOrthogonal 0x00AC7200 (273 bytes, row 255). Tried without success: GetFaceNormal only declared (1597 bytes as retail, but two loads in another order; not cured by 14 spellings of the loop or by 1 to 7 dead asserts), MakeOrthogonal only declared (1602), and the row inside unit 2 (1627, and 1645 with the right MakeOrthogonal).

## 4. Checks

- Each row was compiled at HEAD and with the kit. Its own function is byte-equal in both, for all 20.
- Class tables: none of these objects has one that is wrong (`vtgate2.py`).
- Build: BUILT. Behaviour tests: 20 PASS (`logs/kit_tests.log`). One test file changes: the test of 0x00AC9A60 supplies the functions that Initialise calls, because Initialise is in the same object now. The test never calls Initialise, and the supplied functions assert if one is reached. The test's own checks are the same.
- Call targets of the thin rows against Fable.exe: TARGETS
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed.
- Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: the quadric mesh optimiser's functions are defined once each, in two files
- Body: 14 rows of lib_3d_quadric_optimiser_internals.obj include the files of ComputeContraction 0x00AC92C0 and Initialise 0x00ACA830 instead of carrying second bodies of their neighbours. 13 copies with other bytes than their landed rows are gone. 0x00AC7FF0 gets its PDB name, 0x00AD04E0 the instance that its only caller uses. All 20 rows byte-equal.
