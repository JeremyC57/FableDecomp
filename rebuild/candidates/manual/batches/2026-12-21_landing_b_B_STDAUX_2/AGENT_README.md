# B_STDAUX_2: two STLport fastcall helper rows (__destroy_aux<CCountedPointer<C3DAnimFileSequenceChunk>*>, __uninitialized_fill_n<COptimisedBone*>) move onto the shared headers with their callers' spellings, so each becomes the pick-any home of the copy its callers already emit

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_STDAUX_2.tsv`, `logs/edits.patch`). Built at ad98352e96. Gated at ad98352e96: `KIT_B_STDAUX_2_GATES_PASS` (`logs/land_check.log`).

**Problem.** Each row was a row-local model (a `DestroyRange_CountedPointer_00ab2c20` free function over a local CCountedPointer /
CRetailAllocator; a global-namespace COptimisedBone with a local namespace std), so it defined a stand-in spelling, while its callers (in
/Gr translation units) spell the real STLport fastcall instance and emit it as a pick-any COMDAT of their own: the callers resolved to their
own copies (group 2 split_unknown, W_nonrow_copy_pickany), and the rows were dead.

**Rows (2).** Both self respells onto shared headers; no row-local class model is left. Each row is one explicit instantiation of the
header template (pick-any, selection 2, like the callers'); every pick-any COMDAT the row emits that a caller also emits was checked
comdat_cmp IDENTICAL (callers compiled at the tip with their own // Flags). No home helper, no header edit, no compiler flag added.
- 0x00AB2C20 `??$__destroy_aux@PAV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@@std@@YIXPAV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@0ABU__false_type@0@@Z`:
  engine/CCountedPointer.h + stlport/fable_containers.h with FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL (the existing header opt-in for the
  __fastcall __destroy_aux alone: the callers' /Gr gives the template that convention, YI in the bound spelling). RELOCATION_MATCH.
  3 / 3, 4 / 4, 4 / 4 shared COMDATs IDENTICAL to callers 0x00AB2160 (/Gr), 0x00AB30A0, 0x00AB33E0.
- 0x00AD1700 `??$__uninitialized_fill_n@PAVCOptimisedBone@QuadricOptimiserInternals@@IV12@@std@@YIPAVCOptimisedBone@QuadricOptimiserInternals@@PAV12@IABV12@ABU__false_type@0@@Z`:
  engine/COptimisedBone.h + stlport/fable_containers.h under the caller 0x00AD5F80's opt-ins plus FABLE_STLP_OUTOFLINE_UNINIT_FILL_N (the
  existing out-of-line __fastcall form). RELOCATION_MATCH. 3 / 3 shared COMDATs IDENTICAL to the caller's (/Gr). This row was held by B2d
  for a /Gr flag route; the header opt-in reaches the same bytes without a flag.

**Proof.** leafeq for both (LEAFEQ.tsv). Neither object emits a copy of a symbol that has a home elsewhere (??1 / ??_G
CCountedPointer<C3DAnimFileSequenceChunk>, _Destroy, the COptimisedBone copy ctor and _Construct have no table line).

**Names.** Neither self spelling is in a PDB name set (egor / fablewin / egod_carved, grep -F on the full mangled name: 0 each).
DESCRIPTIVE.tsv adds each with basis `one-source:caller-binding` (precedent B_DEQUEAUX_2, B_STDTPL_1, B_STDAUX_1). ORACLE_EDITS.tsv respells the
stand-in shaped catalog name `_global::DestroyRange_CountedPointer_00ab2c20` -> `std::__destroy_aux`. Old self spellings: no binder, no other
definer (A rule 2657).

**Headers.** None changed.

**Link items cleared (group 2 wrong binding).** 0x00AB2C20, 0x00AD1700.

**Home changes.** Each row becomes the pick-any home of its instance; the callers' copies stay (pick-any, IDENTICAL). No copy retired, no
caller edited.

**Rows touched that are in band, not on B_LIST / out of band.** None (both selves are on B_LIST; callers untouched).

**Moves.** EXPECTED_MOVES.tsv: both rows split_unknown to agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: two STLport fastcall helpers (__destroy_aux<CCountedPointer<C3DAnimFileSequenceChunk>*> 0x00AB2C20, __uninitialized_fill_n<COptimisedBone*> 0x00AD1700) move onto the shared headers with their callers' spellings as pick-any homes, 2 rows, 2 tracker moves`
- Body: `Link-first group 2 (account B, B2): each row was a row-local model defining a stand-in spelling while its /Gr callers spelt the real STLport fastcall instance and resolved to their own pick-any copies. Each row now explicitly instantiates the shared header template with the existing fastcall opt-in (RELOCATION_MATCH, leafeq), comdat_cmp IDENTICAL to the callers' copies; no flag change; descriptive one-source:caller-binding names, one catalog stand-in name respelt. Built at ad98352e96.`
