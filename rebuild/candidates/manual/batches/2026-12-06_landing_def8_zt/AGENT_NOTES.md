# Agent DEF8 (2026-12-06): the def lane after DEF7 (worktree $S/w23/wt_DEF8, HEAD 83198efed4)

## Status (kept current)
| folder | rows | state |
|---|---|---|
| runs/zt | 0x007EA290 ?IsZTargetable@CTCTargeted@@QBE_NXZ (PRIORITY def10) | READY: new MATCH PASS strict; pk 0 NEQ; relsym 0; vtgate 0 vftables; tracker measured split_fixable -> agree_pdb; land_check pre: screen OK, claim check FAIL (no DEF8 claim line: coordinator's); the later stages via gen/lcrest.py PASS |
| runs/useobj | 0x006290E0 ??1CCreatureAction_UseObject@@UAE@XZ (PRIORITY def9) | READY: new RM PASS strict (existing USEOBJECT_IMPLICIT_DTOR opt-in); pk 0 NEQ; relsym 0; vtgate 0; relabel.tsv; tracker measured (with relabel) split_fixable -> agree_pdb; land_check as zt |
| runs/hrdummy | 0x0062E9B0 ctor (owner) + S thin rows 0x0062F380 Clone, 0x0062EAE0 Initialise (slot 12, was gapscan), 0x0062EB00 ??_G (PRIORITY def9, ruling 1) | READY: RM/RM/MATCH/RM PASS strict; vtcheck 81 slots 0 mismatch; vtgate 0 unbound (?A0x normalised); relsym 0; pk 0 NEQ; relabel.tsv + DESCRIPTIVE_NAMES.tsv (PDB-hash spellings; naming_status sees anon selves only that way); tracker measured; land_check as zt |
| runs/sheathe2 | 0x0069EF80 ??0CCreatureAction_SheatheItemToInventory (animation-name form, PRIORITY def10) | READY: port onto the shared header (0x0069F0F0 sibling prelude + R1 IMPLICIT_DTOR); RM PASS strict; vtcheck 70 slots 0 mismatch; vtgate 0; relsym 0; pk 0 NEQ; tracker split_fixable -> agree_pdb; land_check as zt |
| runs/sheathe1 | 0x0069FFD0 ??0CCreatureAction_SheatheItemToInventory (GetAnimationToUse form, PRIORITY def9) + binders 0x006DD980 / 0x007ECE60 / 0x007EDCD0 + table delete of the pointer-form line | READY (one ruling): owner RM PASS strict, vtcheck-equivalent vtgate 70 slots 0 unbound; binders RM PASS (strict HEADER_POLICY as at HEAD), code identical; pk 0 NEQ x4; tracker split_fixable -> agree_pdb. 0x006DD980 carries a pre-existing unbound local vftable (RULINGS_NEEDED line 3) |

Landing order: zt, useobj, hrdummy, sheathe2, sheathe1 are independent (any order; sheathe1 and sheathe2 touch different rows of one class). BEST AFTER: 0x0062B5B0 after useobj, 0x0062D190 after hrdummy (neither authored yet).

R522-7 (coordinator, HEAD 000d368a5e): every row classified in R522_7.tsv (8 ports on existing opt-ins, no header edits; 3 sheathe1 binders are renames). orig/ re-checked against the new HEAD: unchanged.

Hand-back to commit: runs/, NOTES.md, HELD.tsv, R522_7.tsv, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv (empty). Not x/, trk/, runwork/, lc/, src/ (scratch: a --handback screen of all of $A fails on them; each run dir screens OK, re-run after the last README edits).

## Held / not run
- 0x005CC091 (nf423 T3_PORT_QUEUE line) and its binder 0x006DF970 (route4-identity T3 line): T3-named rows are held (BRIEF); land_check's holds
  stage would stop the run. RULINGS_NEEDED line 1.
- 0x004303F0 (route4-identity T3 line): held; research only. Body: frees the pointer at +0x29 (call 0x00BFEA14), stores vptr 0x01230BA0, calls
  0x009FC550 (bound twice: ?BaseDestructor@CMemoryBlockOverlay@@QAEXXZ witness 0x004303F0 itself, ??1CResource@@UAE@XZ witness 0x0067D610), then
  operator delete on flags bit 0: a scalar deleting destructor (??_G shape: no array branch). labels_rtti_port_dtors.tsv names it ??_GCParentDefClassBase;
  the slot reader derived ??_E (one address, one name: ??_G, the ??_E being its weak alias, as DEF7's actz note). Not in fold_list.tsv. A respell
  needs the T3 line released and the 0x009FC550 split (CMemoryBlockOverlay v CResource) settled first: RULINGS_NEEDED line 2.

## Recipes / tools (gen/ = DEF7's set retargeted to DEF8, landing-flag wait added to every .sh)
- gen/trk.py <out> [relpath=file ...]: naming_status --dump-rec in a symlink sandbox of wt_DEF8 with files replaced (row, auto-re-candidates for a
  relabel, reloc_bindings for table lines); gen/moves.py base after -> EXPECTED_MOVES lines. Base: trk/base/rec.json.
- land_check pre stops at the claim check (no `DEF8` COORDINATION_CLAIMS line); gen/lcrest.py runs the later pre stages (per-row holds, results,
  stale + HEAD grade) through land_check's own functions from the repo root. gen/stale.sh = the orig/ v repo file check.
- gen/postrun.sh <run> <addr:leaf>...: grades, pk HEAD v new, relsym, vtgate into runs/<run>/evidence.
- Git: I ran no git command myself. land_check.py pre (the sanctioned call) stopped at the claim check before any git use; gen/lcrest.py imports
  land_check and calls its stale stage, which runs `git ls-files` internally (read-only) and grades HEAD; disclose as such.
- Grade overlay: $A/src/compiled/00/62/<0x0062E9B0 owner file> is a copy of runs/hrdummy/rows/0062e9b0.cpp (cmp same) so the S thin rows' `../src/compiled/`
  include resolves to the new owner through FABLE_HDR_OVERLAY=$A/HEADERS; delete it before grading anything that includes the HEAD owner.
- $A/HEADERS is empty: no header was changed in any run (no hdrcheck2 needed). trk/ keeps base + the final sandbox rec.json per run (41 MB each).
