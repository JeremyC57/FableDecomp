# B_BANKFILLINSERT_1: vector<CBankFile::CRuntimeData>::_M_fill_insert 0x009D3A20 and its fill / __copy_backward / uninitialized_fill_n move onto the shared STLport header

REVIEW: 0x009D1BB0 leaves a FableWin.pdb spelling (fill<pair<unsigned long, CSoundPair>*>, chosen by body shape) for the instance its
only caller proves (fill<CBankFile::CRuntimeData*>); also one existing opt-in (FABLE_RETAIL_GROUP_REMAP_PASS29) used for its access effect.

Account B link-first kit (B3, group 2: 0x009D1BB0 split_fixable; the family's split_unknown rows carried). Built with
`respell_batch.py prep / build --headers` (hand row edits; `logs/B_BANKFILLINSERT_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 130061d2f2. Gated at 45f5555801: `KIT_B_BANKFILLINSERT_1_GATES_PASS` (`logs/land_check.log`; FILES.tsv stale 0). Gated at 45f5555801: `KIT_B_BANKFILLINSERT_1_GATES_PASS` (`logs/land_check.log`, FILES.tsv stale 0).

**Problem.** 0x009D3A20 was a row-local `N009d3a20` model (Element, vector, five noinline helper stand-ins): it defined
`?_M_fill_insert@?$vector@UElement@N009d3a20@@...` and called its five callees through local spellings (`N009d3a20::__uninitialized_copy`,
`fill`, `__copy_backward`, `__uninitialized_fill_n`, `vector<Element>::_M_insert_overflow`). Its only caller, the proven
`vector<CBankFile::CRuntimeData>::resize` 0x009D4010 (call 0x009D405D; reached from CBankFile::AllocateBuffers 0x009CEAE0), binds the
protected `?_M_fill_insert@?$vector@VCRuntimeData@CBankFile@@...@IAEX...` spelling that nobody defined. The callees were split the same way:
0x009D1BB0 defined `fill<pair<unsigned long, CSoundPair>*>` (no binder), 0x009D1D40 / 0x009D2450 defined descriptive global stand-ins
(`CopyBackward_SElement12_009d1d40`, `UninitFillN_009d2450`), and 0x009D23F0 / 0x009D3580 (already on their CRuntimeData spellings) had only
the self's local spellings as binders.

**Type evidence.** /OPT:NOICF keeps every template instance at its own address. 0x009D3A20's only call site is in 0x009D4010
(vector<CBankFile::CRuntimeData>::resize, proven: bound, callers CBankFile::AllocateBuffers / AddEntryMultipleFiles); 0x009D1BB0, 0x009D1D40,
0x009D2450, 0x009D23F0 and 0x009D3580 are called only from 0x009D3A20 (0x009D23F0 also from 0x009D3580), a call scan of the retail .text:
0x009D1BB0 <- 0x009D3ACA, 0x009D3B27; 0x009D1D40 <- 0x009D3ABB; 0x009D2450 <- 0x009D3AE8; 0x009D3580 <- 0x009D3B4A. So the whole family is the
CRuntimeData instance, as 0x009D3580 and 0x009D23F0 already say. The retail fill body at 0x009D1BB0 is byte-equal to several other 12-byte
fills (link_chunk hold note), which is why a FableWin `pair<unsigned long, CSoundPair>` fill name had been put there; no row binds it.

**Rows (4, all in band, all self respells; no header, no flag change).** Each is the shared `stlport/fable_containers.h` + `engine/CBankFile.h`
(FILENAMEINDICES + CRUNTIMEDATA_CTOR: the class CRuntimeData, FableWin ??0CRuntimeData@CBankFile@@QAE@XZ) under the opt-in set of the landed
sibling 0x00AD85D0 vector<COptimisedVertex>::_M_fill_insert (VECTOR, VECTOR_OVERFLOW_DECL_ONLY, RANDOM_ACCESS_COPY_BACKWARD,
COPY_BACKWARD_NOINLINE, FILL_NOINLINE, UNINITIALIZED_FILL_N_NOINLINE, OUTOFLINE_UNINIT_COPY: the same five out-of-line __fastcall helpers).
- 0x009D3A20 `?_M_fill_insert@?$vector@VCRuntimeData@CBankFile@@V?$allocator@VCRuntimeData@CBankFile@@@std@@@std@@IAEXPAVCRuntimeData@CBankFile@@IABV34@@Z`:
  one explicit instantiation; plus FABLE_RETAIL_GROUP_REMAP_PASS29 for the protected access 0x009D4010 binds (in stlport/fable_containers.h it
  otherwise only changes two inline uninitialized_fill_n forms the NOINLINE opt-in does not select; no other included header reads it).
  RELOCATION_MATCH (as at HEAD), pk_all NEQ 0. leafeq with five HAND.tsv callee pairs (targets 0x009D23F0, 0x009D1BB0, 0x009D1D40, 0x009D2450, 0x009D3580).
- 0x009D1BB0 `??$fill@PAVCRuntimeData@CBankFile@@V12@@std@@YIXPAVCRuntimeData@CBankFile@@0ABV12@@Z`: MATCH.
- 0x009D1D40 `??$__copy_backward@PAVCRuntimeData@CBankFile@@PAV12@H@std@@YIPAVCRuntimeData@CBankFile@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z`: MATCH.
- 0x009D2450 `??$uninitialized_fill_n@PAVCRuntimeData@CBankFile@@IV12@@std@@YIPAVCRuntimeData@CBankFile@@PAV12@IABV12@@Z`: MATCH.
- Pick-any COMDATs of the new 0x009D3A20 object, comdat_cmp against the other objects: vs 0x009D1BB0 1/0 differ, 0x009D1D40 1/0, 0x009D2450 5/0,
  0x009D23F0 3/0, 0x009D1CA0 2/0, 0x009D3580 5/0, 0x009D4010 2/0 (HEAD objects of the last four). No row-local class model is left.

**Names.** None of the four new self spellings is in a PDB name set (grep -F on the full mangled name in egor_pdb_names / fablewin_pdb_names /
egod_carved_names: 0 each; both PDBs are Dinkumware builds). DESCRIPTIVE.tsv adds all four with basis `one-source:caller-binding`. Old self
spellings: definer_check 5 deletes, 0 kept (each local spelling had only 0x009D3A20 as binder); the old pair<CSoundPair> fill spelling and the two
global stand-ins had no binder.

**Link items cleared (group 2 wrong binding).** 0x009D1BB0 (split_fixable), and 0x009D3A20, 0x009D1D40, 0x009D2450, 0x009D23F0, 0x009D3580
(split_unknown). 0x009D23F0 and 0x009D3580 are not edited (their spellings were already right; their only stray binder was the self's local
spelling). 0x009D4010 stays split_unknown for a separate reason (its other binder 0x009CE5E0 spells `struct CRuntimeData`, B2's deferral);
its _M_fill_insert reference now resolves to 0x009D3A20.

**Home changes.** The four selves become the pick-any homes of their instances (0x009D3A20's copies stay, IDENTICAL). No copy retired, no
strong home added.

**In band / out of band.** All rows and targets are in band (0x009D1BB0..0x009D4010); out of band: none. In no pause file at build time.
0x009D1D40, 0x009D2450, 0x009D23F0 are on B2's split_unknown work list; they were in B3's INFLIGHT before staging.

**Moves.** EXPECTED_MOVES.tsv (6): 0x009D1BB0 split_fixable -> agree_descriptive; 0x009D3A20, 0x009D1D40, 0x009D2450 split_unknown ->
agree_descriptive; 0x009D23F0, 0x009D3580 split_unknown -> agree_std (tracker run with the kit's TABLE_CHANGES, SELF_SYMBOLS and DESCRIPTIVE lines
applied).

**Left.** 0 lines.

## Landing
- Queue subject: `land: vector<CBankFile::CRuntimeData>::_M_fill_insert 0x009D3A20 and its fill / __copy_backward / uninitialized_fill_n move onto the shared STLport header, 4 rows, 6 tracker moves`
- Body: `Link-first group 2 (account B, B3): 0x009D3A20 was a row-local N009d3a20 model calling its five callees through local spellings while its only caller, the proven resize 0x009D4010, binds the protected CRuntimeData spelling. The self now explicitly instantiates fable_containers.h over engine/CBankFile.h's CRuntimeData under 0x00AD85D0's opt-ins (RELOCATION_MATCH, leafeq with five callee pairs, shared COMDATs IDENTICAL); fill 0x009D1BB0 (from a body-shape FableWin pair<CSoundPair> name), __copy_backward 0x009D1D40 and uninitialized_fill_n 0x009D2450 take the CRuntimeData instances their only caller proves (MATCH). No header, no flag; four descriptive one-source:caller-binding names.`
