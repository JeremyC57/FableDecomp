# Agents stopped 2026-12-01 (owner: usage running out) — resume notes

Three agents were stopped mid-work at HEAD 0640024394. Nothing of theirs is landed. Their partial folders (text only: no orig/, work/,
rv/, tools/, objects) are copied here so a new session can resume after the scratchpad is gone. All their row locks were released.
Treat each folder as an UNREVIEWED hand-back: re-run the coordinator's pre-landing checks (precheck.py, T3, includers, screening) in full.

| Agent | Folder | State when stopped | Resume |
|---|---|---|---|
| NF566 (naming) | `2026-12-01_nf566_partial/` | Nearly done: VERDICTS 17 ported, 8 held, 3 header_lane, 1 not_naming; batches R1 and R2 drafted; it was writing NOTES and releasing locks. RN566-2 (0x00B806C0's neighbour read on the derived vftables) is open; 0x00B806C0 is its own unit in R1. | Check NOTES / RULINGS_NEEDED, rule RN566-2 via the advisor, then land R1 / R2 with land_all.sh on a fresh base (rebase the batches if HEAD moved). |
| HP36 (header round) | `2026-12-01_hp36_partial/` | Item 1 done (UNITS/hp36_u1: engine/CBankStateBlock.h CalcCRC out-of-line opt-in; 0x00A00950, 0x00A00940, 0x00A25040). It was drafting item 2 (the Reset unit, rows/ and 0x00908B50 / 0x008BFC40..0x008BFD60). F567-1 (+1b) and F567-2 were queued right after its current item (see BRIEF_NF_BATCH NF567). | Land hp36_u1 after its gates; restart item 2 from rows/ and HEADERS/; then F567-1, F567-2, then HEADER_QUEUE. |
| NF568 (naming) | `2026-12-01_nf568_partial/` | Only just started (brief, POOL.tsv, no verdicts). Pool: F567-4's PlayAnimation ctor unit (0x008424F0 + 25 binders) and 13 one-binder closure binders (56 targets; bin of 1,095 from the hp35 OPEN.tsv). | Relaunch with the same BRIEF.md / POOL.tsv (regenerate with `mk_nf568.py` logic if the tracker moved). |

The pool generators (`$S/r29/mk_nf56x.py`) and land_all replay scripts lived in the scratchpad; the BRIEFs here are their output.
