# run initq (agent NFB24, 2026-12-09): SalSw wave -- CSalBaseVoice::InitQueue with both callers (F-NFB23-1; clears D-NFB23-1)

Stacks on nothing (base wt_BEH69 = main at d6fee8e495; independent of runs initp / createp, no shared row or header).
HAND_TABLE_CHANGES is empty. No T3 line is set aside. No header change (the declaration opt-in
FABLE_RETAIL_CSALBASEVOICE_QUEUE_PORT30 exists). No test change (the three tests are self-contained models).

3 rows, all ACCEPT; orig/ and head/payload.json equal d6fee8e495.

| row | old self | new self | grade (ns / strict) |
|---|---|---|---|
| 0x00C59BC0 | `?BeginSound@CAudioSource@@QAEXPAVCAudioObject@@@Z` | `?InitQueue@CSalBaseVoice@@IAEXPAVCCodaSource@@@Z` | MATCH PASS / PASS |
| 0x00C5B250 | `?PlayQueue@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z` | unchanged (binder port) | RELOCATION_MATCH PASS / PASS |
| 0x00C72FE0 | `?Update@CAudioSource@@UAEJPAVCAudioObject@@_J@Z` | unchanged (binder port) | RELOCATION_MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD: its Leaf line was a prefix) |

- **Name and SDK body comparison (evidence/SDKCMP.txt):** SDK 2.10 CODAApi.lib Release SalBaseVoice.obj defines the protected
  non-virtual; COMDAT of the same 89 bytes / 36 instructions, no structural difference, 2 vtable-displacement differences:
  `one-source:gamecoda-sdk`.
- **Sources:**
  - 0x00C59BC0 is re-authored on engine/CSalBaseVoice.h + engine/CCodaSource.h: `Queue().GetPlayBuffer()`, `Queue().GetPlayTime()`,
    `IsLooping()`, `GetSourcePlayCursor()` (existing header inlines) and the virtuals SetPlayBuffer (slot 18) / SetPlayCursor (slot 14).
    The landed row called slot 14 "SetFormat" on a "format" word; on the headers it is SetPlayCursor(m_cbPlayCursor +0xF0).
  - 0x00C5B250: `InitQueue(pSource)` replaces the row-local CAudioSource view (D-NFB23-1 cleared).
  - 0x00C72FE0: self unchanged; its base is engine/CSalBaseVoice.h in place of the row-local slot list (InitPlay = slot 17,
    m_pcBuffer +0x0C, m_rtBufferPlay +0x10) and the call is `InitQueue(...)` through a pointer cast of its stand-in parameter. Its own
    respell (the OpenAL voice's PlayQueue) is not in scope.
- **Cut (R-NFB4-2):** 0x00C59BC0 has two call sites (0x00C5B26C in 0x00C5B250, 0x00C72FF9 in 0x00C72FE0), both rows of this run, and
  one binding (witness 00c5b250). 0x00C72FE0 is A's landed row (not in UNMATCHED_ROWS.tsv, in no acctB batch).
- **Tables:** SELF_SYMBOLS 1; relabel 1; TABLE_CHANGES 1 delete + 1 add: delete `?BeginSound@CAudioSource@@QAEXPAVCAudioObject@@@Z
  00c59bc0` (00c5b250), add `?InitQueue@CSalBaseVoice@@IAEXPAVCCodaSource@@@Z 00c59bc0` (00c5b250).
- **DESCRIPTIVE_NAMES:** 1 line; 00c59bc0 REPLACES its style line.
- **EXPECTED_MOVES:** none (00c59bc0 stays agree_descriptive: style line -> one-source line; evidence/TRACKER_MOVES.txt is empty).
- **Gates (evidence/):** grades head / new / after, ns + strict; relsym 0 problems; pk against main 0 NEQ (1 EQ, NOADDR header
  inlines); witness control 3 of 3 reproduced, derive 0 missing; purity genuine; passchk OK; land_check pre stops at the claim stage
  only, lcrest PASS.
