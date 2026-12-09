# Agent NFB20 (2026-12-09): PRIORITY nfb20 (F-NFB17-1, F-NFB17-2), then the SalSw wave (PRIORITY nfb6). FABLE_ROOT wt_BEH69 at d8ec75b989 (read-only)

## Count: 21 rows over 2 runs
- nfb20: 13 rows. Main LANDED it (batches/2026-12-09_landing_nfb20_nfb20, HEAD bb6f7891e7).
- e4c0: 8 rows. Main LANDED it (batches/2026-12-09_landing_nfb20_e4c0).

## Landing order
1. **runs/nfb20** (LANDED). Contents:
   - HEADERS/libpk/CSoundEventManager.h: opt-in FABLE_RETAIL_CSOUNDEVENTMANAGER_SETHEADROOMBITS;
   - SELF_SYMBOLS 2 (replace): 0x00C10B30 / 0x01211452 -> ?SetHeadroomBits@CSoundEventManager@@UAEXI@Z;
   - relabel 1, DESCRIPTIVE_NAMES 1 (ADDED, style);
   - no table line.
   - Expected moves: 00c10b30 standin -> agree_descriptive; 01211452 standin -> agree_std.
2. **runs/e4c0** (LANDED: batches/2026-12-09_landing_nfb20_e4c0). Independent of nfb20; it shares no file. Contents:
   - SELF_SYMBOLS 1 (insert): 0x00C3E4C0 -> ??1CSalSwBuffer@@UAE@XZ;
   - relabel 1;
   - DESCRIPTIVE_NAMES 1 (ADDED, one-source:gamecoda-sdk (inline pick-any dtor));
   - TABLE_CHANGES: 1 add.
   - Expected move: 00c3e4c0 standin -> agree_descriptive.

## reloc_bindings lines deleted or respelt
- nfb20: none.
- e4c0: none deleted or respelt. One added: `??1CSalSwBuffer@@UAE@XZ 00c3e4c0 00c5d0c0`.

## Header opt-ins
- libpk/CSoundEventManager.h: FABLE_RETAIL_CSOUNDEVENTMANAGER_SETHEADROOMBITS (run nfb20).
  - It swaps the polymorphic-branch slot 0 from AddToWorld(void*) to SetHeadroomBits(unsigned int), on the PLAYEVENT pattern.
  - ppid: 47 includers same; main's landing ppid: 28 files, differ 0.

## Rulings
- R-NFB20-1 (slot 0 = LHA::CEngine::SetHeadroomBits): ACCEPTED and built (nfb20).
- R-NFB20-2 (F-NFB17-2 header conflicts): DECIDED.
  - 0x00C09380 is parked as PRIORITY nfb22.
  - Opt-ins in CSoundEventSet.h / CFader.h / CAudioResources.h and the new +0x7B8 branch are approved.
  - The 0x00C1C230 / 0x00C1BED0 respells are allowed in a closed unit.
  - The 13470 / 11D00 unit was not built. Its closure map and open points are in stage/SNDOWN_PLAN.txt (HELD.tsv).

## What I learned
- The libpk engine table 0x012B2748 follows LHA::CEngine's slot order. FLAGS F-NFB20-2 lists the 11 header slots still on made-up names.
- `delete` of a non-virtual-dtor libpk class leaves an unreferenced pick-any ??_G...QAEPAXI@Z in retail: 0x00C09810, 0x00C13590 (CTimerHost),
  0x00C135B0 (CAudioResources). Each respell of such a dtor pulls its ??_G.
- An unwind funclet's jump to an ICF'd dtor is mapped by the grader through the leaf relocation (pk source `a`), so the stand-in member-class
  COMDAT names don't need table lines.

## Not done this session (context)
- The sndown unit (13470 / 11D00, ordered by main after e4c0) was not built; plan in stage/SNDOWN_PLAN.txt.
- The rest of the SalSw wave (0x00C3C840, step 03-06, 0x00C5ACB0, g_OpenAL, slot 19) was not reached.
- The closing read-only regrade of B's 0x00C5B7C0 / 0x00C724F0 was not run. NFB19 last regraded them at 998c92eac3: PASS.
- e4c0's own land_check pre and its after regrade with the table add were not rerun; main's landing gates covered them.
