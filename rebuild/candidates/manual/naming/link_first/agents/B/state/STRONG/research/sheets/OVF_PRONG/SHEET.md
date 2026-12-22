# OVF_PRONG
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Names
- 006f3260 `std::vector<std::pair<C3DVector,bool> >::_M_insert_overflow`, protected (IAE): STLport _vector.h has it in the protected section. HEAD differs only in the access. Descriptive line, basis `one-source:caller-binding`.
- 006eb8a0 `CDefendingCombatantInfo::CCombatRing::DebugGetAllProngVectors(std::vector<std::pair<C3DVector,bool> >&, float) const`: Ego_r 00714f00 and FableWin 0240e4f0 (read).

## Rows to edit (2)
- 006f3260: keep the LANDED source. In its local class template vector put `protected:` before the declaration of _M_insert_overflow (last member); Leaf line in full. Do not use SR5/try/h_006f3260.cpp: the shared-header form gives 209 bytes against 223 (read).
- 006eb8a0: sr/SR5/recipes/006eb8a0.cpp for the body and the containers. Its file-scope CCombatRing and CProng must give way to engine/CDefendingCombatantInfo.h with FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG and FABLE_RETAIL_C3DVECTOR_PACKED (retail has Prong at +1); the loop then runs over `Prongs` and the method is const.

## Needed in the second header kit
- In class CCombatRing of engine/CDefendingCombatantInfo.h, opt-in, public: `void DebugGetAllProngVectors(std::vector<std::pair<C3DVector,bool> >& prong_vectors, float scale) const;` with "// 0x006EB8A0; Ego_r 00714f00, FableWin 0240e4f0". Parameter names are descriptive. Declaration only.

## Settled
- The recipe caller's pick-any copy of 006f3260 is comdat_cmp IDENTICAL to the landed home object, name aside (read). The home is already pick-any, so no rule 3 question.
- The caller's copies of 006efec0 and 006eff00 equal retail (read).
- 006f3260 has no other binder and 006eb8a0 has none at all.
- B4's B_CAMERATAG_1 also edits vectors of CProng, but no row of this group.

STATUS: WAITS (second header kit: DebugGetAllProngVectors in engine/CDefendingCombatantInfo.h; then compile both rows)
