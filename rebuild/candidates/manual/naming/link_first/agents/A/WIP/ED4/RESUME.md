# RESUME: name editor ED4 (stopped 2026-12-26 on the owner's word, after E4_STATICS_1)

Paths: $S = session scratchpad, $W = $S/wt_gen, $L = $S/lanes/ED4, $KEEP = $S/keep/ED4 (this folder), kits in $S/codex_review/kits.
Env: `source $S/lanes/ED4.env` (copy in tools/env). Rules: the brief `link_first/agents/prompts/2026-12-26_ED4_name_editor.md`. STATE_ED4.md is the raw log; this file replaces it.

## 1. State of each kit
| kit | rows | state |
|---|---|---|
| E4_VARS_1, E4_CALLS_1, E4_VARS_2 | | landed |
| E4_CALLS_2 | 57 | landed 47dccfef47, claims released |
| E4_STATICS_1 | 71 | handed over, see section 6 |
| E4_INVSTAT_1 | 22 | edits done, all 22 byte-equal; not built, no row tests |
| E4_STATICS_2 | 35 | edits done, all 35 byte-equal; not built, no row tests |
| E4_GUIDEF_1 | 14 | edits done, all 14 byte-equal; not built, no row tests |

Later than the message to main: the open rows of STATICS_2 and GUIDEF_1 are solved. 0x01224140 and 0x0122A820 are byte-equal (k6.py). 0x00769270 left STATICS_2 (its type is another one, reason in notes.md). GUIDEF_1 has 14 of 14, not 9.

"Byte-equal" = the row's function against Fable.exe, with every relocation target, in the small tree $L/w2 on b5e48ec617. The builder's checks (strict, class tables, pre-check, pk_all, kit tests) have NOT run for these three.

## 2. What to do for each of the three kits
1. Clean $W on the newest origin/FullDecomp (`git checkout -q --detach origin/FullDecomp`).
2. `git apply $KEEP/<KIT folder>/edits.patch` (applied cleanly on b5e48ec617). If it no longer applies, run the scripts with cwd = tree and BASE = commit: INVSTAT_1/i1.py, STATICS_2/apply.sh, GUIDEF_1/g1.py.
3. `bash tools/localmodels.sh`, then `tools/rowtest.sh ROWS` (every changed row: PASS). New local classes to expect: STATICS_2 `CProfilingInfo` (4 rows) and `LSocketServer` (0x01221840); no header has them. ship.sh stops at a new local class until main has looked at it (SHIP_LOCALMODEL_OK=1 is main's word).
4. `git diff > $KEEP/<folder>/edits.patch`, then `git apply -R` of it. The build applies the patch itself.
5. Regenerate README_draft.md: `python3 tools/mkothers.py FOLDER`, `python3 tools/mkreadme2.py FOLDER KIT "title" "body"`. Give the title without "land:" and without "(KIT)": the tool adds both.
6. `nohup setsid bash $L/tools/build.sh KIT FOLDER "land: ..." > log &` (about 12 minutes). Log ends with BUILDDONE; good = `KIT_..._PRECHECK_PASS`, `PKGATE ... PASS`, `ship rc 0`.
7. If the only stop is `CHAIN_STOP tracker`: see trap 2, then `finish2.sh`.
8. Then `tools/post2.sh KIT FOLDER`, `tools/ownlink.sh KIT`, gained.py. Report to main.

Main's order: INVSTAT_1, STATICS_2, GUIDEF_1; at most two unlanded kits. C wants to hear when STATICS_2 is ready.
INVSTAT_1, not in any kit file yet: the line of 0x013B8C18 in `descriptive_names.tsv` must go (kit file DESCRIPTIVE.tsv, action delete; look first whether the builder writes it), and `data_vas.tsv` has the old names at 0x013B8C14 and 0x013B8C18 (witness lines; ask main who updates that table).
STATICS_2 touches two headers only (checked against the base); `CNavigatorExternalInterface.h` is used, not changed.
0x0121AE30 needs INVSTAT_1/PKD.tsv (a booked copy; the run script reads the file by itself).

## 3. Claims (row lists: rows.txt in each folder)
| kit | headers |
|---|---|
| E4_STATICS_1 | engine/CTexture.h (switch FABLE_RETAIL_CTEXTURE_BLANKTEXTURE) |
| E4_INVSTAT_1 | engine/CTCInventoryItem.h |
| E4_STATICS_2 | engine/CCRCSymbolMap.h; engine/CAFile.h stays claimed by C, one add-only switch allowed; the kit that lands second is built on the first |
| E4_GUIDEF_1 | engine/CPlayerGui.h |

Claimed, but no longer in a kit: 0x01224070 and 0x01224240 (out of STATICS_1), 0x00769270 (out of STATICS_2). Main can release them.
C gets 0x00699BF0 and 0x008CFF60 back when E4_STATICS_1 has landed.

## 4. Later list
- **RegisteredComponentsByType (0x013B8C28)**: private in both PDBs, bound public through engine/CAnimationEntry.h. One kit, whole group. 0x01229120 defines it; 16 more rows bind it (17 with it): 005dd090 005dd670 005dfeb0 005dfed0 005dfef0 005dff10 005dff30 005dff50 005dff70 005dff90 005dffb0 005dffd0 005dfff0 005e0c60 005e0ca0 005e0f00. varuse.py also shows 0x005DC070 as a user of the address that does not name it. The rows are not claimed yet.
- **RegisteredComponentsByToken (0x013B8C1C)** (main, 26 Dec): the same case; the PDB has it private (@@0), E4_STATICS_1 and all users bind it public (@@2). Goes with ByType.
- **CMemoryAllocator::Deallocator**: protected in the PDB. 0x0122A9A0 and 0x01224240 together; 0x0122A9A0 writes a copy of the deleting destructor that differs from 0x009A0AE0, a thin row would write it again (PKD.tsv, as in INVSTAT_1).
- 0x01224070: `rebuild/oracles/einit_thunks.tsv` holds the hash of its text; a new text needs a new hash line there (main's table).
- 0x00BD7110 0x00B812F0 (CurrentInterpolationInfo), 0x00A63DB0 0x00A64230 (NullChar), and what CALLS_2/others.md marks free.
- `descriptive_names.tsv` 0x013CA618 `GSystemManager`: both PDBs have its initializer (lib_system_manager.obj), the line says they do not. Remove it in the next kit with that address.
- 0x005E1F30: the landed home itself has a wrong local template spelling.
- 0x00769270: the pair is (long, bool, CCharString, long); not CProfilingInfo. Right type unknown.

## 5. List of double names (DOUBLE_NAMES/)
variables.tsv, functions_1..3.tsv: one line per wrong spelling (address, right name, basis, other name, kind, rows, holders); totals.txt: sums. 3,540 addresses, 4,946 rows. It was made before E4_CALLS_2 landed: `tools/dblnames.py` makes it again (first `tools/symidx.py`).
Main's order for the 929 rows that are free or A and whose address has a PDB name:
1. kind "wrong name", 2. "other class or namespace" and "other type or parameter list", 3. stand-ins.
Whole addresses, never a part of the rows of one name. If C holds some rows of an address, put the address on a list for C and leave it. Send main the row list of each kit to claim before editing. 60 to 80 rows a kit.

## 6. E4_STATICS_1
Kit `$S/codex_review/kits/E4_STATICS_1`, 71 rows, base b5e48ec617. Strict 51/51, pre-check PASS, tracker moves 43 of 43, kit tests 50/50, call targets 0 BAD, pk_all 0 differing copies gained, PKGATE PASS. The full gate has not run. Logs in STATICS_1/logs.
Open: ship.sh stops at "NEW LOCAL MODEL CDirtyDiscError" in 0x0121A110. It is the PDB's class (no data), no shared header has it, and the row had a made-up empty class there. Main decides on SHIP_LOCALMODEL_OK=1.
If a repair is needed: STATICS_1/apply.sh makes all edits; hdrs.py is the last of its parts.

## 7. Traps
1. **Census**: `prep: ... N left` must be 0. "no census cache entry at HEAD" = a landing changed the row's text: put an empty file CENSUS_OWN in the keep folder (then the private cache is used) and extra addresses in EXTRA_CENSUS.txt.
2. **Tracker moves**: `_$E2` rows go to "standin" and the builder does not predict it. Compare the `MOVE` lines in logs/precheck.log with the builder's EXPECTED_MOVES in the run log; put the difference in EXTRA_MOVES.tsv (each move once), copy the full list to the kit's EXPECTED_MOVES.tsv, run `FABLE_RUN=1 bash finish2.sh KIT "subject"`. Read every move first: "agree -> open" is a real loss, not a table matter.
3. **A stopped pre-check** leaves `ghidra_out/labels_kits_<KIT>_*.tsv` in $W: delete it. A stopped build leaves an assume-unchanged mark on `rebuild/build_candidates.ps1`: compare with HEAD, then `git update-index --no-assume-unchanged`.
4. **Copies that differ**: a definition of a variable writes out-of-line copies of its destructor and more. Run `tools/pk1.py ROW` before a build; each NEQ line stops the builder for that row. Cures that worked: another set of `fable_containers.h` switches (0x0121A6D0), an explicit specialisation as a declaration only (0x00B81D60), a size-optimised specialisation (0x012244E0), a PKD.tsv line for a thin row (0x0121AE30).
5. **Endless compile**: `engine/NUISystem_CUIDef.h` with only FABLE_RETAIL_CUIDEF makes cl loop for ever. Set FABLE_RETAIL_DEF_CLASS_BASE, FABLE_RETAIL_CCHARSTRING and FABLE_RETAIL_CDEFSTRINGTABLE too. try2.sh then shows only "No such file ... .obj" (its limit is 40 s). The same with 0x0121AE40: use the switches of 0x005DD670.
6. **One spelling, one example**: `reloc_bindings.tsv` has one example row per spelling. For the full list use others2.py / varuse.py, never that table.
7. **Access counts**: a public and a private spelling are two names. `varuse.py ADDR=NAME` shows both.
8. Two "land" commits per kit: the first holds the kit folder only, the second ("LF kit") the edits. Take the second as base.
9. Two functions with the same bytes: mkhand.py takes the first symbol that fits (0x0099A0F0 is `~set`, not `~_Rb_tree`; corrected by hand in STATICS_2, correct it again after a new mkhand run; same for 0x01228A50 `_$E2` in STATICS_1).
10. A refresh of $L/w2/rebuild/include drops the kits' header edits: run the kit's script again.
11. Do not edit in a tree while its build runs. Leave the functions behind 0x008FD1B0 to 0x009034F0 and the alignment questions alone.

## 8. Tools (tools/, used from $L/tools)
w2get.sh, try2.sh, own2.py (small tree: fetch, compile, compare with Fable.exe; `export BASE=<commit>`), pk1.py (copies), mkpatch.sh (small tree -> edits.patch), headobj.sh + mkhand.py (HAND.tsv, KIT.tsv), genmeta.py (labels, manifest, catalog, oracle lines from meta.tsv), varuse.py, others2.py, mkothers.py, symidx.py (index of all object symbols), selfchk.py, mkreadme2.py, localmodels.sh, rowtest.sh, build.sh / run_kit.sh, finish2.sh, post2.sh, ownlink.sh, gained.py, restore.sh.
