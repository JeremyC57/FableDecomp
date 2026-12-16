# Agent B (PLAN4 round 3): state at the pause (2026-12-16, about 16:05 UTC)

S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: `$S/p4b/`. Earlier notes: `PAUSE_STATE_round2.md`,
`PAUSE_STATE_round1.md`. Stopped between kits (context). Nothing is half-done. The worktree `$S/wt_p4b3` is removed.

## Done this round
| commit | item | moves | status |
|---|---|---:|---|
| (message) | pool (3) identity table, `p3id/P3_IDENTITY.tsv` + README (R10 rerun: own name withheld) | 0 | ruled R10 |
| 4fc2cdd854 (pushed as merge aacb53154b) | P4B_EP6: 7 pairs (HACK_GameInfoString, CTCTrophy::InstructionsText, g_PendingLoadedGlyphs, NullString R2 probe, 3 unaligned P1 pairs under R1c) | 14 | queued; gated PASS at 94738da0e7 |

## Rulings received
- R10: (1) proven = placement with the row's own name withheld (32 proven_order_only); 79 key-assisted stay "consistent" with their
  status and descriptive lines. (2) A two-PDB proc at the same object and ordinal with a pinned place is two-PDB evidence for X.
  (3) Mechanism APPROVED (coordinator 15:0x): extend einit_anchors with a counted-apart status `agree_proc`:
  - a line's datum_symbol may be a mangled data symbol whose hash-stripped source name (anchor502 key_of) equals X; the hash is never
    compared or asserted;
  - the datum's address takes agree_proc only when every spelling there is that symbol (hash-stripped); R498-2 treats agree_proc as
    agree_pdb for that row and its Option S thin thunk (anch_th);
  - unchanged: X in exactly one object in each PDB list, same basename, row_sha1; SUMMARY / a list beside ONE_PDB.tsv count it apart.
  (4) Descriptive lines of proven rows retire only in the commit that lands the mechanism's lines. The proven list is DN1's exception list.
  (5) Interim pilot in / out lists, done as P4B_EP6.

## Next (coordinator order)
1. **P4B_TOOLS_PROC** (tools: kit; build only this design). It needs:
   - a fast test with negative cases: X in two objects; basename mismatch; a hash-stripped name that differs; a spelling at the address
     that is not the symbol; a sha mismatch;
   - a full naming_status dump diff at the tip that shows only the 17 expected rows' moves, with their counts in a separate column;
   - a gate re-check of the lines, the way step 4w checks datum witnesses (`coordinator/kit/datum_witness.py` is the model);
   - a script that regenerates the lines from the PDBs and REPOOL (`p3id/p3_identity.py` with WITHHOLD=1, then filter: proven_order_only,
     scope anonymous, X unique in both PDBs, X == current key: 17 rows).
   Read naming_status.py lines 730-790 (the einit_anchors / anch_th block) first. The coordinator applies the tools kit in an idle gap.
2. After it is applied: **the 17 einit_anchors lines** in their own kit, each with its descriptive_names line retired (DESCRIPTIVE.tsv
   `delete addr sym - was:<sym> note`), so each record moves once. The 8 proven but non-unique rows stay open.
3. **The R7 probe TU** (`r7/probe/probe.cpp`, on the repo's stlport headers), then P4B_STL1 on `r7/stl1_29.txt` plus the three hub table
   deletes (_S_maximum, _Rotate_left, _Rotate_right). _S_minimum waits on 0x00AD01F0. The probe wins over a source reading.
4. **Leftover pair kit**: 0x01228930 GGame (parents-first), 0x0122A460 (addend in bytes: T3 unless a ruling), 0x0122A9E0 / 0x0122A9F0 with
   their includers as owners, the P2 datums (GlobalSectionName binders 0x004CA390 / 0x004CAA00 and GAME_REG_KEY 0x00401FE0 via the
   shared headers; 0x00CD3EF0 type change), EP3's R2 datums 0x013BABD0, 0x013CA79C, 0x013CAA38, 0x013D2E2C (0x0143E8EC is done in EP6).
   The three EP6 initializers left standin (0x01224C99, 0x01223FC0, 0x01224C50) close only when their datums' table witness is the
   initializer (step 4w takes thin rows only): note for any later kit.
5. **P4B_DN1** after the R7 probe (owner's standing ask); exceptions = the proven list.
- Relay from agent A (no action now): datum 0x01241D68 `?g_value_01241d68@@3MA` (float 2.5f, likely `__real@40200000`), read by
  getter 0x004DF4A3: data lane, float constants.

## Tools in the lane (reuse)
- `p3id/p3_identity.py WT REPOOL OUT` (env DPANCH=out_excl/ANCHORS.tsv; WITHHOLD=1 for R10; EXTRA_ANCH); `p3id/anchor_p3.py` (anchor502
  with EXCL=excl.txt dropping P3 keys).
- `ep6/`: `ep_build6.py` (ep_build3 + datum / destructor picked by kind, array model for 23 / 32 / 71 B), `merge6.py` (binder edits,
  RENAME incl. COMDAT name changes, table deletes / adds, DESCRIPTIVE retire, witness hash refresh, LEAFEQ map fix, HDR_AS_HEAD,
  T3 / RESIDUAL / EXPECTED copies), `rebuild6.sh`, SCREEN6n.tsv (screen with the NEW spellings), PRECHECK7b.tsv, edits/.
- Round-3 scripts on `$S/wt_p4b3`: `gate3.sh`, `dry3.sh`, `reset3.sh`, `commit3.sh` (merges origin/FullDecomp on reject).

## Traps learned this round
- Step 4w accepts witness lines only for Option S thin rows: an initializer that is not its datum's table witness stays standin. For a
  NEW spelling, make the initializer the table add's witness.
- A respell that changes a struct's name also renames its compiler ctor / dtor COMDATs: OBJEQ_RENAME needs RENAME lines for them.
- LEAFEQ for a thunk whose HEAD leaf is already `_$E2` gets an empty map_old from ep_build: put the old datum spelling there.
- DESCRIPTIVE.tsv delete lines need `was:<old symbol>` at the start of the note column.
- A shared header with prerequisites (CTCTrophy.h) needs its landed includer's opt-in prelude. A VC7.1 fatal error under wine can hang cl
  instead of exiting: run a `/Zs` check under `timeout` first.
- The precheck "copies" column also matches comment mentions of an address: read the hit before skipping a pair.
