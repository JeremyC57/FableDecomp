# run u2a (agent NFB27, 2026-12-09): SalSw unit U2, the software-voice constructors (18 rows)

**Needs at landing:** T3_PULL.tsv has two lines (nf370 0x00C3F600, nf334 0x00C3F760; R-NFB25-4). CATALOG_CHANGES has 2 lines (/EHsc for the thin rows
0x00C3F600 / 0x00C3F640; apply after the pre step). HEADERS/ has three headers, all add-only opt-ins (no macro is retired). HAND_TABLE_CHANGES is empty.

Base: wt_BEH69 = main at 1778ef2e76 (run nfb26 u1 landed). Stacks on nothing open; shares no row with another open run. All 18 rows ACCEPT.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C5B1A0 | `??0CSoftwareVoice@@QAE@XZ` -> `??0CSalSwBaseVoice@@QAE@XZ` | on engine/CSalSwBaseVoice.h; the stand-in members and statics are gone |
| 0x012162F0 / 0x012162F8 | funclets of 0x00C5B1A0 | comment + parent self |
| 0x00C6B9A0 | `??0CStateVariableFilter@@QAE@XZ` -> `??0CSalSwFilter@@QAE@XZ` | on engine/CSalSwFilter.h (SDK byte-identical) |
| 0x00C5D0A0 | `??0CAudioRingBuffer@@QAE@XZ` -> `??0CSalSwBuffer@@QAE@XZ` | on engine/CSalSwBuffer.h (SDK-identical; name already bound) |
| 0x00C5D0C0 | `?VecDel@T@@QAEPAXI@Z` -> `??_GCSalSwBuffer@@UAEPAXI@Z` | thin row of 0x00C5D0A0 |
| 0x00C3F760 | `??0CAIStateGroupBase@@QAE@XZ` -> `??0CSalSw2DVoice@@QAE@XZ` | on engine/CSalSw2DVoice.h (T3 nf334 pulled) |
| 0x01215220 | funclet of 0x00C3F760 | comment + parent self |
| 0x00C3F600 | `??0C3DAnimationUtil@@QAE@XZ` -> `??0CSalSwVoice@@QAE@XZ` | thin row of 0x00C3F760 (implicit constructor; T3 nf370 pulled); + /EHsc |
| 0x00C3F640 | stand-in free function -> `??_GCSalSwVoice@@UAEPAXI@Z` | thin row of 0x00C3F760; + /EHsc |
| 0x00C555E0 | `??0CLandscapeBackgroundTreeNode_00c555e0@@QAE@XZ` -> `??0CSalSw3DVoice@@QAE@XZ` | on engine/CSalSw3DVoice.h |
| 0x012161F0 / 0x012161F8 | funclets of 0x00C555E0 | comment + parent self |
| 0x00C6BFF0 | `??0CTreePointer_00c555e0@@QAE@XZ` -> `??0CSalIIRFilter@@QAE@XZ` | on engine/CSalIIRFilter.h (SDK byte-identical) |
| 0x00C3F970 / 0x00C3EBB0 | unchanged (`?Create_CAIStateGroupBase_00c3f970...`, `?Create_CObject_00c3ebb0_00c3ebb0...`) | calls-only ports: `new CSalSw2DVoice` / `new CSalSw3DVoice`; full Leaf line |
| 0x01215260 / 0x01215120 | funclets of the two factories | source unchanged (regrade) |

## Why one run and not three (verified unless marked)
- The brief asked for 0x00C5B1A0 first, then the 2D side, then the 3D side. One name per address ties them: the old spelling
  `??0CSoftwareVoice` is bound through its caller 0x00C3F600, and callers.py finds three callers in all (0x00C3F603, 0x00C3F77D, 0x00C555FD).
  Each caller is a constructor whose natural translation unit on the existing headers gave retail's bytes at the first compile, so the port of
  each caller IS its respell; a stand-in port would have been more text and left three stand-in classes. evidence/CLOSURE.txt.
- 0x00C3F600 (`??0CSalSwVoice`) and 0x00C3F640 (`??_GCSalSwVoice`) have no source of their own: the 2D constructor's TU emits both byte-equal
  (the implicit members of the base). 0x00C3F600 has no retail reference at all (callers.py and xrefs.py: 0).
- Forced by the respells: 0x00C6B9A0 (bound `??0CStateVariableFilter`, witness 0x00C5B1A0), 0x00C6BFF0 (bound `??0CTreePointer_00c555e0`, witness
  0x00C555E0), 0x00C5D0A0 (bound `??0CAudioRingBuffer`, witness 0x00C3F760, next to the real `??0CSalSwBuffer`, witness 0x01224BE0) with its
  vftable's slot 0 0x00C5D0C0, and the two factory rows 0x00C3F970 / 0x00C3EBB0 that bound stand-in spellings of the 2D / 3D constructors.
- NOT in this run (the 2D-side and 3D-side leftovers, each its own cut; HELD / DEBT D-NFB27-1, F-NFB26-2): the slot rows whose self is still a
  stand-in. 2D vftable 0x012B5D70: slot 0 0x00C3F6B0 (`??_E`) with 0x00C3F630 (`??1CSalSw2DVoice`), slot 25 0x00C5CDC0 (SDK-equal
  `?MixReverbInput@CSalSw2DVoice`), slot 26 0x00C5CA00 (SDK-equal `?MixChannel@CSalSw2DVoice`, not a landed row). 3D vftable 0x012B8AE0: slot 24
  0x00C54F30. evidence/VTABLES.txt: 113 emitted slots compared, 4 open (these).
- The factories keep their selves: what the two functions are called is not known (referenced only from the data words 0x012B5BD8 / 0x012B5BDC).
  The return type stays the row's stand-in struct, through a reinterpret_cast.

## Names (evidence/SDKCMP.txt)
- one-source:gamecoda-sdk: `??0CSalSwFilter` (byte-identical), `??0CSalSwBuffer` (same 11 instructions), `??0CSalIIRFilter` (same 4 instructions),
  `??0CSalSwVoice` (same 7 instructions, 0 differences), `??_7CSalSwBuffer@@6B@`, `??_7CSalSwVoice@@6B@`, `?m_asFormatBuffer` / `?m_asProcessBuffer`
  (SDK relocation names at the same argument), `?m_FormatBuffer` / `?m_ProcessBuffer` (already bound; lines added).
- slot-position (SDK 2.10 fork; body differs), R-NFB26-1: `??0CSalSwBaseVoice`, `??0CSalSw2DVoice`, `??0CSalSw3DVoice` (SDK has each symbol with the
  same callees and relocations in the same order, without retail's C++ EH frame; the base constructor also passes 6 channels where the SDK passes
  2), `??_GCSalSwBuffer`, `??_GCSalSwVoice` (the SDK copies inline the destructor), `??_7CSalSw2DVoice@@6B@`.
- No PDB set has any of them.

## Headers (HEADERS/engine, logs/ppid.txt): three add-only opt-ins, none defined by a landed file
- CSalSwBaseVoice.h: `FABLE_RETAIL_CSALSWBASEVOICE_CTOR` (the constructor and the two private static arrays).
- CSalSwFilter.h: `FABLE_RETAIL_CSALSWFILTER_CTOR`.
- CSalSw2DVoice.h: `FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES` (protected virtual MixReverbInput / MixChannel, the SDK symbols; slots 25 / 26).
- ppid: 102 landed includers, all byte-same (`clang -E -P`); controls 6 DIFF (the rows that define a new macro directly) / 12 same (thin rows read
  the landed parent through the include path, and rows that use existing opt-ins only). grep: 0 landed files mention any of the three macros.
- The staged CSalVoice.h of agentNFB25 was NOT taken.

## Tables
- SELF_SYMBOLS 14 (four are first lines: 0x00C6B9A0, 0x00C5D0A0, 0x00C3F640, 0x00C6BFF0). relabel 9.
- TABLE_CHANGES: 15 deletes (every stand-in line whose target or witness is a row of the run), 9 adds.
- DESCRIPTIVE_NAMES 18: 9 rows, 4 data (0x0143CBC0, 0x0143C5C0, 0x0143BF88, 0x0143BF68), 3 new vftables (0x012B8FC4, 0x012B5CD0, 0x012B5D70) and
  the two u1 vftable lines 0x012B5C60 / 0x012B8AE0 with their "until unit U2" sentences replaced.
- CATALOG_CHANGES 2; T3_PULL 2.

## Gates (final pass, all read from the files named)

| gate | result | file |
|---|---|---|
| head grade (HEAD rows) | ns 16 RELOCATION_MATCH + 2 MATCH; strict 9 RM + 2 MATCH, 3 HEADER_POLICY, 4 LEAF_MISMATCH (the state this run repairs) | evidence/GRADE_head_*.txt |
| new grade (run rows + overlay) | 16 RELOCATION_MATCH + 2 MATCH, all PASS, non-strict and strict | evidence/GRADE_new_*.txt |
| after sandbox (tables + catalog + rows + headers applied) | 18 rows PASS, ns and strict, EXIT 0 | evidence/GRADE_after_*.txt |
| witness (NF501 sim) | 10 table lines, 10 reproduced, 7 funclets not graded (by design); derive suggests no further line | evidence/WITNESS_summary.txt |
| pick-any (pkrun, funclet lines skipped) | 0 NEQ | evidence/PK_MAIN_RUN.txt |
| relsym | 0 vftables unbound; left after removing landed selves and bound names: the `??_G` weak aliases of the 2D / 3D tables, the four open slots above, and B's Leaf of 0x00C5B7C0 (slot 9) | evidence/RELSYM.txt |
| vftables, slot by slot | 113 slots, 109 equal the landed self, 4 open (2D 0 / 25 / 26, 3D 24) | evidence/VTABLES.txt |
| purity | all rows genuine (no asm) | evidence/PURITY.txt |
| passchk | every row: test unchanged (HEAD test) | evidence/PASSCHK.txt |
| ppid | 102 TUs byte-same | logs/ppid.txt |
| land_check pre | stops only at "claim NFB27 is still claimed" (expected until the coordinator closes the claim) | evidence/land_check_pre.txt |
| land_check rest (REL=nf370,nf334) | PASS (after the claim check); the two T3 lines noted as released by this run | evidence/land_check_rest.txt |
| ownership | no row in UNMATCHED_ROWS.tsv, the B pools or an acctB rows.txt; T3: nf370 / nf334 only (released) | evidence/OWNERSHIP.txt |

Expected tracker moves: EXPECTED_MOVES.tsv (23 lines, from the tracker sim evidence/TRACKER_MOVES.txt). 0x012B8AE0 and 0x012B5C60 go
split_unknown -> agree_descriptive (their stand-in second names are gone).

## Not clean, and why
- pick-any first read 1 NEQ on 0x00C5D0A0 / 0x00C5D0C0 (the TU emitted the calling form of ??_GCCodaObjectBase, 30 bytes, v retail's 31-byte 0x00C3C840);
  fixed by FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR in the row. All evidence files are from the final row text.
- `??_7CSalSw2DVoice@@6B@` is bound with three open slots and `??_7CSalSw3DVoice@@6B@` keeps slot 24 open (above). No gate reads slot names
  against landed selves; evidence/VTABLES.txt is the hand check.
- 0x00C3F600 and 0x01215220 leave `agree_pdb`: they were counted there on propagated labels (C3DAnimationUtil, CAIStateGroupBase), not on a PDB
  name of these functions.
- B's rows 0x00C724F0 / 0x00C5B7C0 were not regraded in this run (no header they include changes for them: ppid same).

## Inferred, not proven
- That retail's EH frames in the three voice constructors come from the fork's build flags and not from a source difference (as R-NFB26-1).
- That 0x00C3F600 is unreferenced because the linker kept one out-of-line copy of an inline member: no reference exists; the reason is a guess.
- The names of slots 25 / 26 of the 2D table rest on SDK body comparison (same instructions) and slot position; the rows are not respelt here.
