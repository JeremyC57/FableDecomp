# Landing t1b5_b1 (2026-12-08): 0x00D32630 NScript::CQ_EndGameBossBattleScript::JackOfBladesPhaseWatcher

Agent T1B5 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B5.md`), coordinator account A. Batch recipe (batch_template.sh, oracle
`T1B5_b1`): RELOCATION_MATCH + test PASS under strict headers + strict leaf, objcheck9 0 bad, no header touched, no tracker move.
Supersedes `pending/2026-12-08_t1b4_b3_held` (T1B4's b3).

- **Pick-any (EXTRA_RULES 2026-11-24), all four conditions shown** (AGENT_README.md, logs/SYMEQ.txt, logs/pickany_vs_retail.txt, probes/):
  the two NEQ copies (`??1CScriptGameResourceObjectMovieBase@@UAE@XZ` 0x006E7B80 leaf-called, `_Rb_tree<CCharString,STB>::clear`
  0x00CD3699 not leaf-called) are object-identical to landed 0x00D321C0's; ReleaseData<STB> 0x007E70E0 now matches through the owner
  row's per-TU opt-in FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA.
- **Booked:** T3_PORT_QUEUE nf340 (0x006E7B80) line gains 0x00D32630 as an emitter; new line `t1b5_b1 0x00CD3699` (T3_PROPOSED.tsv).
- Scaffolding: `#pragma inline_depth(0)` round the closing `return` (T1B4 device; DEBT in the agent's DEBT.tsv).
