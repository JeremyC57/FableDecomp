# pkdtor (NFB12): the libpk event-script destructors get B's names (acctB_b12b16, NAME_FIXES_QUEUE lines 14452-14460)

B's batch `2026-12-08_landing_acctB_b12b16` landed the CEventScript ctor 0x00C2CBD0 on libpk/CEventScript.h and queued names for the destructors around it. This run respells A's landed rows only. It was built against `$A/base` (the worktree plus the newer main files, including B's 0x00C2CBD0 row).

**Names:** no PDB set has any of these names (checked Ego_r, FableWin and the Ego_d carve). They rest on B's evidence (unwind funclets 0x012139DB..F6, vtable slots) and the libpk headers. So each one gets a line in the root DESCRIPTIVE_NAMES.tsv (basis `best-evidence:libpk-header+vtable`, as B's 0x00C2CBD0 line).

No header changes and no test changes. None of the rows is in UNMATCHED_ROWS, and no B row is edited.

## Rows: 7 land, 3 held
| row | was | now | how |
|---|---|---|---|
| 0x00C2CC60 | `??1CEventScript@@QAE@XZ` | `??1CEventScript@@UAE@XZ` | The row-local CScriptRoot / CEventScript models now carry the header's virtual slots 0..7, so the destructor is virtual. The body is unchanged. |
| 0x00C2C700 | `??1T@@QAE@XZ` | `??1CScriptRoot@@UAE@XZ` | thin row |
| 0x00C2CD90 | `??1T@@QAE@XZ` | `??1?$PKCTRList@UCEvent@@@@UAE@XZ` | thin row |
| 0x00C2D030 | `??1CVtable_012b46b8@@QAE@XZ` | `??1CEventContainer@@UAE@XZ` | thin row |
| 0x00C147D0 | `??1T@@QAE@XZ` | `??1CFlagOverride@@UAE@XZ` | thin row |
| 0x00C2D0A0 | `?CLandscapeBackgroundPatch_vector_deleting_destructor@@..` | `??_GCEventScript@@UAEPAXI@Z` | thin row |
| 0x00C2D080 | the same stand-in | `??_GCEventContainer@@UAEPAXI@Z` | thin row |

A **thin row** has only its header comments, `// Leaf:`, `// Flags: /EHsc` and `#include "../src/compiled/00/c2/CEventScript_CEventScript_00c2cbd0.cpp"`. It takes the pick-any COMDAT that B's landed TU emits (precedents 0x00BBBBA0, 0x00A291A0). B's queue lines note an EQ copy in row 0x00C2CBD0 for each one, and pk confirms it.

The queue marks 0x00C2CD90 and 0x00C147D0 as WEAKER: their bodies are byte-identical to ~CTypedListBase and ~CFlagOverrideBase. Retail has no ICF, and the unwind funclets of 0x00C2CBD0 call these addresses for the derived members, so the derived names are used.

**Held** (HELD.tsv, drafts in held/):
- **0x00C2C6E0 `??_GCFlagOverride`.** On libpk/CEventScript.h it grades DIFFER 27 v 30: the header's implicit inline ~CFlagOverride is inlined into the ??_G, where retail calls 0x00C147D0. It needs a declared `virtual ~CFlagOverride();` (HEADER_REQUESTS.tsv).
- **0x00C2C6B0, the CFlagOverride ctor port.** It is held with 0x00C2C6E0.
- **0x00C38550, queue line 14460.** This is the callee spelling `@SubPeek@8` for B's 0x00C0B7B0 `?Update@CRampedParam@@QAEXM@Z`.
  - Retail 0x00C38550 is a void thiscall that steps a CRampedParam member at +0xC.
  - The row's made-up self returns the callee's value. Respelling the callee to the void Update makes the self void as well, and the self's class is not identified.

## Tables
- **SELF_SYMBOLS.tsv:** 7 lines.
- **TABLE_CHANGES.tsv:** 1 add, `??1CEventScript@@UAE@XZ` -> 00c2cc60, witness 00c2d0a0 (the ??_GCEventScript thin row calls it). The witness stage derived this line (evidence/WITNESS_ADD_1.tsv). No line for the pair exists in reloc_bindings.
  - No delete: no binding names the old QAE / `T` / CVtable / CLandscapeBackgroundPatch spellings for these addresses. The thin rows' old stand-in callee names (`CLandscapeBackgroundPatch_dtor_00c2cc60` and `_00c2d030`) were never bound (they were relsym UNDEF on HEAD).
- **relabel.tsv:** 6 lines (catalog names for the 6 thin rows). 0x00C2CC60 is already catalogued as ~CEventScript.
- **Root DESCRIPTIVE_NAMES.tsv:** 7 lines, one per landed name.

## Gates (evidence/)
| gate | result |
|---|---|
| non-strict | RELOCATION_MATCH x7 (the thin rows need /EHsc); the after sandbox gives the same |
| strict | the 6 thin rows pass. 0x00C2CC60 is HEADER_POLICY, as HEAD (row-local model; HEADER_REQUESTS asks for the libpk HandleEvent declaration that a port needs) |
| pk | 0 NEQ in every object. 0x00C2CC60 gained `??1CScriptRoot`, `??_GCEventScript`, `??_GCScriptRoot` and its `__ehhandler` (14 NOADDR v 12). The thin rows gain B's TU's COMDATs. |
| symeq (evidence/SYMEQ.txt) | `??_GCEventScript`, `??_GCScriptRoot` and `??1CScriptRoot` in 0x00C2CC60's object are identical to the copies in B's 0x00C2CBD0 TU (compiled through thin rows 0x00C2D0A0 / 0x00C2C700) |
| relsym | 184 v HEAD 20 (RELSYM_DIFF.txt). Every new line is an UNDEF vtable-slot name of B's 0x00C2CBD0 TU: the libpk virtuals (`?Register@CEventScript`, `?Add@?$PKCTRList@UCEvent@@`, and so on). They are in no PDB set and no binding, and B's row has the same set. 0x00C2CC60 trades 2 `?v00` stand-ins for 8 libpk slot names plus `??_GCScriptRoot`. |
| vtgate2 / vtmi | BAD for every row, and HEAD is BAD for 5 of them. Every BAD line is `retail vftable not found`: the libpk classes have no RTTI, so vtgate2 cannot locate their vftables. HEAD's 0x00C2D0A0 / 0x00C2D080 were OK only because their standalone stand-ins defined no vftable. B's landed TU gives the same output. No slot mismatch anywhere. |
| ppcheck | same x7 |
| purity | genuine x7 |
| land_check rest | PASS after the claim check |
| tracker | 12 moves (EXPECTED_MOVES.tsv, the lander's tracker): the 7 selves -> agree_descriptive (descriptive_names hook), and the funclets 0x01213A0B / 13 / 1E / 29 / AA0 -> agree_std |

## Re-hand (2026-12-08): the lander's NF532-4 NEQ
The first hand-back was reverted. Post pk found NEQ copies in thin rows 0x00C2C700, 0x00C2CD90, 0x00C147D0 and 0x00C2D0A0:
- `??1CEventContainer@@UAE@XZ`: 25 bytes v retail 73 at 0x00C2D030.
- `??_GCEventContainer@@UAEPAXI@Z`: 45 bytes v retail 30 at 0x00C2D080.

**Cause:** the lander compiles each row with the catalog's `CompilerFlags` (rebuild/build_candidates.ps1), not with the row's `// Flags:` line. Only my local payload reads that line.
- 0x00C2CBD0, 0x00C2CC60 and 0x00C2D030 carry `/O2 /Oy /W3 /EHsc` in the catalog.
- The five thin rows have no CompilerFlags, so they compiled without /EHsc:
  - The 4 rows whose leaf needs no EH frame kept that first compile and emitted the no-EH ~CEventContainer (8 insns).
  - 0x00C2D080 reached /EHsc through the flag sweep.

**Fix:** CATALOG_CHANGES.tsv sets `/O2 /Oy /W3 /EHsc` on 0x00C2C700, 0x00C2CD90, 0x00C147D0, 0x00C2D0A0 and 0x00C2D080. The sources are unchanged.

**New table pair:** with /EHsc, the 0x00C2D080 ??_G calls ~CEventContainer out of line, as retail does. So the witness stage derives one more pair: `add ??1CEventContainer@@UAE@XZ 00c2d030`, witness 00c2d080 (evidence/WITNESS_ADD_2.tsv). It is now in TABLE_CHANGES. No line for that pair exists in the table.

**Re-check:**
- The witness stage was re-run on a sandbox with the catalog change applied (a copy of build_candidates.ps1 in my sandbox; base and the worktree are untouched):
  - all 7 rows RELOCATION_MATCH;
  - 0 slot misses;
  - the only missing pair is the add above.
- evidence/SYMEQ.txt: every gained `??_G` / `??1` copy has one hash across all 6 objects that define it. `??1CEventContainer` is 0bcbd760f854 (19 insns), the same as the coordinator's EQ 0x00C2D030 object. In my pk, ~CEventContainer is 73 bytes and ??_GCEventContainer 30 bytes in every object, matching retail. 0x00C2D080's pk shows ~CEventContainer EQ at 0x00C2D030.
- **Expected R524-1 lines:** `__ehhandler$??1CEventContainer@@UAE@XZ` (0x00C2D030 and the thin rows) and `__ehhandler$??1CEventScript@@UAE@XZ` (0x00C2CC60) are the EH handler statics of the respelt destructors. They are new names for handlers HEAD already had, are NOADDR, and are reachable.
