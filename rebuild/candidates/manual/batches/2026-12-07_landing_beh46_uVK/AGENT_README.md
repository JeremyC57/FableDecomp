# runs/uVK (agent BEH46, 2026-12-07): CCreatureAction_VillagerAttackKnockdown ctor 0x0097CF90 with its slots Clone 0x0097D1C0 / IsBlockable 0x0097D0E0 (landing beh45 ruling 2) -- READY (T3PORT)

3 rows, ACCEPT 3/3 strict headers + strict leaf (BEH45's held_vk drafts, unchanged code). Grades on HEAD alone.

| address | change | grade |
|---|---|---|
| 0x0097CF90 ??0CCreatureAction_VillagerAttackKnockdown@@QAE@AAVCThingCreatureBase@@0_N@Z | port + respell from the pointer form (Ego_r 0x009A2B60 + FableWin 0x02C75030; reference form already bound, witness 0x00908A20) | RELOCATION_MATCH PASS |
| 0x0097D1C0 ?Clone@CCreatureAction_VillagerAttackKnockdown@@UBEPAVCCreatureActionBase@@XZ | port + respell from `?Clone@...@@QAEPAUCBase_0062f3b0@@XZ`: the implicit copy ctor now copies Blockable only | RELOCATION_MATCH PASS |
| 0x0097D0E0 ?IsBlockable@CCreatureAction_VillagerAttackKnockdown@@UBE_NXZ | port + respell from the stand-in `..._Methods@@QAEEXZ` | MATCH PASS |

- **Header** CCreatureAction_VillagerAttackKnockdown.h: new `FABLE_RETAIL_CCREATUREACTION_VILLAGERATTACKKNOCKDOWN_NATURAL_TAIL` (the BEH41 BanditKingAttack form):
  pack 4 and no `_pad_0x115[3]` member (and its offsetof assert) inside the VIRTUAL_MODEL branch; sizeof 0x118 and Blockable +0x114 unchanged (asserts). All three
  rows define it. hdrcheck2 default + every macro `=same`, includer proof 5/5 SAME (logs/).
- vtgate2: the two vtable emitters read BAD at slots 11 / 29 against HEAD (the made-up selves this run respells); with this run's SELF_SYMBOLS as VTG_EXTRA both read
  81/81 OK, ??_E slot 0 bytes EQ 0x0097D130 (logs/vtgate2_extra.txt). pk_all NEQ=0.
- **T3:** 0x0097D0E0 is named by nf319 / nf322 / nF325 (port lines): this run ports it, so the three lines are in T3_PULL.tsv; land_check pre (no-claim) holds
  without T3PORT and PASSES with T3PORT="0097d0e0:nf319 0097d0e0:nf322 0097d0e0:nF325" (logs/land_check_pre_noclaim_t3port.log).
- No table change (every callee spelling bound; the old selves have no table line). EXPECTED_MOVES 3 -> agree_pdb.
