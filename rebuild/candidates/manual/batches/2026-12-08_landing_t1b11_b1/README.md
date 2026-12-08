# Landing t1b11_b1 (2026-12-08): 0x00E06440 NScript::CQ_TraderEscortScript::WatchForMissionRules

Agent T1B11 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B11.md`, `PRIORITY t1b11`), coordinator account A. Agent README: AGENT_README.md.

## The row
- New row, 4596 bytes. It grades RELOCATION_MATCH + test PASS under strict headers and strict leaf.
- Plain C++: no pragma, no flags, no header change.
- Two inferred statements (AGENT_DEBT.tsv).

## Landing (batch_template)
- vland: 1 win, landed.
- reloc_bindings: 0 / 0 / 0.
- objcheck9: 0 bad of 1.
- Tracker: exactly 1 move, 0x00E06440 newly landed (agree_pdb).
- Multi-target lines: 21 -> 21. The AutoTinyThunkTarget line is pre-existing.

## Pick-any debt, booked in T3_PORT_QUEUE (T3_PROPOSED.tsv)
- **0x006E7B80 `??1CScriptGameResourceObjectMovieBase@@UAE@XZ`:** 25 B v 66, leaf-referenced.
  - It is symeq 7e8ec4a9cd4b to the landed copies of 0x00D32630 / 0x00D6D670.
  - This is the 2026-11-24 case, and the nf340 emitter list.
- **0x004115A0 `??8?$CBasicString@D@@QBE_NPBD@Z`:** 20 B v 88. It is not leaf-referenced and is bound at HEAD.
  - It is identical to the copy in the landed same-TU row 0x00E07640.
  - This is the 2026-11-21 case.
