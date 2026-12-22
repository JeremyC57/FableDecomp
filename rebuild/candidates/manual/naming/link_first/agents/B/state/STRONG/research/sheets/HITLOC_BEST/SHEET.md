# HITLOC_BEST: GetPBestHitLocationFromList and std::sort over the hit-location records

## Names
- 00815f00 ?GetPBestHitLocationFromList@?A0x32c1ed83@@YIPAVCHitLocation@NHitLocations@@PBUTHitLocationIntersectionElement@1@KABVC3DVector@@AAV5@2@Z (right at HEAD). Sources: Ego_r.pdb (?A0x5ebd2a70, const element*, const C3DVector&, C3DVector&, C3DVector&); landed self.

## Rows to edit (2; symbols and opt-ins: rows.tsv)
- 008168b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/HITLOC_BEST/src/008168b0.cpp): put the element (PDB member names) and the predicate into the anonymous namespace, declare GetPBestHitLocationFromList there with references, std::sort as the STLport template.
- 008169b0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/HITLOC_BEST/src/008169b0.cpp): the same.

## Settled: do not decide again
- The callee is file-local in retail (anonymous namespace). The /ALTERNATENAME generator binds an anonymous-namespace reference to the ONE defined symbol that is equal once the ?A0x hash is blanked, so the declaration only has to be right apart from the hash. A hash written in this sheet is a placeholder: tables take the hash of the compiled object.
- Build it with or after HITLOC_SORT: that sheet gives 00818c20 the std::sort template name these two rows now declare. Alone, the sort line would only change from one stand-in to the right name without a definer (add a reloc_bindings line then).
- End state (a later kit, not this one): one compile unit in the B_GETEVENT_1 form. Rows: 00815f00 (owner), 008168b0, 008169b0, 00817e30 and all rows of HITLOC_SORT (TU of CTCHitLocations, hash 5ebd2a70).

## Read or inferred
- Read: the three rows.
- Inferred: that the inline element default constructor inside the frame array stays code-free with the new names (same shape).

STATUS: READY
