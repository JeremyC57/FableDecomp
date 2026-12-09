# NFB21 notes (account A naming / re-port worker, 2026-12-09)

Brief: rebuild/candidates/manual/pending/2026-12-06_alloc_factories/BRIEF_NFB21.md. Base: wt_BEH69 at 5318520e78 (read-only). Stacked runs took
orig/ and head/payload.json from the main checkout (read-only), as NFB19's rmbuf.

## Runs (landing order; ares / sndown / timer / c840 LANDED by main, stat handed back)
| run | rows | batch | what |
|---|---|---|---|
| ares | 9 | 2026-12-09_landing_nfb21_ares | CAudioResources dtor / ??_G / SetHeadroomBits (0x00C1C230 / 0x00C135B0 / 0x00C1BED0) + closure; CAudioResources.h opt-ins FABLE_RETAIL_CAUDIORESOURCES_DTOR, FABLE_RETAIL_CAUDIORESOURCES_SETHEADROOMBITS |
| sndown | 12 | 2026-12-09_landing_nfb21_sndown | 0x00C13470 / 0x00C11D00 onto libpk/CSoundEventManager.h (R-NFB20-2 (b), R-NFB21-1) + 0x00C25E90 ~CFader; opt-ins FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE, FABLE_RETAIL_CFADER_CTOR_DTOR, FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS |
| timer | 6 | 2026-12-09_landing_nfb21_timer | 0x00C25C20 ??1CTimerHost, 0x00C13590 ??_GCTimerHost, 0x00C13470 re-port; no headers |
| c840 | 1 | 2026-12-09_landing_nfb21_c840 | 0x00C3C840 ??_GCCodaObjectBase (NF432 hold_d1, R-NF432-1); released T3 nf404 / nf432 for that row; no headers |
| stat | 4 | (handed back, land-ready) | SalSw step 03 sub-run 1: the four static-storage rows as `CSalSwBuffer CSalSwBaseVoice::m_FormatBuffer / m_ProcessBuffer` (R-NFB2-2); no headers |

Each run dir has README.md, RESULTS.tsv, SELF_SYMBOLS / TABLE_CHANGES / HAND_TABLE_CHANGES / relabel / DESCRIPTIVE_NAMES / T3_PULL /
CATALOG_CHANGES, EXPECTED_MOVES and evidence/ (grades head / new / after, pk against main, relsym, symeq, witness, tracker, purity, passchk, xrefs,
land_check).

## Not done
- **SalSw wave step 03 sub-run 2 on** (the forced flips, with D-NFB20-2), then 04-06, 0x00C5ACB0, g_OpenAL, slot 19, and the final read-only regrade of B's 0x00C5B7C0 /
  0x00C724F0. Survey and resume notes are in stage/README.md ("NFB21 step-03 survey").
- **F-NFB20-2** (the 11 CSoundEventManager.h slots onto their LHA::CEngine names).

## Root files
- FLAGS.tsv: F-NFB21-1..6.
- DEBT.tsv: D-NFB21-1.
- RULINGS_NEEDED.tsv: R-NFB21-1, ACCEPTED.
- DESCRIPTIVE_NAMES.tsv: 7 lines.
- runs/EXPECTED_MOVES_ALL.tsv.
- NAME_FIXES / HEADER_REQUESTS / HELD / FOLD_LIST_ADDS: empty.

## Tool notes
- **tools/pkrun.sh** (pk_all against main + the run's adds).
- **tools/trkrun3.sh / wit.sh** take a stack of runs. Run trkrun3.sh with arguments only: with none it builds a 140 MB `x/trk_` tree.
- **lcrest** needs RESULTS.tsv first and `REL=<t3 unit>` when a run releases T3 lines.
