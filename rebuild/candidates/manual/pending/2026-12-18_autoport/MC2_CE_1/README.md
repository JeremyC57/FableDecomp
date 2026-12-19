# MC2_CE_1: CQ_BanditCampBossBattleScript::CheckForFirstAreaMassacre 0x00D0EE70

Gated KIT_MC2_CE_1_GATES_PASS on origin/FullDecomp 7b028ea752 (logs/land_check.log). Results:
- regrade 1/1 RELOCATION_MATCH with PASS, strict headers + strict leaf;
- pk_all EQ 10, NOADDR 0, NEQ 0; no-home copies 0; vtgate2 1/1 OK; 0 LNK2005;
- moves 0, expected 0 (tracker already agree_pdb); header policy 0 gained warnings, 3 notes (local SpeechMovie, test fixtures).

## The row
- 0x00D0EE70 ?CheckForFirstAreaMassacre@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ, 1989 B, RELOCATION_MATCH at
  `/O2 /Oy /W3 /Og- /d2vol9`, test PASS. Ego_r.pdb 0x00D134F0 + FableWin.pdb 0x03689A60 + Ego_d.pdb (local names). Every callee is a
  landed row. An auth11 leftover; the new idea is the Codex pass 33 selected candidate (rebuild/candidates/manual/pending/
  2026-12-14_codex_pass33_return/owner-checks/bandit-gates63/00d0ee70), used unchanged apart from the header comment block.
- Lever (line 2): /Og- + `#pragma optimize("g",on)` + /d2vol9 (the landed 0x00E19560 recipe, as MC2_HC_1 / MC2_BK_1). The candidate's
  control flow keeps two cancellation exits apart with labels (`finish_killed_creatures`, reached by goto from the summoned-creature
  loop, sits after a `return` inside the kill-count block; `gate_finished`), which its README ties to the 1989-byte extent (sharing the
  exit gives 1985). No header change.

## Landing
- Queue subject: `land: MC2_CE_1, the bandit camp's first-area massacre watcher gets its body, 1 row (missing-code kit MC2_CE_1)`
- Body: `Adds CQ_BanditCampBossBattleScript::CheckForFirstAreaMassacre 0x00D0EE70 (Ego_r + FableWin + Ego_d): the kill count over the hero, followers and summons, then the outer alarm cutscene, Gate2 and the bandits' retaliation, RELOCATION_MATCH with a passing test. Built from the Codex pass 33 selected candidate.`
