# Landing NFB4 voice0 (2026-12-08): the three SalSw voice rows under their GameCODA names (frees B's 0x00C5B7C0)

| address | old self (style descriptive) | new self (one-source:gamecoda-sdk) |
|---|---|---|
| 0x00C5AF50 | `?ClearMix@CSoftwareVoice@@QAEXK@Z` | `?ProcessSilence@CSalSwBaseVoice@@AAEXI@Z` |
| 0x00C5B300 | `?AdvanceBuffer@CSoftwareVoice@@QAEXPAVCAudioObject@@@Z` | `?SetNextPlayBuffer@CSalSwBaseVoice@@AAEXPAVCCodaSource@@@Z` |
| 0x00C5B480 | `?ProcessSampleBlock@CSoftwareVoice@@QAEKPAVCAudioObject@@_NK@Z` | `?ProcessSamples@CSalSwBaseVoice@@AAEIPAVCCodaSource@@_NI@Z` |

Agent NFB4 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB4.md`, step 0, the bounded early-unblock check of ruling R-NFB2-1). Each row is
ported onto engine/CSalSwBaseVoice.h as a CSalSwBaseVoice member and calls only spellings landed today: no alias line, no table change, no
header change (existing opt-ins only: PASS22_CSALSW_CALCPARAMS, CSALSWBUFFER_ISEMPTY, CSALSW_UPDATE_PASS30, CSALPLATFORM_CREATE_SW_PASS23,
CSALSW3D_CALCPARAMS). Strict and non-strict RELOCATION_MATCH, the landed tests PASS unchanged. The three addresses have no landed caller or
binding; their only callers are inside B's 0x00C5B7C0.

## Rulings (coordinator)
1. **RN4-0: "no new row-local stand-in models" holds.** Each row's local class set is a subset of HEAD's (0x00C5AF50 drops 11 local models;
   0x00C5B300 drops CSoftwareVoice). The `reinterpret_cast` views (SResampler / SBufferDesc over the header's m_uiSrcRate / m_BufferDesc,
   CSoftwareVoice for the still-landed Resample stand-in 0x00C5B030, CCodaSource* → CAudioObject*) bridge the shared header to the stand-in
   types the wave has not respelt yet. They are transitional: the wave (pending/2026-12-08_nfb2_salsw_wave) retires them. Booked as debt
   (`PRIORITY nfb6`).
2. **Descriptive names:** the three `style` lines are replaced by the agent's `one-source:gamecoda-sdk` lines (`DESCRIPTIVE_NAMES_applied.tsv`).
3. **The wave is no longer B-blocking.** Its rulings R-NFB4-1 (engine/CSalVoice.h slots 2 / 3 swapped against retail), R-NFB4-2 (split or one
   unit; closure 92 landed rows, a lower bound), R-NFB4-3 (0x00C59880 PDB self in the SetPlayBuffer slot), R-NFB4-4 (0x00C3E4C0) are queued with
   NFB4's hand-back at `pending/2026-12-08_nfb2_salsw_wave/nfb4/` (CLOSURE.tsv, stage/01_bufdef, NOTES.md).

## Table changes (for account B)
- reloc_bindings: none. B's 0x00C5B7C0 now has one RELOC_NAME left (the GetDesc alias at 0x00C3C4A0, accepted by B). When B lands it, do
  not bind `?m_ProcessBuffer@...` at 0x0143BF68: that would be a third spelling there (F-NFB4-2).

## Coordinator checks
- `session_kit/run_template.sh` (R=voice0, descriptive hook): pre PASS; lander 3 landed, 0 held, multi-target 21 → 21; tracker exactly the 0
  expected moves (agree_pdb 34,168); pk 0 NEQ; witness PASS (`coordinator_run.log`). None of the 3 is in UNMATCHED_ROWS.tsv.
