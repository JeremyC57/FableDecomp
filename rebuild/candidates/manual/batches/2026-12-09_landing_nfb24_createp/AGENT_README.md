# run createp (agent NFB24, 2026-12-09): SalSw wave -- the Create pair (CSalSwBaseVoice::Create + CSalBaseVoice::Create) with all callers

**Stacks on run initp** by one header only (HEADERS/engine/CSalSw2DVoice.h = initp's header + the Create opt-in): land initp first. The
two runs share no row. HAND_TABLE_CHANGES is empty. No T3 line is set aside. Header opt-ins in two headers (ppid in logs/ppid.txt). Two
tests are updated (tests/00c5a1d0_test.cpp, tests/00c556e0_test.cpp).

5 rows, all ACCEPT. Base: wt_BEH69 = main at d6fee8e495; orig/ and head/payload.json equal it.

| row | old self | new self | grade (ns / strict) |
|---|---|---|---|
| 0x00C5A1D0 | `?Initialise@CVtable_012B5C60@@UAEJPAVCAudioObject@@@Z` | `?Create@CSalSwBaseVoice@@UAEHPBVCCodaSource@@@Z` | RELOCATION_MATCH PASS / PASS |
| 0x00C596E0 | `?Initialise@CVtable_012B5C10@@UAEJPAVCAudioObject@@@Z` | `?Create@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z` | MATCH PASS / PASS |
| 0x00C5C1B0 | `?Setup@CSoftwareStreamVoice@@UAEJPAUCVoiceDesc_00c556e0@@@Z` | `?Create@CSalSw2DVoice@@UAEHPBVCCodaSource@@@Z` | RELOCATION_MATCH PASS / PASS |
| 0x00C556E0 | `?Create@CSalSw3DVoice@@UAEHPBVCCodaSource@@@Z` | unchanged (binder port) | RELOCATION_MATCH PASS / PASS |
| 0x00C72930 | `?Initialise@CAudioSource@@UAEJPAVCAudioObject@@@Z` | unchanged (binder port) | RELOCATION_MATCH PASS / PASS (strict was LEAF_MISMATCH at HEAD: its Leaf line was a prefix) |

- **Names and SDK body comparison (evidence/SDKCMP.txt, tools/sdkcmp2.py):**
  - 0x00C5A1D0: SDK SalSwBaseVoice.obj COMDAT of the same 29 bytes / 5 instructions, 3 displacement-only differences: `one-source:gamecoda-sdk`.
  - 0x00C596E0: the SDK COMDAT is 11 bytes / 4 instructions, retail 38 / 13 (the native fork also takes the source's EAX source
    pointer): `slot-position (SDK 2.10 fork; body differs)` (R-NFB18-1).
  - 0x00C5C1B0: the SDK's statements, but 96 bytes / 22 instructions v retail 114 / 25 (six gain channels v four: three more stores):
    `slot-position (SDK 2.10 fork; body differs)` by R-NFB23-1's test (the instructions differ). If the coordinator prefers
    one-source for an SDK body that differs only in an array bound, only the basis field of that line changes.
  - The landed row said 0x00C5A1D0's +0xD8 member was unnamed (`f_d8`); on the header it is m_pMixBuffer (SDK +0xD0), not m_nRunOutFrames (+0xD4).
- **Header opt-ins (add-only):**
  - engine/CSalSw2DVoice.h: `FABLE_RETAIL_CSALSW2D_CREATE` declares the public virtual override `Create` (no new slot; 7 added lines,
    above initp's block).
  - engine/CCodaSource.h: `FABLE_RETAIL_CCODASOURCE_SALBASEVOICE_FRIEND` adds `friend class CSalBaseVoice;` (the native Create reads
    the private m_pEAXSource +0xF4 with no accessor call; INFERRED access path, the CSalBuffer.h / CSalOpenALVoice friend precedent; no
    accessor name is invented).
  - ppid against d6fee8e495: 113 landed includers of the two headers the same, 0 DIFF; controls 00c596e0 / 00c5c1b0 DIFF (the other
    three rows define neither macro: control same); 0 landed files define either macro.
- **Sources:**
  - 0x00C5A1D0, 0x00C596E0, 0x00C5C1B0 are re-authored on the shared headers; their stand-in models are gone.
  - 0x00C556E0: `CSalSwBaseVoice::Create(pSource)` replaces the cast through the CSoftwareVoice_00c5a1d0 shell; its test stubs
    `CSalSwBaseVoice::Create` instead (same checks, same PassPattern).
  - 0x00C72930: self unchanged; its base is engine/CSalBaseVoice.h (0x58 bytes, as the old row-local base) and the base call is
    `CSalBaseVoice::Create(...)` through a pointer cast of its stand-in parameter. Its own respell (an OpenAL voice Create) is not in scope.
  - 0x00C5A1D0's test linked the old base stub: tests/00c5a1d0_test.cpp is rewritten over the shared header (stub
    `CSalBaseVoice::Create`; catalog PassPattern `STEALTH_ONCREATE_OK` kept).
- **Cut (R-NFB4-2):** 0x00C5A1D0 has two call sites (0x00C556E9, 0x00C5C1B8) and one binding (witness 00c556e0); 0x00C596E0 has two
  code references (jmp 0x00C5A1E8, call 0x00C72938) and one binding (witness 00c5a1d0); 0x00C5C1B0 has no code reference and no
  binding as a target. All five functions are rows of this run. x/refgraph.tsv regenerated at d6fee8e495. 0x00C72930 is A's landed row
  (not in UNMATCHED_ROWS.tsv, in no acctB batch).
- **Tables:** SELF_SYMBOLS 3; relabel 3; TABLE_CHANGES 2 deletes + 2 adds: delete `?Setup@CSoftwareVoice_00c5a1d0@@UAEJPAUCVoiceDesc_00c556e0@@@Z
  00c5a1d0` (00c556e0), add `?Create@CSalSwBaseVoice@@UAEHPBVCCodaSource@@@Z 00c5a1d0` (00c556e0); delete
  `?Initialise@CVtable_012B5C10@@UAEJPAVCAudioObject@@@Z 00c596e0` (00c5a1d0), add `?Create@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z 00c596e0` (00c5a1d0).
- **DESCRIPTIVE_NAMES:** 3 new lines (00c5a1d0 one-source; 00c596e0 and 00c5c1b0 slot-position). None replaces an existing line.
- **EXPECTED_MOVES (with initp landed):** 00c5a1d0 split_unknown -> agree_descriptive; 00c596e0 standin -> agree_descriptive; 00c5c1b0
  standin -> agree_descriptive (evidence/TRACKER_MOVES_stacked_on_initp.txt also shows initp's own two moves).
- **Gates (evidence/):** grades head / new / after (stacked on initp), ns + strict; relsym 0 problems; pk against main 0 NEQ;
  witness control 8 of 8 reproduced (initp's 3 rows + these 5), derive 0 missing; purity genuine; passchk OK; land_check pre stops at
  the claim stage only, lcrest PASS.
