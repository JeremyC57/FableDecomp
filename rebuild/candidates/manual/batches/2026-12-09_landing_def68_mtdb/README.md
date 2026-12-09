# Landing def68_mtdb (2026-12-09): MicroThreadInfo::MarkAsDead and its deleting destructor take their PDB selves

Agent DEF68 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF68.md`, scope item 1; rows staged by DEF67), coordinator account A.
Agent README: AGENT_README.md.

- 0x009D8630 `?vfunc_0@CClass_009d8630@@UAEXXZ` -> `?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ`;
  0x009D85F0 `??_GMicroThreadInfo@@UAEPAXI@Z` -> `??_GMicroThreadInfo@MicroThread@@MAEPAXI@Z` (both Ego_r + FableWin). Thin rows of the
  landed 0x009D8710 unit. Strict LEAF_MISMATCH -> PASS on both.
- Table: 1 delete (stand-in `??_7MicroThreadInfo@@6B@` at 0x0129B928) + 1 add (the MarkAsDead slot line, in-run witness). The two `??_E`
  alias slot lines the derive proposes are left out (no precedent for an alias beside a `??_G` self).
- vtgate2 reads OK with the run's selves applied (clears the inherited BAD of the mtd landing, RN67-2).
- The row tests model the old stand-in classes, so their PASS does not cover the thin rows (same as 0x009D88B0).
- Gates: in GATES.txt (copied from the landing log).
