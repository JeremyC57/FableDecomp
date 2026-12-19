# MC2_BK_1: CQ_BanditCampBossBattleScript::BanditKingMissionProcess 0x00D109F0

Gated KIT_MC2_BK_1_GATES_PASS on origin/FullDecomp 8fdb36917b (logs/land_check.log). Results:
- regrade 1/1 RELOCATION_MATCH with PASS, strict headers + strict leaf;
- pk_all EQ 12, NOADDR 1 (the anonymous scaffolding entry, unreached by any table), NEQ 0; no-home copies 0; vtgate2 1/1 OK; 0 LNK2005;
- moves 0, expected 0 (tracker already agree_pdb); header policy 0 gained warnings, 2 notes (the test's fixtures).

## The row
- 0x00D109F0 ?BanditKingMissionProcess@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ, 3890 B, RELOCATION_MATCH at
  `/O2 /Oy /W3 /Og- /d2vol9`, test PASS. Ego_r.pdb + FableWin.pdb 0x0368D940 + Ego_d.pdb. Every callee is a landed row.
- Source: the Codex pass 33 king-finish63 candidate (rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/owner-checks/
  king-finish63), unchanged apart from the header comment block. The body is the inline member already in
  engine/CQ_BanditCampBossBattleScript.h (FABLE_RETAIL_BANDIT_KING_MISSION_PASS33 + _ACTOR_PASS33; FableWin module 23 marks it inline);
  the row instantiates it through the candidate's anonymous-namespace member-pointer reference (`BanditKingMissionEntry`, marked as
  scaffolding in the source, emits no named strong function). No header change in this kit.
- Lever (line 2): /Og- + `#pragma optimize("g",on)` + /d2vol9 and the header body's inline_depth(0) brackets, the recipe of the landed
  0x00E19560 SpawnBalverines and of MC2_HC_1.

## Landing
- Queue subject: `land: MC2_BK_1, the bandit king boss thread gets its body, 1 row (missing-code kit MC2_BK_1)`
- Body: `Adds CQ_BanditCampBossBattleScript::BanditKingMissionProcess 0x00D109F0 (Ego_r + FableWin + Ego_d): the boss intro, barrier quest, fight and defeat cutscenes, RELOCATION_MATCH with a passing test. Built from the Codex pass 33 king-finish63 candidate on the inline header body already on the branch.`
