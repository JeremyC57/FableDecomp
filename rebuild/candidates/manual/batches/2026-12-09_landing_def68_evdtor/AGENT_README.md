# run evdtor (agent DEF68, 2026-12-09): 0x00C2CC60 `CEventScript::~CEventScript` binder port onto libpk/PKCTRRedblackTree.h (owner priority; R-NFB16-1)

READ FIRST: HAND_TABLE_CHANGES.tsv is NOT empty (one rewitness line; the template's post stage refuses until the coordinator applies it).
- `??1PKCTRRedblackTree@@QAE@XZ 00c19250`: witness 00c2cc60 -> 00c46860. The line cannot be deleted: the landed, held 0x00C46860 (~CRegionMap, row-local
  PKCTRList / tree model; R-NFB16-2, H-NFB16-1) still has `U ??1PKCTRRedblackTree@@QAE@XZ` in its object (compiled from the worktree source with /EHsc,
  llvm-nm, 2026-12-09). It is the only other landed source that declares a non-virtual `~PKCTRRedblackTree()` (grep over rebuild/src/compiled and
  rebuild/include; 0x00C222D0 declares one but its object references only the constructor). So 0x00C19250 keeps its second (QAE) spelling through
  0x00C46860 alone; delete the line when that row is ported.

This is account B's landed row (batch `2026-12-08_landing_acctB_b12b16`); ported under the claim line `2026-12-09 A 0x00C2CC60 naming granted`.

## Row
| row | self (unchanged) | what |
|---|---|---|
| 0x00C2CC60 | `??1CEventScript@@UAE@XZ` | the row-local non-virtual `class PKCTRRedblackTree` is replaced by `#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23` + `#include "libpk/PKCTRRedblackTree.h"` (the pkctr2 form), one comment block added; nothing else touched |

Object symbols, HEAD v new (llvm-nm): the only change is `U ??1PKCTRRedblackTree@@QAE@XZ` -> `U ??1PKCTRRedblackTree@@UAE@XZ` (plus compiler-local $L / $T
numbers). No gained COMDAT. No header change, no test change, no relabel, no T3 line, no descriptive line. TABLE_CHANGES is empty (the UAE pair is already
bound, witness 00c2dbe0).

## Gates
- Non-strict: HEAD, new and after all RELOCATION_MATCH + test PASS.
- Strict: HEADER_POLICY at HEAD, new and after (not a strict pass either side). NOT identical text: HEAD has two SHARED_HEADER_AVAILABLE warnings
  (PKCTRRedblackTree, CEventScript), new has one (CEventScript). R-NFB11-3 asks for "strict exactly as at HEAD"; here it is the same verdict with one
  warning fewer. The remaining warning needs a full port onto libpk/CEventScript.h, which would respell the five `??_7` lines this row witnesses and needs
  a HandleEvent member in that (B) header: not done, in DEBT.
- Includers: the four EH funclet rows 0x01213A0B / 13 / 1E / 29 (the only sources that include this one; grep) regrade RELOCATION_MATCH PASS, strict and
  non-strict, at HEAD and against the ported parent; their objects then reference the UAE spelling (evidence/INCLUDERS_regrade.txt). They are not rows of
  the run (unchanged sources, as in nfb12_pkdtor).
- relsym: 23 problems at HEAD, new and after (same lines; diff of RELSYM_HEAD v RELSYM_after is empty). pk: 2 EQ + 12 NOADDR at HEAD and new (worktree and
  main tables). postsim: 0 holds. purity genuine / genuine. passchk 0 bad. ppcheck 1 same / 0 DIFF.
- vtgate2 / vtmi: GATE2 BAD on the new object, and the identical output on the HEAD object (five "retail vftable not found" lines for the row-local
  vftable names; evidence/VTGATE2_full.txt). Inherited (RN67-2), not made worse.
- land_check pre: stops at the claim stage as designed (coordinator's claim line); rest PASS (no T3 line, lock or open claim on the row).
- Witness: 6 table lines, 6 reproduced. Tracker (main and worktree): 0 moves (EXPECTED_MOVES.tsv is header only).

## Left
- The funclet selves 0x01213A0B / 13 / 1E / 29 read `??1CEventScript@@QAE@XZ` in self_symbols while the parent is UAE (as at HEAD; not this run's).
- `?HandleEvent@CEventScript@@QAEXPAUCEvent@@@Z` at 0x00C2C8F0 is an other-spelling binder (self `?HandleBlockParryEvent@CCombat_00c2c8f0@@...`), as at HEAD.
