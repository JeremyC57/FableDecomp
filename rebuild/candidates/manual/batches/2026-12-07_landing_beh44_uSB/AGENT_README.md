# runs/uSB (agent BEH44, 2026-12-07): CCombatSequenceBase::IsNextActionInSequenceStrikeAction / GetNextActionInSequence and their callee ReinitialiseActionID -- READY

The two named CCombatSequenceBase rows of the OnCreate pass (0x008B0750 / 0x008B0780, row-local CCombatAction + made-up `CCombatSequenceBase_Retail`
selves) and the callee port the second one needs.

| address | change | grade |
|---|---|---|
| 0x008B0750 | port + respell `?IsNextActionInSequenceStrikeAction@CCombatSequenceBase_Retail@@QAE_NXZ` (made-up, no Leaf line) -> `?IsNextActionInSequenceStrikeAction@CCombatSequenceBase@@QBE_NXZ` (Ego_r + FableWin; the existing binder line, witness 0x006ED030) on CCombatSequenceBase.h NEW `_NEXTACTION`, CCombatAction.h and the header's `std::vector<CCombatAction>`. vslot 16 is IsPartOfComboChain: retail vftable 0x01259E44 slot 15 is 0x0062EA30 CCombatActionBase::IsStrikeAction (FableWin ?IsStrikeAction@CCombatActionBase@@UBE_NXZ), slot 16 is 0x006926B0 in the CCreatureActionBase range, matching the header order | MATCH PASS strict, first attempt |
| 0x008B0780 | port + respell `?GetNextActionInSequence@CCombatSequenceBase_Retail@@QAEPAVCCombatActionBase@@XZ` -> `?GetNextActionInSequence@CCombatSequenceBase@@QAEPAVCCombatActionBase@@XZ` (Ego_r + FableWin; existing binder, witness 0x006EB600); NCreatureMode::IsIncapacitated (engine/NCreatureMode.h under CTCTARGETINGAI_ATTACK), CThing::IsDead, the PDB ReinitialiseActionID | RELOCATION_MATCH PASS strict, first attempt |
| 0x00692450 | port + respell the free stand-in `?CCreatureActionBase_ReinitialiseActionID@@YIXPAVCCreatureActionBase@@@Z` -> `?ReinitialiseActionID@CCreatureActionBase@@QAEXXZ` (Ego_r 0x00518DA0 + FableWin 0x01DB53C0) on CCreatureActionBase.h NEW `_REINITIALISEACTIONID`; its counter `?g_actionid@@3KA` -> the private static `?StaticCurrentActionID@CCreatureActionBase@@0JA` (Ego_d carved PUB32 only: one PDB, used as proven) | RELOCATION_MATCH PASS strict, first attempt |

- TABLE_CHANGES: 2 replaces, each witnessed by a run row and emitted by no other row (grep of rebuild/src): the callee line
  `?ReinitialiseActionID@CCombatActionBase@@QAEXXZ` (made-up, witness 0x008B0780) -> the PDB spelling; `?g_actionid@@3KA` (witness 0x00692450) ->
  `?StaticCurrentActionID@CCreatureActionBase@@0JA` at 0x013BA8B4. The address keeps two other made-up spellings, witnessed by rows outside this run
  (`?g_NextCreatureActionID@@3JA` 0x00693B30, `?NextActionID@CCreatureActionBase@@2JA` 0x00693C70): a lead, not a HAND line (both rows still emit them).
- Headers (neither in BRIEF_DEF36.md's set; checked against every DEF brief): engine/CCombatSequenceBase.h (NEW `_NEXTACTION`: two public declarations
  before `private:`, a guarded forward `class CCombatActionBase;`; its assert already pinned) and engine/CCreatureActionBase.h (NEW
  `_REINITIALISEACTIONID`: public ReinitialiseActionID + private static StaticCurrentActionID, inserted before the `protected:` member block, so no access
  change for later lines). hdrcheck2: both CHANGED, default and every macro `=same`; includer proof 1838 / 1838 SAME (logs/incproof_*).
- Gates: strict headers + strict leaf 3/3; pk_all NEQ=0 x3; vtgate2 GATE2 OK 3/3 (no vtable emitted); relocation symbols: the two NOBIND are the
  replace targets above; wsweep nothing missing after TABLE_CHANGES; trksim2 (EXPECTED_MOVES.tsv): 0x00692450 split_unknown -> agree_pdb,
  0x008B0750 / 0x008B0780 split_fixable -> agree_pdb, 0x013BA8B4 split_unknown -> split_fixable; land_check pre (no-claim) PASS (re-run after a
  comment-only correction of the StaticCurrentActionID source line).
- Tests: HEAD's registered standalone tests, unchanged.
