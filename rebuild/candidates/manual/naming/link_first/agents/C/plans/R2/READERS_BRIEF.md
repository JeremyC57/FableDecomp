# Second research round: brief of the five readers (R1 to R5), 2026-12-24

S = the session's scratchpad. You research; the builders apply. The product is edits that a builder only has to apply, check and ship.

## Read first
1. `agents/C/RESEARCH_BRIEF.md`: rules, evidence, data, tools. It holds unless this page says otherwise.
2. `agents/C/from_a/research_2/BRIEF.md`, part 2 and "Result".
3. `agents/C/plans/R2/match/COUNTS.md` and `match/readers/README.md` (rules for all, and what your list starts from). Your list with all columns: `$S/r2/match/readers/R<n>.tsv`; all rows: `$S/r2/match/MATCH.tsv`.
4. `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: search "names", "one PDB", "descriptive", "copies"; coordination log, entries with the rulings RS2, RS6 and R4b.

## Work
- W = `$S/wt_research` (branch FullDecomp-C, read only). Your folder: `$S/r2/R<n>/`. Write nowhere else, no git writes, no kits.
- Settle the address, then all its users. Work in the order of the list, from the address or header that closes most rows downwards. Where one rule closes many rows, write a script, and check it on 20 random cases by hand against Fable.exe.
- Trial compiles are the proof here: compile the row's own function with the edit and compare with Fable.exe. One compile process at a time, `nice -n 15`, copies of the files in your own folder, a Wine prefix that no gate uses. No limit on the number, but no full builds, no gates, no census. For a family with one pattern, compile at least one row in five and every row whose text differs from the pattern; say in the line whether it was compiled (`compiled` yes/no).
- 4 processors carry a landing, two gates and three builders besides you. Disk is short: keep your folder under 500 MB, delete objects after comparing.

## Each row ends as
- `READY`: exact old and new mangled names, a patch (or whole text) that applies at W's head, own function equal to Fable.exe, and every caller, test, table line and header that must change with it, by address or path;
- `HAND`: a trial was made and failed: what was tried, what differs, which shape comes next;
- `OPEN`: which evidence is missing, and where it could come from.
Never `READY` for something not compiled and not covered by a compiled pattern. "The plan said so" is no evidence; the PDB name, the table in Fable.exe or a call at an address is.

## Hand back, in your folder
- `PLAN.tsv`: `row state old_names new_names evidence patch compiled must_change_together header_first must_land_first holder kit`
- `patches/<row or group>.patch`, paths from the repository root; `blocks/` for header text
- `KITS.tsv`: proposed kits in landing order (up to 80 rows; up to 200 when only class tables change), no row in two kits
- `OWNER.tsv`: questions of principle, few, each with a proposal
- `REPORT.md`, one page at most: counts (they add up to your list), what closes most, pitfalls, what you did not do
No file over 380 KB (split it), no scratch paths and no private text in these files.

Report in parts: when about a quarter of the effort is done, and at the end. Say what changed since the last part. Save as you go (`STATE.md`: done, next), so that work can go on after a stop.
