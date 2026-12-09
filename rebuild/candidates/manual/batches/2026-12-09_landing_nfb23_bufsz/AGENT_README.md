# run bufsz (agent NFB23, 2026-12-09): SalSw wave step 04 -- CSalSwBuffer::Validate / SetSize with their one caller each

HAND_TABLE_CHANGES is empty. No T3 line is set aside. **Header opt-in: HEADERS/engine/CSalSwBuffer.h** (add-only, ppid in logs/ppid.txt).
Independent of runs swleaf / bvleaf (no shared row or table line). Later NFB23 runs that touch CSalSwBuffer.h stack on this header.

4 rows, all ACCEPT; tests unchanged. Base: wt_BEH69 = main at 473921bdeb; orig/ and head/payload.json equal it.

| row | old self | new self | grade (ns / strict) |
|---|---|---|---|
| 0x00C5CEB0 | `?Reset@CAudioRingBuffer@@QAEXXZ` | `?Validate@CSalSwBuffer@@QAEXXZ` | MATCH PASS / PASS |
| 0x00C5A250 | `?SetPlayCursor@CSalSwBaseVoice@@UAEXI@Z` | unchanged (binder port) | RELOCATION_MATCH PASS / PASS |
| 0x00C5CE60 | `?SetCapacity@CAudioRingBuffer@@QAEXK_N@Z` | `?SetSize@CSalSwBuffer@@QAEXI_N@Z` | MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD) |
| 0x00C5A3C0 | `?SizeRing@CSoftwareVoice@@QAEX_N@Z` | `?UpdatePlayBuffer@CSalSwBaseVoice@@IAEX_N@Z` | RELOCATION_MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD) |

- **Names and SDK body comparison (evidence/SDKCMP.txt):** Validate (15 bytes) and SetSize (54 bytes) are byte-identical to the SDK
  SalSwBuffer.obj COMDATs. UpdatePlayBuffer: SDK SalSwBaseVoice.obj COMDAT of the same length (187 bytes, 77 instructions), no structural
  difference, 15 displacement-only differences. All three `one-source:gamecoda-sdk`. Validate and SetSize REPLACE style lines; the
  UpdatePlayBuffer line is new (the address had none).
- **Header opt-in:** `FABLE_RETAIL_CSALSWBUFFER_VALIDATE_SETSIZE` in engine/CSalSwBuffer.h declares `void Validate();` and
  `void SetSize(unsigned int, bool);` (6 added lines, nothing else changed). ppid: 93 landed includers the same, 0 DIFF; the 4 run rows
  DIFF as positive controls; 0 landed files define the macro.
- **Sources:** 0x00C5A250 loses its row-local CAudioRingBuffer view (NFB22 run cur) and calls `m_PlayBuffer.Validate()`. 0x00C5A3C0 is
  re-authored on engine/CSalSwBaseVoice.h (m_BufferDesc, m_PlayBuffer, GetPlatformBufferLoopStart / GetPlatformBufferEnd); its 150-line
  stand-in model is gone, and with it the unused `extern CAudioRingBuffer g_mixRing;` F-NFB22-1 lists for this row.
- **Cut (R-NFB4-2):** 0x00C5CEB0 has one code reference (0x00C5A270 in 0x00C5A250) and one binding (witness 00c5a250); 0x00C5CE60 has
  three code references, all in 0x00C5A3C0, and one binding (witness 00c5a3c0); 0x00C5A3C0 has one caller, 0x00C5ACB0, whose binding
  already spells the new self. x/refgraph.tsv at 473921bdeb.
- **Tables:** SELF_SYMBOLS 3; relabel 3; TABLE_CHANGES 2 deletes + 2 adds (the two callee pairs, in-run witnesses).
- **EXPECTED_MOVES:** 00c5a3c0 split_unknown -> agree_descriptive (00c5ceb0 / 00c5ce60 stay agree_descriptive; 00c5a250 unchanged).
- **Gates (evidence/):** grades head / new / after, ns + strict; relsym 0 problems; pk against main 0 NEQ; witness control 2 of 2,
  derive 0 missing; purity genuine; passchk unchanged tests; land_check pre stops at the claim stage only, lcrest PASS.
