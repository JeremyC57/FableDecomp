# run u2b (agent NFB27, 2026-12-09): SalSw unit U2, the 2D-voice leftovers (5 rows). STACKS ON run u2a

**Needs at landing:** run u2a landed first (its headers, its `??_7CSalSw2DVoice@@6B@` line and its row 0x00C3F760). HEADERS/engine/CSalSw2DVoice.h is
cumulative: u2a's file plus two more add-only opt-ins. CATALOG_CHANGES 1 line (/EHsc for the thin row 0x00C3F630). T3_PULL and HAND_TABLE_CHANGES empty.

Base: wt_BEH69 = main at 1778ef2e76 plus run u2a as an overlay (headers and rows). All 5 rows ACCEPT.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C3F6B0 | `??_ECUnprovenObject_00c3f6b0@@UAEPAXI@Z` -> `??_ECSalSw2DVoice@@UAEPAXI@Z` | on engine/CSalSw2DVoice.h + array-new anchor (as 0x00C3F0B0) |
| 0x00C3F630 | `?Dtor@@YIXPAX@Z` -> `??1CSalSw2DVoice@@UAE@XZ` | thin row of 0x00C3F6B0 (implicit destructor, R-NFB26-2); + /EHsc |
| 0x00C5CDC0 | `?MixBlock@CSoftwareStreamVoice@@...` -> `?MixReverbInput@CSalSw2DVoice@@MAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z` | on the header (slot 25) |
| 0x00C5C800 | `?MixMono@CSoftwareStreamVoice@@QAEXPBF@Z` -> `?ProcessReverbMixMono@CSalSw2DVoice@@AAEXPBF@Z` | self class on the header; callees unchanged |
| 0x00C5C880 | `?Mix@CSoftwareStreamVoice@@QAEXPBFK@Z` -> `?ProcessReverbMixMultichannel@CSalSw2DVoice@@AAEXPBFI@Z` | self class on the header; callees unchanged |

## Notes (verified unless marked)
- 0x00C3F630 is the IMPLICIT destructor: retail does not store the class's own vftable before destroying m_FrameBuffer; a declared
  `~CSalSw2DVoice() {}` compiles to 20 bytes with that store, the implicit one to retail's 15. Hence the opt-in
  `FABLE_RETAIL_CSALSW2D_IMPLICIT_DTOR`. Run u2a's rows 0x00C3F760 / 0x00C3F970 do not define it (their bytes do not depend on it); DEBT D-NFB27-2.
- 0x00C5C800 / 0x00C5C880 keep their callee spellings (`?MixMono@CSoftwareMixer` ..., `?g_pCodaSystem`), row-local stand-in models of the mixer:
  those targets are other rows, and 0x00C6AD10 (`?MixRamped@CSoftwareMixer`) is in UNMATCHED_ROWS / the B pool. Not touched.
- Slot 26 of 0x012B5D70 (0x00C5CA00, SDK-equal `?MixChannel@CSalSw2DVoice`) is not a landed row and not in UNMATCHED_ROWS.tsv: still open (HELD).

## Names (evidence/SDKCMP.txt)
- one-source:gamecoda-sdk: `?MixReverbInput@CSalSw2DVoice` (SDK COMDAT of the same 18 instructions, 0 differences outside 2 relocations).
- slot-position (SDK 2.10 fork; body differs): `??1CSalSw2DVoice`, `??_ECSalSw2DVoice`; `?ProcessReverbMixMono` / `?ProcessReverbMixMultichannel`
  (the SDK relocation names at the two calls of the SDK-equal MixReverbInput; the callee bodies differ from the SDK's: 29 / 31 structural
  differences). The basis wording for these two is my choice by analogy; say if it should read one-source.
- No PDB set has any of them.

## Headers: engine/CSalSw2DVoice.h, add-only
- new `FABLE_RETAIL_CSALSW2D_IMPLICIT_DTOR` (no declared destructor), `FABLE_RETAIL_CSALSW2D_REVERBMIX` (the two private members);
  plus u2a's `FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES`.
- ppid (logs/ppid.txt): 10 landed includers, all byte-same; controls 4 DIFF / 1 same (the thin row). grep: 0 landed files mention either macro.

## Tables
SELF_SYMBOLS 5, relabel 5, TABLE_CHANGES 3 deletes + 2 adds, DESCRIPTIVE_NAMES 6 (5 rows replacing three `style` lines, and the 0x012B5D70 line
of run u2a reworded: one open slot), CATALOG_CHANGES 1.

## Gates

| gate | result | file |
|---|---|---|
| head grade | ns 5 RELOCATION_MATCH PASS; strict 3 PASS + 2 LEAF_MISMATCH | evidence/GRADE_head_*.txt |
| new grade (rows + overlay of u2a and this run) | 5 RELOCATION_MATCH PASS, non-strict and strict | evidence/GRADE_new_*.txt |
| after sandbox (u2a then u2b applied) | 5 rows PASS ns and strict, EXIT 0 | evidence/GRADE_after_*.txt |
| witness (u2a + u2b) | 17 table lines, 17 reproduced; derive suggests no further line | evidence/WITNESS_summary.txt |
| pick-any | 0 NEQ. Run against the WORKTREE tables (tools/pkrun_wt.sh), not main: main's reloc_bindings.tsv had merge-conflict markers at lines 42213-42226 when I ran it (2026-12-09 10:19 UTC) and pk_all could not parse it | evidence/PK_MAIN_RUN.txt |
| relsym | 0 vftables unbound | evidence/RELSYM.txt |
| purity / passchk | genuine; tests unchanged | evidence/PURITY.txt, PASSCHK.txt |
| ppid | 10 TUs byte-same | logs/ppid.txt |
| land_check pre / rest | pre stops only at the open claim; rest PASS (after the claim check) | evidence/ |
| ownership | no row in UNMATCHED_ROWS.tsv, the B pools, an acctB rows.txt or T3 | evidence/OWNERSHIP.txt |

Expected tracker moves: EXPECTED_MOVES.tsv (3 lines). 0x00C5CDC0 / 0x00C5C800 / 0x00C5C880 do not move in the sim (they already had `style`
descriptive lines; the lines are replaced). evidence/TRACKER_MOVES.txt is the sim of u2a + u2b together, and reads u2a's rows as
agree_unverified because the sim took only this run's descriptive lines: an artefact, u2a's own file is the reference for its rows.

## Inferred, not proven
- That retail's vector `??_E` comes from the array new in CSalPlatform::CreateSwVoices (same reasoning as 0x00C3F0B0 in run u1).
- The two ProcessReverbMix names: call position in an SDK-equal caller, not body equality.
