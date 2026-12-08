# b12b17 (NFB13) -- account B's acctB_b12b17 name fixes (NAME_FIXES_QUEUE 14463-14465)

Serves B's queued `acctB_b12b17` (B's record `batches/2026-12-08_landing_acctB_b12b17/`, NAME_FIXES_00bf32b0.tsv and NAME_FIXES_00a5a9d0.tsv).
No B row is edited (0x00BF32B0 / 0x00BCA950 / 0x00A5A9D0 already bind the right spellings). Built against `$A/base` = wt_BEH69 at 77ef6305ca
(the main checkout's rebuild/ equals it, bar the worktree's uncommitted tier-1b manifest lines). No header file changes: every opt-in is an
existing macro. orig/ equals HEAD (land_check stale OK, 10 files).

## Rows (5 land, 0 held)
| row | was | now | how |
|---|---|---|---|
| 0x00AC20D0 (self) | `?func_00ac20d0@CSlot4Owner_Retail@@QAEXXZ` (made-up) | `?Sizeof@CVertexBufferBase@@QBEKXZ` (Ego_r 0x00BD6DB0 + FableWin 0x03315000) | ported onto engine/CVertexBufferBase.h, existing opt-in `FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF` (the Unlock row 0x00AC20B0's form); new test linked against the row (tests/) |
| 0x00A90860 C3DPrimitive2::Sizeof (binder) | binds the stand-in `?Sizeof@CVertexBufferWin32@@QBEKXZ` | binds `?Sizeof@CVertexBufferBase@@QBEKXZ` | engine/CVertexBufferWin32.h (`FABLE_RETAIL_CVERTEXBUFFERWIN32` + the same opt-in); resolves T3 nf308 (T3_PULL.tsv) |
| 0x00A58720 (self) | `??RCProjectOntoPlane@@QBE?AVC2DVector@@ABVC3DVector@@@Z` (descriptive) | `??RCTransformWorldCoordsToPlaneCoords@?A0xfeefc00d@@QBE?AVC2DVector@@ABVC3DVector@@@Z` (FableWin 0x03249D40; **one PDB set** for the ??R, Ego_r has the class layout and the transform instances over the same `?A0xfeefc00d` class) | the TU-mates' functor text (0x00A58B50 / 0x00A593F0 / B's 0x00A5A9D0) in an anonymous namespace on engine/C3DVector.h / C2DVector.h, operator() out of line; Leaf and RESULTS `new` in the `?A0x` prefix form (RN67-5); SELF_SYMBOLS carries this build's hash (the lander writes its own) |
| 0x00A5A910 back_insert_iterator<vector<C2DVector>>::operator= (binder) | binds the stand-in public `__true_type` `_M_insert_overflow` | binds the owner's protected `__false_type` spelling (0x004416E0's self) | stlport/fable_containers.h with B's 0x00A5A9D0 opt-ins (`FABLE_RETAIL_C2DVECTOR`, `FABLE_RETAIL_STLP_BACK_INSERTER`); explicit instantiation of the member; full Leaf (strict leaf) |
| 0x0043A4D0 CPlayerGui::SetGuildSealLevelUpPos (binder) | binds the made-up `?_M_insert_overflow@C2DVectorVector@@...` | binds the owner's `__false_type` spelling | the queue is the shared `std::vector<C2DVector>`; the CPlayerGui / CDrawGuildSeal models stay row-local as at HEAD (strict HEADER_POLICY as HEAD: R-NFB11-3, binder-only port; a header port onto CPlayerGui.h / NPlayerGui_CDrawGuildSeal.h is its own unit) |

## The identical-body question (B's queue line), both ways
- Retail has two `mov eax,[ecx] ; jmp [eax+10h]` bodies: 0x00AC20D0 and 0x00A18F00 (nav code, its own row). Retail links without ICF (family G009
  note: byte-identical bodies keep their own addresses), so 0x00AC20D0 is one function. Neither address is in fold_list.tsv.
- Every caller of 0x00AC20D0 handles a vertex buffer: 0x00A90860 C3DPrimitive2::Sizeof (its VertexBuffer is Ego_r `scoped_ptr<CVertexBufferWin32>`),
  0x00A95290 (COptimisedPrimitive release), 0x00BC9C30 / 0x00BCA950 / 0x00BCC800 (sprite / weapon trails), 0x00BCA120 FreeMemory and 0x00BCA510
  (CEngineDynamic3DResourceManager<CEngineDynamic3DResource<CVertexBufferWin32,3>> / the vertex-buffer pool), 0x00BF32B0 (B's ReleaseResources), and the
  5-byte `jmp` stub 0x00A94860 (its own function after int3 padding, no row).
- Both PDBs place the four thunks together (Ego_r Lock 0x00BD6D80 / Unlock 0x00BD6D90 / IsBusy 0x00BD6DA0 / Sizeof 0x00BD6DB0; FableWin 0x03314F90 ..
  0x03315000), as retail 0x00AC20A0 / 0x00AC20B0 / 0x00AC20C0 / 0x00AC20D0. No PDB set has a CVertexBufferWin32 Sizeof.

## Tables
- TABLE_CHANGES.tsv: 3 deletes, 0 adds. Both right-spelling pairs already exist (`?Sizeof@CVertexBufferBase@@QBEKXZ 00ac20d0` witness 0x00BCA950,
  the `__false_type` `_M_insert_overflow 004416e0` witness 0x00475ED0). Census before each delete: no other landed source names the stand-in.
- Deleted reloc_bindings lines (for account B's log):
  - `?Sizeof@CVertexBufferWin32@@QBEKXZ	00ac20d0	00a90860`
  - `?_M_insert_overflow@?$vector@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAEXPAVC2DVector@@ABV3@ABU__true_type@2@I_N@Z	004416e0	00a5a910`
  - `?_M_insert_overflow@C2DVectorVector@@QAEXPAVC2DVector@@ABV2@ABU__true_type@@I_N@Z	004416e0	0043a4d0`
- SELF_SYMBOLS.tsv: 2 selves. relabel.tsv: 2 labels (CVertexBufferBase::Sizeof; (anonymous namespace)::CTransformWorldCoordsToPlaneCoords::operator()).
  HAND_TABLE_CHANGES.tsv: none. No DESCRIPTIVE_REMOVES (0x00A58720 had no descriptive_names line). No CATALOG_CHANGES (no row has catalog flags).

## Gates (evidence/)
- Grades (vland --recheck-landed): non-strict MATCH x2 + RELOCATION_MATCH x3, as HEAD. Strict: 3 now pass (HEAD 0 of 5): 0x00AC20D0, 0x00A58720
  MATCH, 0x00A5A910 RELOCATION_MATCH; 0x00A90860 / 0x0043A4D0 stay HEADER_POLICY (row-local C3DPrimitive2 / CPlayerGui models, as HEAD). After-table
  sandbox (GRADE_after via after.sh): the same.
- relsym 0 problems. pk_all v HEAD objects: no NEQ; gained EQ `_M_insert_overflow` 0x004416E0, push_back 0x004428B0, _M_clear 0x00440E60, erase
  0x00440E00 (the STLport copies). No gained `??_G` / `??_E` / `??1` (no symeq needed).
- ppcheck 6 same. vtgate2 / vtmi OK x5 (new and HEAD). purity genuine x5.
- Tracker (trkrun2): 2 moves (EXPECTED_MOVES.tsv): 0x00AC20D0 split_fixable -> agree_pdb, 0x004416E0 split_unknown -> agree_std. 0x00A58720 stays
  agree_unverified: a lone anonymous-namespace self with no PDB-hash caller binding (RN67-6).
- Witness stage: 3 / 3 table lines reproduced; derive proposes no line. Its one other-spelling pair is HEAD's (0x00A90860 binds
  `?Sizeof@CIndexBuffer@@QBEKXZ` for 0x00AC1F30, whose self is the made-up `?CIndexBuffer_Sizeof@@YIKPAVCIndexBuffer@@@Z`): FLAGS F-NFB13-2.
- land_check pre stops only at the claim line; lcrest PASS with `--release-t3 nf308` (REL=nf308).
