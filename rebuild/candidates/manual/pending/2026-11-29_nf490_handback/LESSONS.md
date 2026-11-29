# NF490 lessons

- A blocks.json key can map to `['', []]` (a guard set no landed includer uses verbatim). Synthesize it from the macros (each proven a
  landed opt-in) rather than crash; and check the spec's base is the RTTI direct base before blaming the generator: 4 of the 6 GEN_CRASH
  rows had been scanned on an indirect base.
- The pool-keyed gate tools (censuscand483, selfcensus486, post483, layout488) silently skip a row that is not in SELF_FLIP_POOL.tsv.
  Key them on the batch's selfren.tsv for non-pool batches (the *490 copies) and keep the recall control.
- layout488's whole-dump equality false-DIFFs a shrunk leading pad or a dropped stand-in vptr member; layout490 compares named fields and
  base-subobject offsets by path, and it also catches the real failure of R488-2's shape: a non-polymorphic base moves to +4 when the
  derived class gains the vfptr, although every named field keeps its offset.
- Most landed behaviour tests re-define the body over their own stand-ins, so a self respell leaves them passing; a test that only
  DECLARES the method and links the row object (00903680) binds the old spelling and LINK_FAILs: mirror the self edit in the test's model.
- access_fix's "nested scope" skip hid most of R488-3's own-class-slot rows (namespaced NUISystem / NThingShot classes); a namespace-only
  scope (the row opens `namespace X` and defines no class X) is safe to qualify.
- A const-adding access fix can fail clang because the PDB-const body calls non-const members of the row's model: precheck catches it
  before any VC7.1 compile.
