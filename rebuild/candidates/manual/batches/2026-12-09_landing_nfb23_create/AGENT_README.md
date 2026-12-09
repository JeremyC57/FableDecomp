# run create (agent NFB23, 2026-12-09): SalSw wave step 04 -- CSalSwBuffer::Create with all four callers (SetPlayBuffer, 2D InitPlay, 3D Create, the held ctor)

**Stacks on run bufsz** (HEADERS/engine/CSalSwBuffer.h = bufsz's header + the Create opt-in): land bufsz first. HAND_TABLE_CHANGES is
empty. No T3 line is set aside. Header opt-ins in two headers (ppid in logs/ppid.txt). One test is updated (tests/00c556e0_test.cpp).

5 rows, all ACCEPT. Base: wt_BEH69 = main at 473921bdeb; orig/ and head/payload.json equal it.

| row | old self | new self | grade (ns / strict) |
|---|---|---|---|
| 0x00C5CE00 | `?Init@CAudioRingBuffer@@QAEXPAEKKKKK@Z` | `?Create@CSalSwBuffer@@QAEXPAXIIIII@Z` | MATCH PASS / PASS (strict was HEADER_POLICY at HEAD) |
| 0x00C5A2E0 | `?SetBuffer@CSoftwareVoice@@UAEXPAVCSoundBuffer@@_N@Z` | `?SetPlayBuffer@CSalSwBaseVoice@@MAEXABVCSalBuffer@@_N@Z` | RELOCATION_MATCH PASS / PASS |
| 0x00C5C290 | `?OpenScratchStream@CAudioDevice_00c5c290@@QAEXXZ` | `?InitPlay@CSalSw2DVoice@@MAEXXZ` | RELOCATION_MATCH PASS / PASS |
| 0x00C556E0 | `?Create@CSalSw3DVoice@@UAEHPBVCCodaSource@@@Z` | unchanged (binder port) | RELOCATION_MATCH PASS / PASS |
| 0x00C5B1A0 | `??0CSoftwareVoice@@QAE@XZ` | unchanged (binder port; the forced flip stays HELD) | RELOCATION_MATCH PASS / PASS (strict was HEADER_POLICY at HEAD) |

- **Names and SDK body comparison (evidence/SDKCMP.txt):** Create is byte-identical to the SDK SalSwBuffer.obj COMDAT (56 bytes).
  SetPlayBuffer: SalSwBaseVoice.obj, same 222 bytes / 90 instructions, 10 displacement-only differences. 2D InitPlay: SalSw2DVoice.obj,
  same 55 bytes / 20 instructions, 3 displacement-only differences. All `one-source:gamecoda-sdk`.
- **F-NFB22-2 (0x00C5C290):** the 2D identity of the vtable 0x012B5D70 rests on (1) its constructor 0x00C3F760, which the landed
  CSalPlatform row 0x00C3F800 binds as `??0CSalSw2DVoice@@QAE@XZ`, and (2) this body, which is the SDK's CSalSw2DVoice::InitPlay
  instruction for instruction. The static storage 0x0143BFA8 it aligns becomes the SDK private static
  `?m_asFrameBuffer@CSalSw2DVoice@@0PAFA` (this row was the only witness of `?g_audioScratch@@3PAEA`).
- **Header opt-ins (add-only):**
  - engine/CSalSwBuffer.h: `FABLE_RETAIL_CSALSWBUFFER_CREATE` declares `void Create(void*, unsigned int x5);` (5 added lines, after
    bufsz's block).
  - engine/CSalSw2DVoice.h: `FABLE_RETAIL_CSALSW2D_INITPLAY` declares the protected virtual override `InitPlay()` (no new slot) and
    `static short m_asFrameBuffer[];` (9 added lines).
  - ppid against 473921bdeb: 93 landed includers of the two headers the same, 0 DIFF; the 5 run rows DIFF as controls; 0 landed files
    define either macro.
- **Sources:**
  - 0x00C5A2E0 and 0x00C5C290 are re-authored on the shared headers; their stand-in models are gone. 0x00C5A2E0's GetDesc call now
    spells the header's `?GetDesc@CSalBufferBase@@QBEABU_CBUFFERDESC@@XZ`, one of the four spellings already bound to 0x00C3C4A0
    (F-NFB22-3; the `?GetDesc@CSoundBuffer@@...` line keeps its witness 00c43390).
  - 0x00C556E0: the row-local CAudioRingBuffer shell is gone; `m_FrameBuffer.Create(...)`. Its test stubbed the old spelling, so
    tests/00c556e0_test.cpp stubs `CSalSwBuffer::Create` instead (same checks, same PassPattern).
  - 0x00C5B1A0 (held ctor): only the two Create calls change, through `reinterpret_cast<CSalSwBuffer&>` of the stand-in rings; its
    row-local copy of CCodaObjectBase is replaced by the shared header (that is what clears HEADER_POLICY). Self, stand-in classes and
    the four stand-in statics are unchanged. Its funclets 0x012162F0 / 0x012162F8 `#include` it: regraded in the after sandbox,
    RELOCATION_MATCH PASS ns + strict (evidence/FUNCLETS_after.txt).
- **Cut (R-NFB4-2):** 0x00C5CE00 has five call sites in four functions (0x00C556E0, 0x00C5A2E0, 0x00C5B1A0 x2, 0x00C5C290), all rows of
  this run, and two bindings (witnesses 00c5c290, 00c556e0). 0x00C5A2E0 and 0x00C5C290 have no code reference and no binding as a
  target. 0x0143BFA8 is referenced by 0x00C5C290 only. x/refgraph.tsv at 473921bdeb.
- **Tables:** SELF_SYMBOLS 3; relabel 3; TABLE_CHANGES 3 deletes + 2 adds:
  delete `?Init@CAudioRingBuffer@@QAEXPAEKKKKK@Z 00c5ce00` (00c556e0), delete `?Open@CAudioStream_00c5c290@@QAEXPAEKJKPAX1@Z 00c5ce00`
  (00c5c290), add `?Create@CSalSwBuffer@@QAEXPAXIIIII@Z 00c5ce00` (00c556e0); delete `?g_audioScratch@@3PAEA 0143bfa8` (00c5c290), add
  `?m_asFrameBuffer@CSalSw2DVoice@@0PAFA 0143bfa8` (00c5c290).
- **DESCRIPTIVE_NAMES:** 4 lines. 00c5a2e0 REPLACES its style line; 0143bfa8 REPLACES the style data line `?g_audioScratch@@3PAEA`;
  00c5ce00 and 00c5c290 are new.
- **EXPECTED_MOVES (with bufsz landed):** 00c5c290 standin -> agree_descriptive; 00c5ce00 split_unknown -> agree_descriptive
  (evidence/TRACKER_MOVES_stacked_on_bufsz.txt also shows bufsz's own 00c5a3c0 move; evidence/TRACKER_MOVES.txt was run without
  bufsz's descriptive lines and is superseded).
- **Gates (evidence/):** grades head / new / after (stacked on bufsz), ns + strict; pk against main 0 NEQ; witness control 15 of 15,
  derive 0 missing; relsym's 3 lines are the new static (bound by this run's add) and two stand-in vftable symbols of the held ctor
  that HEAD emits too (`??1CCodaVoice`, `??_GCSoftwareVoice`); purity genuine; passchk OK; land_check pre stops at the claim stage
  only, lcrest PASS.
