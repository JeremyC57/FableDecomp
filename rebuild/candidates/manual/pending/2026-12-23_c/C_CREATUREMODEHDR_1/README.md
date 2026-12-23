# C_CREATUREMODEHDR_1: the small view of CTCCreatureModeManager may name all twelve virtual functions of CModeBase (header only)

Account C, name-risk work. Research and text: account A, `name_risk/research/RS3/diffs/1_HEADER.diff`, given to C on 2026-12-23. One header changes, no row, no test.
Gated at 374f25a109.

## What changes, and why
`engine/CTCCreatureModeManager.h` has two views of the class. The full view knows the opt-in `FABLE_RETAIL_CMODEBASE_VIRTUALS`, which declares slots 2 to 11 of the class table of `CModeBase`
(0x012673CC, 12 slots). The small view (`FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS`, for rows with their own container model) refused that opt-in with `#error`, so the 96 rows
that use the small view could only write a class table that is too short. Now the opt-in works in the small view too. The ten declarations are the ones of the full view, word for word, in the same order.

- Off by default: a file that does not define the opt-in sees the same text as before. No landed row or test defines both macros today.
- Layout: only virtual functions are added to a class that already has some, so no member moves.
- Names and order: both PDBs, as the full view records them. For slots 8 and 11 (`IsIdleMode`, `IsRemoveOnDeactivate`) retail has the same body in both, so the bytes cannot show which is which; the full view says so
  since it landed, and this kit adds no claim to it.

## Evidence
- The gate's header step compares the preprocessed text of all 593 rows that reach the header: 0 differ.
- Trial of the opt-in: 0x0073EC70, 0x0073ED50, 0x0073EF00 and 0x0073EFD0 were compiled with this header and with A's edit of these rows (`F_CModeBase_copy.diff`). Slots 1 to 11 of the four derived tables
  (0x012675F0, 0x01267630, 0x012676A4, 0x012676E0) hold the functions that Fable.exe has there. Slot 0 names the right function; the copies of it in these objects differ from the landed rows,
  which is a matter of the row edits and not of this header.

## Counts
Plan entries closed: 0. A counts the class table entries with the row groups that wait for this header (RS3 `GROUPS.tsv`: F_misc, F_CAnimFilterBase, F_CModeBase, F_other).

## Not checked
The other 26 rows of A's edit that need both macros were not compiled by C; A compiled them (RS3 `REPORT.md`).

## Landing
- Queue subject: `tools: the small view of CTCCreatureModeManager may declare all virtual functions of CModeBase, off by default, no row changes`
- Body: `Name-risk work (account C, text by account A, RS3 1_HEADER): FABLE_RETAIL_CMODEBASE_VIRTUALS was refused in the view without containers, so the rows that use it wrote class tables of CModeBase that end too early. The view now takes the same ten declarations as the full view. No landed row's preprocessed text changes (593 rows reach the header). The rows follow in A's groups.`
