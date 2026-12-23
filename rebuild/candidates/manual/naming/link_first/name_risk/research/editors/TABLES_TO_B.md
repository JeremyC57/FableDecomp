# Class tables: editor ED3's list goes to account B (owner, 2026-12-23)

1,132 rows (0x007837C0 went back to editor ED1), `ROWS_TABLES_B.tsv` (columns as `ROWS.tsv`), all claimed for B. Editor ED3 landed one kit of the list (E3_CTCTAB_1, 31 rows, 9d67ad3633) and stopped with a clean tree; no unshipped edit exists.
B's original link-breaking list comes first. Start on this list when that list has no work left that B can do alone.

## Where things are
- Research: `../RS2/` (REPORT.md, BEFORE_EDITING.md first; EDITS.tsv, SLOTS.tsv, `rows/`, `headers/`, `blocks/`), and `../RS1/` for the 2 rows with list RS1:G07.
- ED3's notes, tools and measurements: `../../../agents/A/WIP/ED3/`. RESUME.md first (state, next steps, the coordinator's answers), then STATE_ED3.md (conditions for the header kits).
  `$S` paths in them are account A's scratch; `$L/...` files that are not in that folder are gone with the machine or can be made again with the tool named beside them.
- VT_rows.tsv: table gate result of the first 129 finished rows (73 OK, 31 of them landed; 1 better; 55 stop). VT_hdr_ui.tsv: the same for the first UI header rows.

## Rules that were settled with ED3 and stay
1. A table that is better but not fully right: rename the landed row with the stand-in name, with its callers, in the same kit; where the rename reaches many callers outside the kit, a small kit of its own first. Accept lines stay account A's.
2. Table-only kits may hold up to 250 rows, one family per kit.
3. The 106 new shared headers (H1) go in four kits: UI, CTC, ACTION, AISTATE, UI first as the trial. 3,128 rows include them and compile differently (HDR_kit_rows.tsv). Most of these rows are NOT in this list and not claimed:
   check all three branches' claims and claim them before each header kit. The headers are not claimed yet either.
4. The gate patch for includers that compile to the same object (GATE_EQOBJ/, step 4b) is not merged. Open: one full gate run of the UI kit with it and one without it, same result. Send it to A as a patch; A merges.
5. Rows with extra orders: RESUME.md step 6 and STATE_ED3.md (00800b90, 004d959d: compare account C's patches first; 0093afc0, 007865e0: the DELETEDATA_DECL_ONLY define).

## Others wait for
- Editor ED1: CTCContainerRewardHero.h (0x004E3C6E is ~CTCContainer); the AI state header with CAIStateGroupBase::UpdateMain 0x008FCF30 and ClearTerminateFlag 0x008FCF50. Name the kit to A when they are queued.

## Two more lists in this folder
- HEADERS.tsv: which editor a shared header was planned for; the ones marked `tables` are B's to do now (claim each header before you change it).
- FROM_C.tsv: account C's proven patches for rows of A's editors; look there before you edit a row that it names.
