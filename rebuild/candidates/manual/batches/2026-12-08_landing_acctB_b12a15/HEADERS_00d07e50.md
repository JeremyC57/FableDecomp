# Overlay for 0x00D07E50 (B12A run 15)
engine/CQ_BanditCampBossBattleScript.h = the repo header at run start + one add-only change inside the existing
FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE block of class CCampHostage (default branch token-identical; pin_asserts: 0 moved):
- FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE_INLINE: Main 0x00D07E50 in class (EXTRA_RULES 2026-11-27 R1; Ego_d places the
  quest's entity Main bodies in q_banditcampbossbattle.hpp, FableWin marks them inline) + ctor and Alloc in class (R2).
- FABLE_RETAIL_CQ_BANDITCAMPBOSSBATTLESCRIPT_HOSTAGE_FACTORY: ctor + Alloc alone, for porting the landed Alloc row 0x00D07D20
  (the CCampHostageGuard FACTORY pattern, row 0x00D08E50). Port graded RELOCATION_MATCH (alloc/00d07d20.cpp, alloc/ATTEMPTS.log).
Same shape as the landed FABLE_RETAIL_HOSTAGE_GUARD_INLINE_PASS31 / _FACTORY_PASS31 (CCampHostageGuard) in the same header.
- R1 evidence (run 15): FableWin.pdb module register_scripts.obj line table puts CCampHostage::Main (0002:01F0CED0) at
  q_banditcampbossbattle.hpp lines 1437+, so the body is in the header. Its S_BPREL32 locals HelpTimer / HelpLevel /
  Conversation name the header's locals (renamed from ShoutTimer / ShoutLevel; regrade still RELOCATION_MATCH).
- nf140: HOSTAGE_FACTORY makes Alloc an inline (pick-any) member; the landed Alloc row 0x00D07D20 defines it strongly out of
  line from a local model, so the landing needs that row ported onto the opt-in (alloc/00d07d20.cpp, RELOCATION_MATCH, 1 grade,
  no test and no vland yet) or its copy made inline.
