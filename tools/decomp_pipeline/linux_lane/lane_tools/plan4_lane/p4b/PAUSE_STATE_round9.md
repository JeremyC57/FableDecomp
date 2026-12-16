# Agent B (PLAN4 round 9): state at the pause (2026-12-16 ~23:35, context)
S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane `$S/p4b/`. Earlier: PAUSE_STATE_round8.md .. _round1.
Worktree `$S/wt_p4b9` removed at the pause. Round-9 scripts: gate9.sh / dry9.sh (+dry_check9.sh) / reset9.sh / commit9.sh (wt_p4b9; for round 10 copy with the name changed).
Two container restarts this round (~22:08, ~22:48): trust only gate logs that end in PASS / FAIL; reset the worktree if a run died.

## Done this round
| commit | item | moves | status |
|---|---|---:|---|
| (message) | R7c: PDB name sets hold no `_Rb_tree` names (0/0/0); vendor 4.6.2 `_tree.h` 482/495 `_Link_type` private const | 0 | sent |
| (message) | R7d version fit + R7e release table (4.5.1-4.6.2 pointer header + `_Link_type`; 5.0.x embedded header + `_Base_ptr`; 5.1+ templates) -> R7e cleared: flat fix to `_Link_type`, PASS29 removed; find/_M_find template-ness = one T3 class line (`_STLP_NO_EXTENSIONS` question, 20 + 4 table lines) -- that T3 line is NOT yet written | 0 | ruled |
| 989933165d (queued) | P4B_STL2: 10 C6 `_M_clear` selves onto fable_containers.h + 0x00991350 two-callee binder (lane respell_batch copy `stl2/rb/respell_batch_b.py`, `len(calls) in (1,2)`); ORACLE_EDITS 9 / CATALOG_EDITS 10; six tests rewritten (print catalog PassPattern) | 12 | gated PASS 75ea730404 |
| (message) | 25-pair kit: pool shrank at the tip to 3 buildable thunks (0x01229B40 / 0x0122AD00 / 0x0122AD20, EP9 form, 1 move each); coordinator: fold them into the next pair or ANC kit, never alone, never into R7FIX | 0 | held |

## C6 (STL-R2 / C6-R2) count
47 = 29 drafted + 18 undrafted. Passed 10 (34 % of drafted: threshold holds). Next C6 kit: 2 LEAFEQ fails (004786ac 008aca50), 7 non-emitters
(00478a02 004eb80e 00cd325f 0046f191 0046f68c 004773ce 00478469: one T3 class line naming the emitting row), 10 compile fails
(0046ee0a 00471df4 0067b7e0 00cd3d0b 00d34e80 00e54c10 00f25ac0 00f26d70 00f2d1c0 00440a70: group by error text, one fix per cause).
Lane: stl2/ (canon.tsv, port/ round-8 drafts, port9/ = the 10 landed texts with shared enum headers, assemble9.py, build9.sh, fixkit.py).
Traps: a ported row's old test that calls the stand-in symbol must be rewritten (catalog PassPattern printed verbatim); fix oracle names / Module with ORACLE_EDITS / CATALOG_EDITS.

## In flight: P4B_R7FIX (coordinator: go ahead, alone, gate on a tip that has STL2's `land:`; report the --headers includer count and the table-only dry run BEFORE gating)
- Header edit script: `$S/p4b/r7fix/hdr_edit.py` (run from a clean worktree root; asserts each replacement; +12/-15 in fable_map.h; cites STLport-4.6.2 _tree.h:482/495).
- Sizing (measured, no compile): census binders 106 rows (`r7d/bound_rows.txt`, pairs `r7d/bound_pairs.tsv`: 75 node-base, 2 typed; 53 selves);
  route classes `r7fix/bind_rows_class.tsv` (50 header-route, 44 local node-base, 12 local other; column 3 `H` = binds a target that a header-route row binds:
  68 rows = 50 header + 18 local that MUST be respelt in the kit); 77 catalog rows on the header route (`r7fix/header_route_rows.txt`, candidate emitters);
  node-base declarations in rows/tests: `r7fix/nodebase_decls.txt` (258 lines, 179 files). The other 26 local node-base rows can follow later (no split).
- Next steps: (1) fresh worktree at the tip with STL2 landed; python3 hdr_edit.py; (2) edit the 18 H-local rows + header-route rows that define the members out
  of line (`typename ..::_Link_type` returns; `static_cast<_Link_type>(y)` where a body returns a base pointer) + their linking tests; drop the 2 rows' PASS29 #defines;
  (3) HEAD-v-new object symbol pairs per row (match on the `?_M_(lower|upper)_bound@?$_Rb_tree@...@std@@` prefix before the access letters) -> respell_batch
  HAND.tsv (`owner old new target`); never regex the mangled return (back-references shift); (4) `respell_batch.py build R7FIX.tsv OUT --headers --hand HAND.tsv`
  gives the measured includer count (report it), then the table-only tracker dry run (dry9.sh), report both, then gate alone.
- Cost estimate ~95 rows x 2 compiles (1-3 min each on this container).

## Still open (round-9 order)
- Item 4: 0x006F5C10 truth-fix kit (STL-R2: 30 includers with DECREMENT_SIZE_BODY; LEAFEQ lines per includer naming the changed COMDAT; README items). Not started.
- find / _M_find T3 class line (R7e) to write into the next kit's T3_ADD.
- for_B items (`$S/p4b/stl3/for_B_copy.tsv`) only where the vector route makes them real.
- EINIT_DATUMS regenerated at the tip: `$S/p4b/ep9r/out/` (227 open datums). The 72 "no datum" pairs are standin `_$E1` shared-name initializers: ANC1 route.

## Downloads (data only, never executed)
`$S/p4b/stlrel_dl/` (_tree.h of 4.5.1 / 4.5.3 / 4.6 / 4.6.1 / 5.0RC1 / 5.0.0 / 5.0.3), `$S/p4b/stl5_dl/` (5.2.1 mirrors), `$S/p4b/stlsrc_dl/` (4.6.2).
