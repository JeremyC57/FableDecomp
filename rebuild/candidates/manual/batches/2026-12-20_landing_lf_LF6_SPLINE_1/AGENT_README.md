# LF6_SPLINE_1: CCountedPointer<NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData>'s DeleteData and Reset become explicit instantiations of the shared header under their PDB spellings, and the offset record's compiler-generated destructor 0x00B22EE0 lands in its implicit (pick-any) form

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_SPLINE_1.tsv`, `logs/edits.patch`). Built at 5c187df471. Gated at 5c187df471: `KIT_LF6_SPLINE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (3).** 0x00B231E0 `?DeleteData@?$CCountedPointer@VCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@@SIXPAX@Z` (was `?DeleteSplineRandomOffsetData@@YIXPAUCSplineRandomOffsetData@@@Z`), 0x00B23240 `?Reset@?$CCountedPointer@VCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@@QAEXPAVCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@Z` (was `?Destroy_00b231e0@@YIXPAX@Z`), 0x00B22EE0 `??1CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAE@XZ` (was `?`).

**Headers.** None changed. DeleteData takes T from engine/CPSCSplineBase.h's nested CSplineRandomOffsetData (SERIAL_PASS29: the implicit destructor runs its two CCardinalSplines' and two CArrays' destructors, the four null-checked frees retail shows); Reset uses FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY.

**Route A** (coordinator ruling 2026-12-19: explicit instantiation from the shared header; not rule 3). Both probes RELOCATION_MATCH (0 differing instructions).
**Implicit destructor home** (coordinator 2026-12-20, first in-class / no-helper kit, reviewed before queueing; owner decision 2026-12-19 "compiler-generated destructors land in their implicit form", CX1_DEFDTOR_1 / 0x00458111 form): gate step 6b stopped the first gate because 0x00B231E0 emits a pick-any copy of ??1CSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@QAE@XZ while its row 0x00B22EE0 defined it strong (a user-declared `~T(){}` on a local model). Both PDB sets flag the destructor compgen=1 and the class has no vftable, so 0x00B22EE0 now compiles engine/CPSCSplineBase.h's nested class (no destructor declared) and an emission harness emits the implicit destructor's COMDAT: RELOCATION_MATCH (69 bytes), selection 2.
**Homes** (address, form, copies): 0x00B22EE0, the implicit (compiler-generated) destructor form; copies 0x00B231E0 and 0x00B22670 (comdat_cmp IDENTICAL, kept); none retired.
**Scaffolding helper.** The emission harness ?DestroyCSplineRandomOffsetData@@YAXPAVCSplineRandomOffsetData@CPSCSplineBase@NParticleEngine@@@Z in 0x00B22EE0 is a scaffolding helper, not a retail function (never called; /OPT:REF drops it). It references only the home: its body inlines the implicit destructor, and its only relocations are the same four _free calls the home makes.
**Why together.** The deleter 0x00B231E0 is stored only by Reset 0x00B23240, which bound it under a free `Destroy_00b231e0` stand-in; the Reset now binds the deleter's PDB spelling (HAND callee pair, LEAFEQ).
**Defined externals.** The DeleteData object also emits the inline CArray<C3DVector> / vector<C3DVector> destructor COMDATs it expands (pick-any, unreferenced); the Reset object the CCPPointerInfo constructor and ReleaseData<T>.
**Tests.** The rows keep their HEAD tests.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 2, NOADDR 27); step 6b 3 row objects, 0 clashes, 0 HEAD debt, 3 new selves, 5 objects outside the kit define them, 5 of those copies identical; step 7d LEAFEQ PASS on 0x00B22EE0, 0x00B231E0, 0x00B23240; step 7b owner link 0 LNK2005 gained; step 8 moves 2 expected 2.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00B231E0 (`_global::DeleteSplineRandomOffsetData` -> `CCountedPointer<NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData>::DeleteData`).

**Link items cleared (3).** group 2 wrong binding: 0x00B23240 now defines the Reset spelling its callers bind (they bound the pick-any copy in CPSCSplineBase::DatabaseSerialise 0x00B22670); the deleter 0x00B231E0 leaves its free stand-in.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00b231e0 split_unknown -> agree_pdb; 00b23240 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<NParticleEngine::CPSCSplineBase::CSplineRandomOffsetData>'s DeleteData and Reset become explicit instantiations of the shared header under their PDB spellings, and the offset record's compiler-generated destructor 0x00B22EE0 lands in its implicit (pick-any) form, 3 rows, 2 tracker moves (LF6 kit LF6_SPLINE_1)`
- Body: `Link-first group 2: CCountedPointer<CPSCSplineBase::CSplineRandomOffsetData>::Reset 0x00B23240 and its deleter 0x00B231E0 were stand-ins over local models, so callers bound a pick-any copy in 0x00B22670. Both are now explicit instantiations of the shared header under their Ego_r/FableWin spellings. Built at 5c187df471: 2 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
