# P4A_TR1 findings (for docs/journal/FINDINGS_LOG.md at landing)

- 2026-12-17, PLAN5 agent A, P4A_TR1: **CPersistContext::Transfer<T> one-argument bodies cannot take their PDB spelling.**
  Every PDB Transfer<T> (Ego_r + FableWin `??$Transfer@T@CPersistContext@@QAEXPBDAAT@Z`, plus the three-argument default form) takes the
  name, but the retail bodies take only the value (`ret 4`) and push `""` for CheckCRC themselves: the name argument was propagated into the
  callee, which VC7.1 without LTCG does not do from C++ we can write. Examples: 0x00431020, 0x00431061 (float), 0x00451E59
  (EInventoryActionType). The kit lands the one-argument template spelling `??$Transfer@T@CPersistContext@@QAEXAAT@Z` (the family of
  engine/CPersistContext.h `Transfer(T&)`) as a best-evidence descriptive name on 94 addresses, and respells 33 binders onto it. Of the 94 types,
  18 have the named form in Ego_r + FableWin, 42 in FableWin only, 34 in no PDB name set. 0x0045228F (CDefString) waits on row 0x007E1E30,
  which defines the non-template spelling inline.
  Revisit if an LTCG / whole-program route appears (T3 family line plan5_P4A_TR1).
- **Tool note:** a VC7.1 call to a member template emits `/alternatename:<template symbol>=<non-template symbol>` in `.drectve`, so a
  whole-object objeq_rename of a binder that moves from a non-template callee to a template one fails on `.drectve` alone. The binders are
  proven with leafeq (step 7d, the graded COMDAT, under the old -> new map) instead; RENAME.tsv is empty on purpose.
