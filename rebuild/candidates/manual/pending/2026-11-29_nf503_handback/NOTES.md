# NF503 hand-back (2026-11-29): atexit thunks as `_$E2` selves, the fold tool, the scope batch, letters counted, blind-spot read

Status: items 1, 2, 3 and 5 are done; item 4 is counted only (pilot not run, F503-6). I am handing back for context.
Ready to land: batches/t1 (4 rows) and t2 (6 rows), the thunk units, plus their DATUM_WITNESSES / EINIT_THUNKS lines; batches/s1 (20 rows),
the scope route. No fold lines.

## Ground rules followed
- **Repo access:** read only, no git. The tracker is `tracker/ns503.py`, the working tree's naming_status.py with git stubbed (NS_ROOT /
  NS_OVERLAY), regenerated after the coordinator's 2026-11-29 note. The anchor + chain rules and the 2-line einit_thunks.tsv had landed
  by then, so the final compares ran on that tree.
- **Locks:** owner NF503, taken only on compiled rows: 10 thunk-unit rows and the 35 s1 rows. Fold-tool compiles are census compiles
  with no locks. 0x012244E0 / 0x0122AC30 were released when held. All NF503 locks are released at hand-back.
- **Prechecks:**
  - Every compiled source passed a clang precheck in an earlier call: HEAD row, new row with the sandbox include tree, and landed test
    (`work/pre_t1.log`, `pre_t2.log`, `pre_s1.log`, `pre_fold.log`).
  - Two s1 landed tests were TOOLCHAIN_ONLY and passed VC7.1 `cl /Zs` in an earlier call (D1, `work/pre_zs.log`).
  - Three fold-tool sources failed clang in their own text and were not compiled.
- **Discipline:** one heavy job at a time, each checked with kill -0. No rm (clean.py only). No header edits. No retail or donor bytes
  in any hand-back file (hex-run lint clean; addresses and sha1 only).
- **Departures (RHP4-7):**
  - the final t1 / t2 grades were launched in the same call as their clang precheck (sequenced with `&&`, so the grade ran only after
    the precheck passed), not in a later call;
  - `thunk503.py analyze` ran its small /FORCE links in the foreground;
  - the fold runs were one process each under `timeout 900` / `timeout 3600` (f1), with every compile inside under verify_and_land's
    180 s limit, rather than `timeout 900` per compile;
  - the thunk owner objgate is the `_$E1`-section form, not full ALL_EQ (ruling R503-1).

## Item 1: THUNKS.md. Ready to land: `batches/t1/` (4 rows), `batches/t2/` (6 rows)
- **Units:** 5 Option S units (owner = the initializer, which defines the PDB-named datum once; thin = the thunk, leaf `_$E2`).
- **Gates:** vland HEAD = new (strict leaf on both), `_$E1` objgate, `.drectve`, strict, the DEF datum, name_gate like for like, the
  absolute reloc_identity check, link with a planted control, definer sets with a planted control, the old- and new-name census,
  pk, and s_unit_check with a planted control.
- **Tracker (current tree):** **thunk closes 3, initializer closes 3** (only through the 5 new einit_thunks lines; EINIT_EVIDENCE.tsv
  re-derives each line as the coordinator asked), **datum closes 3**, 0 other moves, 0 new splits. Both planted controls stay open.
- **s_unit_check:** no tools patch is needed. It already accepts static `_$E` leaves (the SAL_ROUND DEF change is in the tree), and the
  planted `_$E9` control fails as it should.
- **Holds:** 28 of the 33, each with its route (THUNKS.md); rulings R503-1..3.
- **Hand-back files per batch:** rows/, orig/, head/, rows.txt, RESULTS, UNITS, SELF_SYMBOLS, TABLE_CHANGES (deletes of the stand-in
  datum lines), DATUM_WITNESSES.tsv (sidecar lines), EINIT_THUNKS.tsv + EINIT_EVIDENCE.tsv, CATALOG.tsv (PDB proc-name relabels),
  SCREEN.tsv, evidence/.
- **For the coordinator to apply:** DATUM_WITNESSES and EINIT_THUNKS are new oracle lines; land_scripted applies only TABLE_CHANGES.

## Item 2: FOLD.md
`tools/fold503.py` ran over all 44 addresses:
- 36 NO_DEFINER (no landed object emits body B);
- 3 with body B differing;
- 5 with equal bodies, every one failing identity.

**0 fold lines proposed** (R503-4 asks for the identity gate). `fold/FOLD_RESULTS.tsv` holds the per-address results.

## Item 3: the scope rows
- `HEADER_SCOPE.tsv` (for HP8): engine/CParticleEmitter.h's default branch defines a global CParticleEmitter, which affects 6 rows.
  Those rows are left out (R503-5). The quarantine CParticleSystem.h is informational.
- The other 34 targets went through gen502 as one batch, `batches/s1/` (see the s1 section below for the results).

## Item 3, batch s1: ready to land, `batches/s1/` (20 rows)
- **Pipeline:** gen502 as NF502 ran it: prep -> compiled census -> gen -> lock + precheck -> gates (chain491) -> finish. After finish I
  ran calleegate502 and newsyms502, and the coordinator's note-3 pk test.
- **Accepted: 20 of 34 (59%).** Every accepted target is still split_fixable with the same PDB spelling in the current-tree tracker.
- **Gates on the 20:**
  - vland HEAD = new; r449d strict not worse; objgate ALL_EQ; name_gate; census; new-name census;
  - pk (3 strict-debt rows keep NEQ copies that are not leaf-referenced and have the same count at HEAD: RHP6-4);
  - /FORCE link: duplicates 1 -> 0, 0 new unresolved;
  - callee (R499-2): 21 / 21 PASS on the pre-drop set; definer sets with a planted control: PASS;
  - NEWSYMS (R499-3b): PASS.
- **Tracker dry run** (`trkcmp_s1.txt`, ns503 base and overlay back to back): exactly 20 split_fixable -> agree_pdb, 0 other moves.
- **Holds (14):**
  - objgate 6: the 3 alloc rows (the constructor callee respell changes UND, and finalize held them on the expected-delta check), plus
    0x008F8440, 0x00AF5870, 0x00EEED20;
  - strict PASS/MATCH -> HEADER_POLICY 4 + 1 combined (0x006E8560, 0x00E72F00, 0x00EA4DE0, 0x00F079D0, 0x00B21160);
  - namegate 1 (0x00E9A270);
  - xrcheck 1 (0x00E81AD0: its caller 0x00E81A60 binds the old spelling);
  - post-finish 1 (0x00B21C90: strict debt plus a leaf-referenced NEQ copy, coordinator note 3 / R503-7).
- CATALOG.tsv carries the 20 Module relabels (RHP6-7). DESCRIPTIVE.tsv is empty: every name is proven.

## Item 4: LETTERS.md
442 rows:
- by letter kind: virtual 305, access 49, access+virtual 43, virtual+const 23, const 15, other 7;
- by callers: 400 self-only, 42 with one caller.

The pilot pool is 64 access-only / const-only rows. The pilot was not run.

## Item 5: BLINDSPOT_READ.md
A missing table line is predicted by three things together: a restart-era source, 1-2 witness lines already recorded, and stand-in text.
That stratum misses at 39%; rows NF / HP agents changed miss at 2.3%. The witness pass order is in the file.

## Tools (tools/)
- New: thunk503.py, vthelp503.py, pre503.sh, sunit503.sh, census503.py, einitev503.py, pk503.py, thunkdat503.py, screen503.py,
  fold503.py, hdrscope503.py, letters503.py, blind503.py, drophold503.py.
- In tracker/: trackdry503.sh, ns503.py (generated by mkns502.py).
- Every NF502 tool was copied with its paths changed to agentNF503 and lock owner NF503.

## Gotchas
- An `_$E` thunk's datum may be bound at datum+4 (the Info word). reloc_identity reports both addresses, and the table keys the base.
- vland prints the initializer's `_$E2` retail target as `RELOC_NAME` or as `RELOC_CONFLICT` (when the label agrees). Read both.
- A spellings column in rec.json can be truncated for long STL names. Read binders from reloc_bindings.tsv as well (fold503 does).
- An s_unit_check output over the whole catalog contains hex-run filenames, so keep only your units' lines in a run dir (lint499).
