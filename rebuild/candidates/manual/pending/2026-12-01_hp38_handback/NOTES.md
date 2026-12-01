# HP38 notes (2026-12-01; header round after HP37)

HEAD at start: 11aa9f2842. The NF568 landing ran while I prepared text-only work (marker up 08:34-08:38). I took no lock, base, orig/ copy
or compile until the marker was gone. Everything below is graded at **be45d099a0** against the coordinator base l568/post_trk/trk/after.json.
The records of every address I touch are identical in lu6 and l568.

## Units
| unit | item | rows | status | headers |
|---|---|---|---|---|
| hp38_u1 | F569-1 / -2 / -3 | 0x006D8770, 0x00576C0B, 0x00736AE0 | ready to land (sent to main) | CTCHeroExperience.h, CTCInventoryExperience.h, CTCCombat.h: new opt-ins, add-only (HEADERS/, HEADERS.diff) |
| hp38_u2 | F569-4 | 0x004E284B | HELD, RHP38-1 (complete run dir) | CFlammableDef.h, CFireEffectCreationSet.h (held_HEADERS/, HEADERS_held_hp38_u2.diff) |

- hp38_u1 alone (tracker dry run with the relabel applied first): agree_pdb 32,676 -> 32,685, 10 moves = EXPECTED_MOVES.tsv, 0 NEW_SPLIT.
- With hp38_u2 as well: 32,687 (0x0044C0C0 / 0x004E0A05), 0 NEW_SPLIT.
- Both units are graded from NF569's overlays and drafts, re-applied as hunks onto the be45d099a0 headers (patch; the overlay files were
  identical to HEAD + hunk).
- Changes from NF569's drafts:
  - comments name HP38 / F569-n;
  - 0x00576C0B's `#pragma optimize("s",on)` moved after the includes (F519-3), and the leaf is still raw-equal;
  - 0x006D8770 gets a new self-contained test.

## hp38_u2 hold
- The ctor TU must emit ??_7CFlammableDef, so it also emits a pick-any `??_GCFlammableDef` (46 B, ends `add esp,4`).
- Retail 0x004E2869 is 44 B and ends `pop ecx`; that is the RHP35-3 pattern. pk with `--addrs` reads it NEQ at a table address.
- 0x004E2869's own object defines the same symbol as a COMDAT too, so link order decides which copy wins (NF532-4). Two probes failed:
  - `optimize("s")` after the includes: 28 B plus an out-of-line ??1CFlammableDef;
  - `optimize("s")` at the end of the TU: unchanged.
- The fix route is F-HP38-2, a combined unit with 0x004E2869. The definer link also shows HEAD debt: `??0CFlammableDef` is defined strong by
  0x004E284B and pick-any by 0x004E2869's MakeOne device (an LNK2005 duplicate in HEAD already).
  - Because of that, my stated control expectation (+1 ??0CFlammableDef) shows only as a second DUP line, not as an added symbol.

## Tools (tools/)
- HP37's tools copied with paths moved to agentHP38. Every *.sh and the make*/ccl/link python tools refuse to run while the landing marker exists.
- g38.sh runs the per-row object gates (objcmp / syms / pk / drectve). trkdry.sh gains RELABEL= (catalog lines first: real copies of
  auto-re-candidates.tsv and build_candidates.ps1 with the relabel applied).
- job_u12.sh / job_vt7.sh / job_u2link.sh / job_laycal.sh are the compile batches (each states its expectation first).
- laymove_hp38.py: a one-line fix for ` (empty)` members (RULINGS_NEEDED RHP38-2). It reproduces 26 / 26 of the calibration set
  (evidence/laycal) and is used only for hp38_u2's m_member line. hp38_u1's layout lines come from the committed laymove.py.

## Landing / later state
- hp38_u1 landed at bf1dcff62c (coordinator; agree_pdb 32,685). The three opt-ins are now in the repo headers; HEADERS/ and HEADERS.diff are that landed hunk.
- 0x006D8770's new test is a self-contained flat copy (RHP11-3: stays, as debt by class; DEBT.tsv).
- hp38_u2's headers are in held_HEADERS/ and UNITS/hp38_u2/HEADERS/rebuild/include. Any rerun of hp38_u2's gates (name_gate, the CFlammableDef
  includer-sample rows, the 0x004E284B layout line) must use UNITS/hp38_u2/HEADERS/rebuild/include as the overlay; tools/job_u12.sh / job_laycal.sh
  now point at HEADERS/rebuild/include, which no longer holds them. Its hunks must also be rebased on the current repo copies, though
  CFlammableDef.h / CFireEffectCreationSet.h were not touched by hp38_u1.
- Scratch drafts: rows/u2s and rows/u2e are the two FAILED pragma probe drafts for 0x004E284B (not hand-back sources); rows/u1 holds the drafts
  that became the unit rows.
- UNITS/hp38_u2/trkdiff.txt is the combined u1 + u2 dry run WITHOUT the relabel (hp38_u1's own trkdiff.txt is the u1-only run with the relabel).

## Departures (stated)
1. I graded vland / objects / name_gate with the overlay root at HEADERS/ while the files sat at HEADERS/engine/. I moved them to
   HEADERS/rebuild/include/engine/ afterwards (same bytes), then fixed the job scripts that still passed the old root.
2. The first tracker dry run covered u1 + u2 together without the relabel. It was rerun for u1 alone with the relabel; that run is the
   unit's evidence.
3. One `cp <file> /dev/stdout` no-op slipped into a cleanup command (not /dev/null, and nothing was written).

## Not done (budget), in scope order
- F569-5..16: screened by text (ITEM_YIELD). Each needs a full row-model port, not just the FOLLOWUPS declaration.
  - F569-14 (0x00418C3B): GetSoundDir belongs in the existing fable_resource_directories.h namespace, but that header brings in fable_string.h's
    CWideString over the row-local model.
- HP37's not-done list (F564-2/-3, RHP34-4, F565-1..5): F565-2's row is still on row-local CBaseIntelligentPointer / CAIStateGroupBase models.
- RHP37-3 shader users; HEADER_QUEUE.
