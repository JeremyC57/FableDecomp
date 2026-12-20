# CX1_CPTR_2: CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::Reset defines its PDB name (one-row pilot of the RESET_OWN_RELEASE opt-in), and its caller CPhysicalPrimitiveInit::SetPPrimitiveFromType calls it by that name

CX1 link-first hand kit (group 1, collisions; coordinator ruling 2026-12-20 (CX1_CPTR_2: option (A) as a one-row pilot; the caller under ruling R4b)). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/CX1_CPTR_2.tsv`, `logs/edits.patch`). Built at 598b6dec4b. Gated at 598b6dec4b: `KIT_CX1_CPTR_2_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0067FC10 `?Reset@?$CCountedPointer@VCPhysicalPrimitiveBase@NHitLocations@@@@QAEXPAVCPhysicalPrimitiveBase@NHitLocations@@@Z` (was `?Reset@CCountedPointer_0067f650@@QAEXPAX@Z`).

**Headers.** Two guarded add-only opt-ins in engine/CCountedPointer.h, both off by default: FABLE_RETAIL_CCOUNTEDPOINTER_RESET_OWN_RELEASE (Reset with the default ReleaseData body written in place; FITTED TEXT, retail most likely wrote the plain ReleaseData() call; paired with the existing RELEASEDATA_DECL_ONLY) and FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY (declaration-only Reset, joining the existing RESET_CAMERA_DECL arm; the R4b caller opt-in). The default text and every other arm are unchanged; the build's --headers check reads every includer's preprocessed text unchanged.

**Home 0x0067FC10.** The explicit instantiation of the shared member under FABLE_RETAIL_CCOUNTEDPOINTER_RESET_OWN_RELEASE + RELEASEDATA_DECL_ONLY (+ the existing DELETEDATA_DECL_ONLY): RELOCATION_MATCH, and the object defines no ReleaseData copy (only the NOADDR 25-byte ??0CCPPointerInfo copy, as the sibling Reset rows). The plain `template void ...::Reset` form (siblings, e.g. 0x004452E0) also emits ReleaseData's /O2 in-class body (53 bytes), which differs from the size-form home 0x0044F3B2 (44 bytes); the coordinator rejected that form (it would add a differing definer of a proven spelling).
**Trials (8).** t1 plain instantiation: copy NEQ; t2 `extern template` ReleaseData: Reset DIFFER 66v103; t3 `extern template class`: no effect; t4 explicit specialization: no code; t5 forceinline ReleaseData: copy still NEQ; t6 size TU: copy EQ, Reset DIFFER 90v103; t8 (coordinator's trial) ReleaseData instantiated under optimize("s") and Reset at speed in one TU, three orders: copy still the /O2 53 bytes (the pragma state at the end of the TU applies); t7 (this kit): RELOCATION_MATCH, no copy.
**Caller 0x0067F810 (ruling R4b).** Its prototype class moves from a local CPhysicalPrimitiveBase view onto the shared engine/NHitLocations_CPhysicalPrimitiveBase.h (slot 1 Alloc = the clone, slot 3 GetType), so its Reset call spells the PDB name. Retail calls the home 0x0067FC10, so the TU declares Reset only (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY): at HEAD it emitted its own pick-any Reset (EQ), ReleaseData (53 bytes, NOADDR under the old spelling) and DeleteData (NEQ against 0x0067F650, a non-virtual delete through the local view) copies; now none. Leaf unchanged (leafeq). Remaining debt, not in scope: the row keeps its local CPhysicalPrimitiveInit / prototype-vector view (shared engine/CPhysicalPrimitiveInit.h declares SetPPrimitiveFromType(NHitLocations::EPhysicalPrimitiveType) and the RegisteredPrimitives vector).
**Pilot limit.** The coordinator asked for a count of the Resets of this shape (speed-form Reset, size-form ReleaseData home) before the opt-in is used on a second row.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x0067FC10 (`CCountedPointer_0067f650::Reset` -> `CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::Reset`).

**Link items cleared (1).** 0x0067FC10: the row defines the PDB spelling its caller 0x0067F810 now binds (was the stand-in CCountedPointer_0067f650::Reset; the caller bound its own copy under a local-view spelling), so the address has one spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 0067fc10 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::Reset defines its PDB name (one-row pilot of the RESET_OWN_RELEASE opt-in), and its caller CPhysicalPrimitiveInit::SetPPrimitiveFromType calls it by that name, 2 rows, 1 tracker moves (CX1 kit CX1_CPTR_2)`
- Body: `CCountedPointer<NHitLocations::CPhysicalPrimitiveBase>::Reset (0x0067FC10) now defines its FableWin name as an explicit instantiation of the shared header member, under a guarded opt-in that writes the release in place so the object emits no differing ReleaseData copy against the size-form home 0x0044F3B2 (fitted text, coordinator one-row pilot). Its caller 0x0067F810 moves onto the shared CPhysicalPrimitiveBase header and declares Reset only (ruling R4b), so it calls the home by the PDB name with its leaf unchanged. Built at 598b6dec4b: 1 moves expected (split_unknown -> agree_pdb).`
