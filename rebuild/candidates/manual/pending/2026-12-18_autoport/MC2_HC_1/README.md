# MC2_HC_1: CQ_BanditCampBossBattleScript::ProcessHostageCutscenes 0x00D0FE80

Gated KIT_MC2_HC_1_GATES_PASS on origin/FullDecomp 4c392b7263 (logs/land_check.log). Results:
- regrade 1/1 RELOCATION_MATCH with PASS, strict headers + strict leaf;
- pk_all EQ 12, NOADDR 0, NEQ 0; no-home copies 0; vtgate2 1/1 OK; 0 LNK2005;
- moves 0, expected 0 (the tracker already reads 00d0fe80 agree_pdb); header policy 0 gained warnings, 5 notes (the local SpeechMovie
  scopes and the test's fixtures).

## The row
- 0x00D0FE80 ?ProcessHostageCutscenes@CQ_BanditCampBossBattleScript@NScript@@QAEXXZ, 2921 B, RELOCATION_MATCH at
  `/O2 /Oy /W3 /Og- /d2vol9`, test PASS (26 cases). Ego_r.pdb 0x00D14720 + FableWin.pdb 0x0368C0E0 + Ego_d.pdb (q_banditcampbossbattle.hpp
  lines 414-559). Not in the manifest before: BOUNDS line added. Every callee is a landed row.
- Source: the Codex pass 33 selected candidate (rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/owner-checks/
  bandit-gates63/00d0fe80), unchanged apart from the header comment block (description, Inline-budget on line 2, Leaf, Flags, identity,
  callees). Its pass 33 blocker was a test LINK_FAIL (`/alternatename`); the selected test has real fixture definitions and passes linked
  with the row object (verify_and_land behaviour_of's source-object link).
- Lever (line 2): `#pragma inline_depth(0)` around the cancellation returns and the handle / RemoveThing / CreateCreature statements, and
  /Og- + `#pragma optimize("g",on)` + /d2vol9, the same recipe as the landed 0x00E19560 SpawnBalverines (kit g05). No header change.

## Landing
- Queue subject: `land: MC2_HC_1, the bandit camp's hostage cutscene thread gets its body, 1 row (missing-code kit MC2_HC_1)`
- Body: `Adds CQ_BanditCampBossBattleScript::ProcessHostageCutscenes 0x00D0FE80 (Ego_r + FableWin + Ego_d): the hostage watch, the rescue and death cutscenes with their morality changes, and the Gate3 / bandit retaliation, RELOCATION_MATCH with a passing test. Built from the Codex pass 33 selected candidate, whose link blocker the selected test fixes.`
