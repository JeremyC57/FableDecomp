# run ip (agent NFB34, 2026-12-09): 0x00C72AF0 off the stand-in platform binder

**Needs at landing:** HAND_TABLE_CHANGES (1 rewitness). No header, no self change, no TABLE_CHANGES line, no relabel, no descriptive
line, no catalog change, no T3 pull, no tracker move.
**Base:** wt_BEH69 = main 1ba66c6999, no stack; independent of runs d70 / q2 / rvb / rel.

| row | self (unchanged) | change |
|---|---|---|
| 0x00C72AF0 | `?InitializeProperties@CAudioSource@@QAEKPAVCAudioObject@@PBUCAudioSourceProperties@@_J@Z` | caller port: `g_OpenAL.SourceF(SourceId, 0x1021, 0.0f)` (SDK header inline, expanded) replaces the row-local `struct CAudioContext` model |

Not in the brief's list: the compiled census found the row binding the stand-in `?GetProcAddress@CAudioContext` (evidence/
GPA_STANDIN_CENSUS_compiled.txt). It uses B's existing PLAYQUEUE_PASS31 path (the only one with an inline SourceF body), which needs
QUEUE_CORE_PASS31 and `#include "engine/CCodaSource.h"` first (as B's landed 0x00C73050 does). No header change.
The row was the table witness of `?g_AudioContext@@3UCAudioContext@@A` -> 0x0143BDB0; that stand-in line stays (the create / release
unit still binds it) and moves to witness 0x00C57460 (evidence/REWITNESS_CHECK.txt, RN-NFB31-4 form).

## Not clean / inferred
- ownchk prints ACCTB(b12b18) for the row: a mention in B's notes, not a landed row (evidence/OWNERSHIP.txt has the text). My reading;
  the coordinator should re-check at landing.
- The row keeps its stand-in class CAudioSource / CAudioObject / CAudioSourceProperties and its descriptive self (it is called from
  CSalOpenALVoice::CalcParams 0x00C72E00, so it is probably a CSalOpenALVoice member: not examined).
- D-NFB32-1 stays open. Test unchanged (HEAD standalone test).
## Gates
evidence/GATES.txt.
