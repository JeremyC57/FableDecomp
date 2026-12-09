# run evfun (agent DEF70, 2026-12-09): the four EH funclet selves of 0x00C2CC60 take the parent's `??1CEventScript@@UAE@XZ` (RN69D-3 (a), F-DEF68-2)

HAND_TABLE_CHANGES is empty. Table-only: SELF_SYMBOLS 4 respells (`??1CEventScript@@QAE@XZ` -> `??1CEventScript@@UAE@XZ`, leaf_given `Unwind@<addr>` kept).
No source, test, header, reloc_bindings, relabel, catalog, T3 or descriptive change. rows/ equals orig/ (the funclet rows only `#include` the parent's TU).
Rows: 0x01213A0B, 0x01213A13, 0x01213A1E, 0x01213A29 (FUNCLETS_DONE.tsv parent 0x00C2CC60; rowchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0,
T3 none, no claim line names them; the parent is A's by the claim line `0x00C2CC60 ... grant taken`). Precedent: nfb16_pkctr1 (funclets 0x012120AC / B4).

## Evidence
- The parent's self line is `??1CEventScript@@UAE@XZ` (self_symbols line 29644 at 1778ef2e76; virtual since nfb12_pkdtor: vtable 0x012B46FC slot 7 is the
  `??_G` 0x00C2D0A0 that calls 0x00C2CC60, bound twice in reloc_bindings as `??1CEventScript@@UAE@XZ 00c2cc60`).
- A funclet's graded symbol is the parent function of the object it is cut from: the four rows compile the parent's source unchanged, whose only
  destructor symbol is the UAE one. The QAE lines are stale table text from before nfb12_pkdtor.

## Gates (evidence/)
- Non-strict and strict: 4 x RELOCATION_MATCH PASS at head, new (= head) and after; strict new v head identical.
- relsym / pk: unchanged from HEAD (92 relsym problems and one reach-only NEQ each on 0x01213A13 / 0x01213A1E, `??1CEventContainer@@QAE@XZ` at
  0x00C22ECC / 0x00C0A66C, all inherited from the parent's row-local models: postsim reads them "debt reach-only NEQ also in HEAD"; 0 holds).
- purity genuine x4; passchk 0 bad; ppcheck 4 same; land_check pre PASS, rest PASS; witness: 4 rows SKIP_FUNCLET, 0 missing pairs.
- vtgate2 / vtmi read BAD at head and new alike (RN67-2: inherited; the parent's five row-local `??_7` lines, DEF68 debt 00c2cc60).
- Tracker (main, fresh before): 0 status moves (the four stay agree_std; their one spelling becomes `??1CEventScript@@UAE@XZ (self)`, the same as the parent 0x00C2CC60, agree_descriptive). EXPECTED_MOVES.tsv is header-only.
