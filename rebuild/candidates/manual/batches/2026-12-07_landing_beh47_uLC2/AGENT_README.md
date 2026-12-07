# runs/uLC2 (BEH45's rows, re-gated by agent BEH47 on wt_BEH47's HEAD, 2026-12-07): CCombatSequenceBase ctor 0x008B0AB0 and PushAction 0x008B0B10 -- READY, lands LAST (after uON1-uON4)

2 rows, sources unchanged from BEH45 / BEH46 (rows/ = BEH46's runs/uLC2/rows; orig/ identical to BEH46's). No HEADERS/ (grades on HEAD alone).

| address | change | grade |
|---|---|---|
| 0x008B0AB0 ??0CCombatSequenceBase@@QAE@AAVCThingCreatureBase@@0@Z | port (self unchanged) onto engine/CCombatSequenceBase.h `_CTOR` | RELOCATION_MATCH PASS |
| 0x008B0B10 ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z | port (self unchanged) onto the header `_ACCESSORS` and the shared push_back | RELOCATION_MATCH PASS |

- Gates on this HEAD: strict 2/2; pk_all NEQ=0; vtgate2 GATE2 OK 2/2; wsweep nothing missing; no table change; relocation symbols logs/relocs.txt (`??_7CCombatSequenceBase@@6B@`,
  the STLport `__copy` / `__destroy_aux` instances bound at 0x008B25C0 / 0x008B3010, and `_M_insert_overflow` 0x008B3350: the def-lane header request, carried).
- **T3_PULL.tsv: the nf303 line (T3_PORT_QUEUE.tsv line 548), verbatim.** nf303 closes with uON1-uON4: the object census of every retail caller of 0x008B0B10
  (uON3 evidence/census_head_standins.tsv) finds the two stand-in AddAction spellings in exactly 27 rows (24 + 3), all ported in uON1-uON4; their table lines are
  deleted in uON3 (`?AddAction@CCombatSequenceBase@@...`) and uON4 (`?AddAction@CCombatSequenceBase_008b0650@@...`). After them 0x008B0B10 carries only
  `?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z` (cumulative trksim $A/ALL_EXPECTED_MOVES.tsv: 0x008B0B10 split_fixable -> agree_pdb, at the uON4 step).
- Post-port symbol scan: the relocation-symbol logs of all 27 ported objects (runs/uON1-uON4/logs/relocs.txt, every symbol each object references) contain no
  `AddAction`, no `_008b0650` scope, no `?Reset@CCountedPointer@@` and no `CCombatAction_<addr>` token: zero hits.
- **nf293 (line 288, 0x008B0AB0, FAMILY UNIT) is NOT pulled**; the family stays open (NOTES.md). land_check pre (no-claim) therefore holds both rows without
  T3PORT (logs/land_check_pre_noclaim.log: `008b0ab0 T3 nf293`, `008b0b10 T3 nf303`) and **PASSES with `T3PORT="008b0ab0:nf293 008b0b10:nf303"`**
  (logs/land_check_pre_noclaim_t3skip.log). Land with that T3PORT; pull only the nf303 line.
- EXPECTED_MOVES on HEAD alone: none (the self spellings are unchanged).
