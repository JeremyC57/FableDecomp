# Landing t1b9 (2026-12-08): agent T1B9's b1 (0x00DD03D0) and b2 (0x00DD0F60, 0x00DFCC10), three new tier-1b script rows

Agent T1B9 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B9.md`), coordinator account A.
- Rows: 0x00DD03D0 CQ_OrchardFarmRaidScript::ProcessGameRulesEvil (2777 B), its twin 0x00DD0F60 ProcessGameRulesGood (2905 B), and 0x00DFCC10
  CQ_TraderConflictGoodScript::WatchForTradersFreed (2541 B).
- Coordinator grade (batch_template, STRICT_HEADERS + STRICT_LEAF): RELOCATION_MATCH PASS + test PASS for all three; objcheck9 0 bad; no
  vland warning.
- Plain C++ with existing per-TU opt-ins only: no header changed, no pragma. The endless loops use the generated FOR form (GOTCHAS, T1B8).
- reloc_bindings: vland added the two callee bindings each new leaf needs, both callees' own names:
  `?ReplaceQuestCards@CQ_OrchardFarmRaidScript@NScript@@QAEXXZ 00dd0eb0` and `?AttackPeople@CQ_TraderConflictGoodScript@NScript@@QAEXXZ 00dfd600`.
  No new duplicate pair; multi-target lines 21 -> 21.
- Tracker: all three were agree_pdb as bound targets and are now landed. The other moves in the diff come from account B's merged
  b12ab8 landing.
- No account-B address is touched.

## Pick-any (b1, EXTRA_RULES 2026-11-24)
0x00DD03D0 references one NEQ copy, `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` (25 v 66 at 0x006E7B80; its whisper cut-scene exits call
it). All four conditions hold (AGENT_README.md, logs/PKPROOF.txt, SYMEQ_HEAD.txt, COMDATSEL.txt):
1. symeq 7e8ec4a9cd4b, the same as the landed emitters 0x00D321C0 / 0x00D32630 / 0x00D62480 / 0x00D6D670 / 0x00D8BCD0, COMDAT select-any 25;
2. every copy-EQ or copy-free text moves the leaf;
3. nothing else is NEQ;
4. booked: the T3 nf340 0x006E7B80 line names the new emitter.
b2's 0x00DD0F60 needs no copy: dropping b1's declared-only ~CCountedPointer<MovieBase> makes its emitted ~MovieBase match retail.

## Held / next
0x00D767F0 and 0x00D0FE80 are held at `pending/2026-12-08_t1b9_held` (drafts + diagnosis). 18 rows remain (T1B10_ROWS.tsv), queue `PRIORITY t1b10`: 9 not attempted
(0x00E83D50 surveyed in AGENT_NOTES.md), the 2 just held, and the 7 T1B3-held rows. The three 8-14 KB rows (0x00F1CCE0, 0x00CE1C90, 0x00D45DD0)
come last.
