# Run rbt (NFB13): the 0x00AD3720 binders (F-NFB12-4 / F-NFB11-5)

This run serves brief scope item 5 (F-NFB12-4, the 0x00AD3720 half). It does not serve an account-B queue line.

## Rows (3, all ACCEPT; RELOCATION_MATCH non-strict and strict at new and after; tests PASS)
At HEAD, strict grades all three LEAF_MISMATCH. The tests are HEAD's standalone behaviour models, unchanged.

| row | change |
|---|---|
| 0x00AD6B50 std::fill<CUniqueVertex*> | Binder port onto engine/QuadricOptimiserTypes.h (FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX) and STLport fill (FABLE_RETAIL_STLP_FILL_FASTCALL). It now calls 0x00AD3720 by that row's self, not by a 3-argument local `_Rb_tree` model. Self unchanged; leaf_given completed. |
| 0x00AD6360 | The made-up global `CopyBackward_SFlaggedTreePair1C_00ad6360` becomes `std::__copy_backward<CUniqueVertex*, CUniqueVertex*, int>` (STLport; FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD + _PASS22_COPY_BACKWARD_FASTCALL). |
| 0x00AD6FF0 | The made-up global `Copy_SFlaggedTreePair1C_00ad6ff0` becomes `std::__copy<CUniqueVertex*, CUniqueVertex*, int>` (STLport random-access __copy, unconditional in fable_containers.h). The vector<CUniqueVertex> insert 0x00AD7C20 already binds that spelling. |

**Element identity.** The 28-byte {bool, 12-byte tree, 12-byte tree} record is Ego_r.pdb `QuadricOptimiserInternals::CUniqueVertex`. Its two members are `CIndexList`s, each a `set<unsigned long>`, assigned through 0x00AD3720. That body is the set<unsigned long> `_Rb_tree::operator=`: its _M_erase is 0x004CF810 and its _M_copy is 0x00AD3230 (both landed as unsigned long). It is the same CUniqueVertex record the landed COptimisedVertex copy 0x00AD7050 uses.

**Header use.** No header changes and no HEADERS/. All macros used are already in HEAD's engine/QuadricOptimiserTypes.h and stlport/fable_containers.h.

## Tables
**TABLE_CHANGES.tsv**: 2 deletes and 1 add.
- Delete `??4STree_00ad3720@@...` (00ad3720, witness 00ad6360). Census: only 0x00AD6360 and 0x00AD6FF0 declared that model, and both are in this run.
- Delete the 3-argument `??4?$_Rb_tree@KKU?$less@K@std@@@std@@...` (00ad3720, witness 00ad6b50). Only 0x00AD6B50 declared it.
- Add 0x00AD3720's self, the 5-argument `_Rb_tree<unsigned long, ...>::operator=` (its Leaf), at 00ad3720 with witness 00ad6b50.

**Graded before mapdesc, with a WARN.** The table's first line binds the same 5-argument symbol to 0x00512CE0 (witness 0x00517060), so the three run rows grade `WARN RELOC_CONFLICT ... 00512ce0 in landed 00517060` at new and after.
- The conflict was latent at HEAD: 0x00AD3720's own Leaf is this symbol.
- The witness stage accepted the add (reproduced 1/1), and strict grading does not set LANDVERIFY_STRICT_RELOCS.
- **Ruled (R-NFB13-3, coordinator): 0x00512CE0 is set<long>.** NFB14's mapdesc run respells 0x00517060's binding to the J spelling.
- rbt lands after mapdesc and should then re-grade with no RELOC_CONFLICT. To re-grade at that HEAD, run: mkrun.sh rbt 00ad6b50 00ad6360 00ad6ff0, then grade_run2, gates, rest, purity, trkrun2, wit, lcall and after.
- **Add-line check:** if that HEAD already carries (K symbol, 00ad3720), drop the add line from TABLE_CHANGES, because a duplicate pair makes apply_table refuse the whole table.

**Main-checkout check (2026-12-08).** The run's orig/ files (3 rows + 3 tests) equal main's.
- The headers the rows include are identical at main: engine/QuadricOptimiserTypes.h, stlport/*, engine/C3DVector.h, engine/CMatrix3x4.h and engine/CCountedPointer.h.
- main's engine/CArray.h only adds an `#ifdef FABLE_RETAIL_CARRAY_PUSHBACK_FASTPATH` block, which these rows do not define.
- So the grades carry over to main.

**Note on the reason column.** The TABLE_CHANGES reason text names no full symbol of an untouched copy; it only cites addresses.

**relabel.tsv**: 0x00AD6360 and 0x00AD6FF0 take std::__copy_backward / std::__copy. The catalog's propagated `_Copy_backward<...CSeaBodyDesc*>` label was wrong for both.

## Gates (evidence/)
| gate | result |
|---|---|
| relsym | 3 objects, 0 problems |
| pk | no NEQ. The ??4CUniqueVertex, ??4CIndexList and ??4set<unsigned long> COMDATs that 0x00AD6360 / 0x00AD6FF0 gain are NOADDR (retail inlines them), as 0x00AD6B50 already emits at HEAD. No deleting destructors are gained, so there is no symeq. |
| ppcheck | 3 same |
| vtgate2 / vtmi | OK |
| purity | genuine x3 |
| witness stage | reproduced 1/1 |
| land_check pre | stops only at the claim check |
| lcrest | PASS |
| after-table grade | 3/3 |

## Expected moves
- 0x00AD3720: split_unknown -> agree_std.
- 0x00AD6FF0: split_unknown -> agree_std.
- 0x00AD6360 and 0x00AD6B50 stay split_unknown. The landed vector<CUniqueVertex>::_M_fill_insert 0x00AD7E80 still binds both by its own made-up namespace model, a 7-binder port recorded as FLAGS F-NFB13-7.
