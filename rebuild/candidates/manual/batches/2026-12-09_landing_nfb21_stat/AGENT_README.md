# run stat (agent NFB21, 2026-12-09): SalSw wave step 03, sub-run 1 -- the four static-storage rows as the SDK static definitions (R-NFB2-2)

4 rows, all ACCEPT. One source, no header change.
- **Grades:** RELOCATION_MATCH PASS non-strict and strict. Strict was LEAF_MISMATCH on 01224be0 / 01224c00.
- **pk** against main + the run: every function of the TU is EQ at its retail address (3 EQ per object, 0 NEQ).

Built on wt_BEH69 at 5318520e78. orig/ and head/payload.json equal main: these 4 rows are unchanged since then.

## Source (rows/<a>.cpp: the same body, each with its own `// Leaf:`)
```
#define FABLE_RETAIL_CSALSWBUFFER_STATIC_CTOR_PASS30   // out-of-line CSalSwBuffer() (0x00C5D0A0), existing opt-in
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS / FABLE_RETAIL_CSALSWBUFFER_ISEMPTY / FABLE_RETAIL_CSALSW_UPDATE_PASS30   // the static declarations
#include "engine/CSalSwBaseVoice.h"
CSalSwBuffer CSalSwBaseVoice::m_FormatBuffer;
CSalSwBuffer CSalSwBaseVoice::m_ProcessBuffer;
```
- **Ruling:** R-NFB2-2 (BRIEF_NFB4: "the forced self flips are accepted (no friend opt-in); the four static-storage rows become the SDK static
  definitions").
- **Names and order come from the GameCODA SDK object** (NFB18's x/sdk/SalSwBaseVoice.obj).
  - `B ?m_ProcessBuffer@CSalSwBaseVoice@@0VCSalSwBuffer@@A` at +0 and `?m_FormatBuffer@...@1...` at +0x20.
  - `_$E1` (m_FormatBuffer init) / `_$E2` (its atexit dtor) / `_$S3` / `_$E4` (m_ProcessBuffer init) / `_$E5` / `_$S6`.
  - Our object reproduces exactly that symbol set and .bss layout.
  - Retail agrees: 0x01224BE0 (initializes 0x0143BF88) precedes 0x01224C00 (0x0143BF68), and 0x0122AE40 precedes 0x0122AE50. So 0x0143BF68 =
    m_ProcessBuffer and 0x0143BF88 = m_FormatBuffer, 0x20 apart.
- **One difference from the SDK build:** SDK _$E2 / _$E5 inline ~CSalSwBuffer (a vptr store). Retail jumps to the out-of-line 0x00C3E4C0
  (??1CSalSwBuffer@@UAE@XZ, landed NFB20 e4c0), which the default header declaration reproduces.
- **Access:** both statics are non-public (SDK mangling `0` private / `1` protected). A namespace-scope definition is legal whatever the access.

| row | self | was |
|---|---|---|
| 0x01224BE0 | `_$E1` (m_FormatBuffer initializer) | `_$E1`, source a row-local CStatic_00c5d0a0 g_CStatic_00c5d0a0_0143bf88 |
| 0x0122AE40 | `_$E2` (its atexit destructor thunk) | ?GlobalMethodTailThunk_0122ae40@@YIXXZ (an AutoTinyThunkTarget cast) |
| 0x01224C00 | `_$E4` (m_ProcessBuffer initializer) | `_$E1`, source g_CStatic_00c5d0a0_0143bf68 |
| 0x0122AE50 | `_$E5` (its atexit destructor thunk) | ?GlobalMethodTailThunk_0122ae50@@YIXXZ |

Tests: 4 unchanged standalone fixtures; each prints its catalog PassPattern (passchk). The fixtures still use the old stand-in names
(cosmetic).

## Cut (R-NFB4-2)
- **Function references** (XREFS.txt): 01224BE0 -> 0122AE40 and 01224C00 -> 0122AE50 (atexit pushes; inside the cut). The two initializers sit
  in the CRT initializer table (.data 0x01374980 / 84). Nothing else references any of the four.
- **The data addresses 0x0143BF68 / 0x0143BF88** are referenced by 0x00C5A2A0 / 0x00C5AF50 / 0x00C5B1A0 / 0x00C5B480 / 0x00C5B7C0 /
  0x00C5A5B0 / ...
  - Those rows keep their own spellings and bindings (g_mixRing / g_monoRing). Their flips are sub-run 2 (the forced flips, R-NFB2-2).
  - Each static still has 2 spellings, now `{g_mixRing, m_ProcessBuffer}` and `{g_monoRing, m_FormatBuffer}`; the stand-in g_CStatic_* goes.
    The split does not widen.
  - The thunks' unbound g_AutoTinyThunkObject_* disappear (F-NFB20-3 closes).
- **Account B's 0x00C5B7C0 (fixed point; untouched):** it already references `?m_ProcessBuffer@CSalSwBaseVoice@@0VCSalSwBuffer@@A`, unbound today
  (relsym UNDEF, F-NFB4-2). This run's add binds exactly that symbol at 0x0143BF68. The HEAD object, compiled read-only, is RELOCATION_MATCH
  PASS, and pk_all gives the same result with and without the adds (evidence/B_FIXEDPOINT.txt).
- **0x00C5D0A0** (the CSalSwBuffer ctor) has no row. Its bindings become `??0CSalSwBuffer@@QAE@XZ` (this run) and `??0CAudioRingBuffer`
  (witness 0x00C3F760, a later step-03 binder).

## Tables
- **SELF_SYMBOLS:** 4 (01224be0 spelling unchanged, the other three respelt).
- **TABLE_CHANGES:** 3 deletes (the stand-in ctor and both stand-in statics) and 5 adds:
  - ??0CSalSwBuffer@@QAE@XZ 00c5d0a0;
  - m_FormatBuffer 0143bf88, m_ProcessBuffer 0143bf68;
  - `_$E2` 0122ae40, `_$E5` 0122ae50 (static symbols; the existing `_$E2` lines target other addresses).
  One add per (symbol, target).
- **HAND_TABLE_CHANGES:** none.
- **relabel:** 4, in the manifest's own `dynamic initializer for` / `dynamic atexit destructor for` style, class `_global`.
- **DESCRIPTIVE_NAMES:** none. The selves are compiler-generated object symbols, reproduced from the SDK definitions; no made-up name.
- **T3_PULL / CATALOG_CHANGES:** none.

## Gates (evidence/)
- **Grades:** GRADE_{head,new,after}_{ns,st}.txt.
- **relsym at $W:** 4 x `??0CSalSwBuffer@@QAE@XZ` UNDEF. relsym reads only the run's SELF; this run's add binds it.
- **pk** (PK_MAIN_RUN.txt): 0 NEQ, all EQ.
- **Witness:** control 5 of 5 reproduced; derive 0 missing. The other_spelling pairs predate the run: ??0CSalSwBuffer v the binder
  0x00C3F760's ??0CAudioRingBuffer at 00c5d0a0 (sub-run 2+), and _atexit v _atexit_impl.
- **Tracker:** 01224c00 / 0122ae50 standin -> agree_unverified. 01224be0 / 0122ae40 stay standin: `_$E1` / `_$E2` are static symbols that many
  TUs reuse, so the tracker cannot single them out (EXPECTED_MOVES.tsv).
- **After sandbox:** 4/4 PASS both modes.
- **land_check:** pre stops at the claim stage. lcrest PASS (holds, results, stale: orig and payload equal HEAD).
- **purity:** 4 genuine / genuine. **passchk:** 4 unchanged tests.
- **The template's post stage** needs no HAND_TABLE_CHANGES here: there are none.

## Next (step 03, sub-run 2: the forced flips)
- **0x00C5AF50 / 0x00C5B480** are already CSalSwBaseVoice members (ProcessSilence / ProcessSamples). Their port swaps the extern
  g_mixRing / g_monoRing casts for the members m_ProcessBuffer / m_FormatBuffer: binder ports, selves unchanged.
- **Then 0x00C5A2A0 / 0x00C5A5B0 / 0x00C5B1A0** (+ funclets 012162F0 / 012162F8, D-NFB20-2), with 0x0143C5C0 / 0x0143CBC0 (g_mixRingData /
  g_monoRingData, both witness 00c5b1a0).
