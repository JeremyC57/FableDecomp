# Overlay for 0x00DDD430 (B12A run 16) -- research only, row BLOCKED (see ../BLOCKED.md)
engine/CQ_PrisonRaceScript.h = the repo header at run start + one add-only change inside class CPrisonRaceStartingGuard
(FABLE_RETAIL_CQ_PRISONRACESCRIPT_MAIN block; default branch token-identical; pin_asserts: 0 moved):
- FABLE_RETAIL_CQ_PRISONRACESCRIPT_STARTINGGUARD_INLINE: Main 0x00DDD430 in class (EXTRA_RULES 2026-11-27 R1) + ctor and Alloc in
  class (R2) + GetMasterData (FableWin.pdb ?GetMasterData@CPrisonRaceStartingGuard@CQ_PrisonRaceScript@NScript@@QAEPAVCQ_SunnyvaleMasterData@3@XZ).
  R1 evidence: FableWin.pdb register_scripts.obj line table (00d07e50/fw/mod11_lines.txt) puts Main (0002:020E8180) at
  q_prisonrace.hpp lines 434-496. Local names / blocks: FableWin S_BPREL32 / S_BLOCK32 (mod11_syms.txt).
- FABLE_RETAIL_CQ_PRISONRACESCRIPT_STARTINGGUARD_FACTORY: ctor + Alloc alone, for porting the landed Alloc row 0x00DDC500 (an old
  local-model row with a strong out-of-line Alloc), as for CCampHostage 0x00D07D20. Not graded (row blocked).
Same shape as FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE_INLINE / _FACTORY.
Note: touches A-area header (engine/CQ_PrisonRaceScript.h is a script header). The overlay body also has FableWin's double-NOT wait test.
