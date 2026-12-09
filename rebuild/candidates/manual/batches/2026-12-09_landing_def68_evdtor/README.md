# Landing def68_evdtor (2026-12-09): B's 0x00C2CC60 `CEventScript::~CEventScript` onto libpk/PKCTRRedblackTree.h (owner, R-NFB16-1)

Agent DEF68 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF68.md`, scope item 0), coordinator account A. Agent README: AGENT_README.md.
The owner answered R-NFB16-1 through B's log line of 2026-12-09 ("yes, tell A to do it immediately"); B's claim line `0x00C2CC60 granted`.
This is the one B row A ports.

- Row 0x00C2CC60, self unchanged `??1CEventScript@@UAE@XZ`, bytes unchanged. The row-local tree class is replaced by the pkctr2 define +
  include. Object HEAD v new: the only symbol change is `??1PKCTRRedblackTree@@QAE@XZ` -> `...@@UAE@XZ`.
- By hand: the line `??1PKCTRRedblackTree@@QAE@XZ 00c19250` is rewitnessed 00c2cc60 -> 00c46860, not deleted: the held 0x00C46860
  (~CRegionMap, R-NFB16-2 open) still calls the QAE spelling.
- B's four funclet rows 0x01213A0B / 13 / 1E / 29 include this source; they regrade RELOCATION_MATCH PASS strict and non-strict (agent
  evidence/INCLUDERS_regrade.txt). Not rows of the run.
- No header, respell, T3 or descriptive change; tracker 0 moves.
- Gates: pre PASS (after closing B's `granted` claim line with a `done` line: land_check reads an open claim naming the row as a hold);
  lander 1 landed, 0 held; multi-target 21 -> 21; pk --leaf OK (0 NEQ); re-witness 1 of 1, control 6 of 6; post PASS.
- Not clean, inherited from HEAD: strict stays HEADER_POLICY (one SHARED_HEADER_AVAILABLE warning left, CEventScript; clearing it needs a
  full port onto libpk/CEventScript.h, in the agent's DEBT); vtgate2 BAD with the same five lines as HEAD (RN67-2); relsym same 23 lines.
