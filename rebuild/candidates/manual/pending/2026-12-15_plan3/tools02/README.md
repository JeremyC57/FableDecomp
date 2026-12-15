# tools02: one shared kit gate, the respell batch tool, the callee-identity screen, and vftables classed by class

PLAN3 section 6 items G1, G2 and G6, plus the owner's PLAN3 decision 4 (2026-12-15, EXTRA_RULES "2026-12-15 PLAN3 owner decisions":
the tracker classes a `??_7` by its class name). New files and patches only; nothing in `tools/` changes until the coordinator applies them.
Patches are unified diffs against origin/FullDecomp at a6a9ebeede; `git apply --check -p1` is clean there.

| file | item | what |
|---|---|---|
| `new/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh` | G1 | **the shared kit gate.** n12's fork (r10 + t04 7c + n02 7d + n12 3a) with r14 / r20's link reading folded in and the additions below. `land_check.sh [KIT] [OUT]` |
| `.../coordinator/kit/land_check.stub.sh` | G1 | the two-line `land_check.sh` a new kit carries: `exec`s the shared gate with its own folder. It names `ghidra_out/labels` in a comment, so land_followon leaves the labels file to the gate (as with the forks) |
| `.../coordinator/kit/hdr_gate.py` | G1 | the shared-header stop (steps 0e / 1e) |
| `.../coordinator/kit/strongdef_check.py` | G1 | the strong-definition pre-check (step 6b), added at the coordinator's request after S2_01 |
| `.../coordinator/kit/{apply_new_rows,catalog_reindent,comdat_cmp,leafeq,lmap}.py` | G1 | the kit-local helpers, now shared (byte copies of the 36 / 28 / 13 identical kit copies; leafeq / lmap also look one folder up for `coordinator/objeq_rename.py`, which is byte-equal to every kit copy) |
| `.../coordinator/kit/LEGACY_FORKS.txt` | G1 | sha1 of every kit `land_check.sh` fork in `pending/` at a6a9ebeede: land_followon still runs those unchanged |
| `patches/01_land_followon_kit_gate.patch` | G1 | land_followon stops on a kit `land_check.sh` that is neither the stub, nor a byte copy of the shared gate, nor a listed legacy fork (`ALLOW_KIT_FORK=1`: a coordinator call) |
| `new/.../naming_batch/respell_batch.py` | G2 | the general form of n06/access_batch.py: `prep` (HEAD record, object-truth pairs, letters-only edits by itself) then `build` (prove every edited row or revert it; write the kit and LEFT.tsv) |
| `new/.../naming_batch/census_pairs.py` | G2 / G6 | census-cache reader for any tree (the naming agent's pairs.py hard-coded one worktree), retail bytes per row, retail reference scan |
| `new/.../naming_batch/identity_screen.py` | G6 | the callee-identity batch screen: a verdict per (binder, symbol, target), no edits |
| `patches/02_naming_status_vftable_class.patch` | owner decision 4 | `naming_status.py`: a `??_7` name is classed by its class (`vft_basis`), not as a compiler name |
| `patches/03_census_nw_vftable_class.patch` | owner decision 4 | the census's `nw.py` spelling classes follow (its object statuses already come from naming_status itself) |
| `test_tools02.sh` (+ `test_g2g6.sh`) | all | prints `TEST_TOOLS02_OK`; `logs/test_tools02.log` |

## G1: the shared kit gate (`coordinator/kit/land_check.sh`)
PLAN3 names `coordinator/land_check.py`; that script drives land_scripted run dirs, a different pipeline. Kits land through
`c32/land_followon.sh`, which runs `bash <kit>/land_check.sh OUT` and wants a last line ending `_GATES_PASS`. So the shared gate is the
kit fork itself, promoted, with the smallest diffs:
- **Kit folder.** `land_check.sh KIT [OUT]`, or with no KIT the folder the script sits in. A kit may therefore carry a byte copy of the shared
  gate plus its `tools/` helpers: that is how a kit gates **before** tools02 is applied, and land_followon accepts it (it is `cmp`-equal to
  the shared file). After tools02 is applied a kit carries only the stub. Staged files are read from `<kit>/stage/<path>` (FILES.tsv column 4
  hard-codes the folder the kit was built in).
- **7c / 7d** as n12 (RENAME.tsv column 3 = owner; LEAFEQ.tsv). **`$L` labels**: 7c drops the kit's `$L...` lines and regenerates the
  compiler-local label map from the HEAD and new objects (lmap.py: same section and value, storage class 3); 7d adds the same map to leafeq's.
  A header that lands after the kit was built can no longer leave stale label numbers (n10's lesson). objeq_rename still requires every map
  line used and every byte and relocation equal.
- **3a** SELF_SYMBOLS_DROP.tsv (n12).
- **Header-policy stop (0e / 1e, `hdr_gate.py`).** Before the files are applied, the verifier's own warnings
  (`shared_header_redefinitions` + GENERIC_STRUCT) are taken from the HEAD text of every staged row source (a renamed row: the text at the
  catalog's HEAD path for that address); after, a row source whose text gains a warning class stops the run, **HDR_AS_HEAD or not**. That
  closes the n13 hole: n13 now stops at 1e with six gained `SHARED_HEADER_AVAILABLE C<Sub>BankStateBlock` warnings. A new row listed in
  HDR_AS_HEAD.txt stops at 0e. Tests' gained warnings, new local classes with no header, and declarations added to a headered local
  model are notes (`OUT/HDR_GATE.txt`); the verifier's policy covers row sources, and tests model fixtures.
- **Link (7, 7b).** LNK2005 symbol sets from the full `link.log` of each side (r14: lnk.py's stdout stops at 20 lines; n12 still read the
  stdout), and only the LNK2005 lines are kept (`LINK_*_lnk2005.log`, r20: the full logs pass 400 KB).
- **Strong-definition pre-check (6b, `strongdef_check.py`; coordinator request from S2_01: 0x00848DB0 CModeSleepBed v 0x0084B7C0).** Each
  row object's defined external symbols are intersected with the other landed rows' selves (self_symbols.tsv); only the rows hit are
  compiled, and a hit where one definition is strong is a clash. Strong means a plain section or a COMDAT of selection 1 (no duplicates):
  VC7.1 here puts every function in its own COMDAT, an out-of-line one with selection 1 and an inline or template instance with selection 2
  (any), so the selection, not the COMDAT bit, tells an owner's body from a pick-any copy. A clash stops before the link unless it is
  known: the owner's HEAD object had it, or an Option S thin row's landed parent unit carries it (HEAD debt), or the strong owner is a row the
  kit declares in DEFINERS / OWNER_DEFINERS (the full link judges it against the definers' own link, as r20's ConvertVector / C3DAnimation-
  Interpolator debts). `OUT/STRONGDEF.txt` lists CLASH / HEAD / LINKED lines. So it catches the S2_01 case: a landed strong owner nobody declared. Rows of the kit and an Option S parent are not compared.
  The full link (7, 7b) still runs; 6b only fails early and names the landed owner.
- **Timestamps.** `[step <id>] <utc> +<s>` before each step, `OUT/STEPS.tsv`, and a `steps (s): 0=9 0b=0 ... total=38` line before the
  `_GATES_PASS` line, so the floor's breakdown lands in the batch README.
- **Size guard (10).** Any `OUT/*.log`, `OUT/*.txt` or `OUT/pk/*.tsv` over 400 KB (the files land_followon copies) stops the run.
- Last line `KIT_<KIT>_GATES_PASS`. The labels file is `ghidra_out/labels_<hand-back root without its date>_<kit>_<day>.tsv` (for
  `2026-12-15_advisor_work/n12` the same name as the fork's).
- Not folded (advisor scope): g20 / g52 HEAD_DUPLICATES, and PLAN3 G5's reduced path.

## G2: `respell_batch.py`
`prep KIT.tsv OUT [--auto]` on a clean worktree: the HEAD tracker record, the object-truth pairs of every owner row (census cache), one
line per (owner, target, wrong spelling X, target spelling P), and with `--auto` n06's letters-only edit (a declaration inside a local class
of the owner's own source; never a virtual letter; never a self const change). The agent then edits the remaining rows by hand.
`build KIT.tsv OUT [--hand HAND.tsv] [--local-gate]`: for every changed row source, header policy (as 1e), HEAD and new compiled at the
row's path with its catalog flags, the map = the kit's (X -> P) pairs present on each side + HAND lines + regenerated `$L` labels,
objeq_rename (7c), or for a self respell whose class model changes leafeq (7d, at most one callee pair), and the second-target refusal
(an external non-placeholder P bound at another target; an X the row binds at two targets). A failed row is restored to HEAD and its
lines go to LEFT.tsv with the reason. The kit: FILES / stage, OWNERS, RENAME (no `$L` lines), LEAFEQ, SELF_SYMBOLS / RENAMED, TABLE_CHANGES
(delete when no census binder of (X, T) is left, rewitness when the witness was respelt and others remain, add (P, T) when absent),
HDR_AS_HEAD (owners with warnings at HEAD), OWNER_DEFINERS (landed rows whose self is a new defined name), EXPECTED_MOVES (predicted from
the census, then checked by the tracker on the worktree with the kit's tables applied: a mismatch goes to FINDINGS.tsv and is never copied
over the prediction), land_check.sh (stub, or `--local-gate` the shared gate + tools/).

## G6: `identity_screen.py`
`identity_screen.py IN.tsv OUT.tsv` takes a PLAN3 kit / I-list file or a `binder symbol target` list. The census target is retail's call
target, so the screen asks which address owns the name: X's landed selves and other bound targets, the PDB sets holding X and P, P's other
targets, the binder's retail references to the target and to X's other home (rel32 + absolute dwords in its catalog bytes), and the PDB
build order of X and P against the retail order of their homes. Verdicts: `respell`, `respell_xhome`, `respell_swap` (t04's crossed pair),
`identity_ruling`, `both_referenced`, `not_referenced`, `unbound`. The PLAN3 I-list result at a6a9ebeede is `logs/IDENTITY_SCREEN_I.tsv`.

## Owner decision 4: `??_7` classed by its class (`patches/02`)
`is_std` no longer counts a `??_7` as a compiler name unless its class is a std / STLport class. `vft_basis(sym, addr)` classes it:
`std`; `rtti_other` (rtti-vtables.tsv names another class at this address: rtti_conflict, T3); `standin` (the tracker's stand-in shapes);
`rtti` (RTTI names this class) and `pdb_class` (a PDB name set holds a member of this class scope): both count as proven like a PDB name,
also for split classification; `descriptive` (a registered best-guess name has this class); else `unverified`. Template classes are
compared through llvm-undname. The record gains `vft_basis`. Measured shift at a6a9ebeede: `logs/VFT_SHIFT.tsv` (summary below).

At origin/FullDecomp (a6a9ebeede), 210 addresses move, every one an address with a `??_7` spelling (the test checks that):

| status | before | after | delta |
|---|---:|---:|---:|
| agree_std | 5,599 | 5,400 | -199 |
| agree_unverified | 3,102 | 3,165 | +63 |
| rtti_conflict | 75 | 128 | +53 |
| agree_descriptive | 2,335 | 2,384 | +49 |
| agree_pdb | 35,019 | 35,044 | +25 |
| standin | 7,367 | 7,376 | +9 |
| split_fixable | 3,781 | 3,790 | +9 |
| split_unknown | 6,347 | 6,338 | -9 |

Moves: agree_std -> agree_unverified 63, -> rtti_conflict 51, -> agree_descriptive 49, -> agree_pdb 25, -> standin 11; split_unknown ->
split_fixable 9; standin -> rtti_conflict 2. The new rtti_conflict lines are mostly a missing namespace (`??_7CTCShotDefinitionThrow@@6B@`
where RTTI names `NThingShot::CTCShotDefinitionThrow`, `??_7CUIStateDef@@6B@` v `NUISystem::CUIStateDef`, the NPlayerGui drawers): real
mangled-name errors in landed vftable emitters, now visible. 0x012B4E08 (`??_7CMemoryStream@@6B@`, n14 OPEN-1) reads agree_unverified
(no RTTI, no PDB class of that name). Two refinements came from reading the first measurement: an exact PDB symbol outranks a class-only
proof when an address has both (else 98 CSprite-style multiple-inheritance tables went split_fixable -> split_pdb_multi), and a
multiple-inheritance table needs its base proven too (`6BCComponentBase3_Retail@1@@` is GOTCHAS 586's stand-in: standin). Template
classes: rtti-vtables.tsv spells them without arguments, so RTTI proves the template, not the instance (no false rtti_conflict). Per-address
list: `logs/VFT_SHIFT.tsv`.

## Tests (`bash test_tools02.sh <worktree>`; `logs/test_tools02.log`)
All parts pass (`logs/test_tools02.log`; the full run's one FAIL was LEGACY_FORKS.txt missing four forks other agents committed during
the run; regenerated, the part reruns OK). In short:
- **G1 positives**: n12 (table only, 3a), n07 (30 / 35 `$L` lines, now regenerated), n03 (7d), n11 (Option S), n10 (`$L`, owner definer),
  n06 (36 owners), r20 (new rows, row link) replayed at their landing parents under the stub: every gate line equal to the kit's committed
  `logs/land_check.log`; n10 with its `$L` numbers deliberately renumbered still passes (map regenerated: kit 3, regenerated 3).
- **G1 negatives**: n13 stops at 1e (6 gained SHARED_HEADER_AVAILABLE C<Sub>BankStateBlock warnings); a new row in HDR_AS_HEAD stops at 0e;
  a planted extra function stops at 7c; a planted strong datum in two LEAFEQ owners stops at 7b from the full link.log; a planted
  out-of-line definition of 0x00557840's self is stopped by pk_all at step 5 in a whole run, and 6b, tested directly on that object, names
  0x00557840 (strong v strong) while the clean object passes; the size guard stops with its limit lowered.
- **land_followon**: accepts the stub, a byte copy of the gate and every listed legacy fork; stops a new fork; ALLOW_KIT_FORK=1 passes.
- **G2**: n06 replayed from its 52 TARGETS lines at its parent: the tool's own letters-only edits prove exactly n06's 36 owners, with n06's
  table deletes and EXPECTED_MOVES, the tracker check matches, and the kit it writes passes the shared gate (36 rename equalities, 30
  moves). It reproduces n06's two drops (renamed NEQ pick-any copies) and resolves overloads by trial compile. Negatives: a planted function
  and a planted local `CThing` model are reverted with their reasons, and leave the rows at HEAD.
- **G6**: t04's crossed mouse-button pair reads `respell_swap` (both PDB orders agree); n10's duplicate self reads `identity_ruling`; a
  planted pair reads `unbound`; the PLAN3 I-list (543 expanded lines) at origin: 100 respell, 6 respell_xhome, 6 both_referenced, 431
  identity_ruling (232 duplicate selves, 199 a PDB name bound at 2+ addresses), `logs/IDENTITY_SCREEN_I.tsv`.
- **naming_status**: 210 moves, all on `??_7` addresses; std-class tables stay agree_std; 11 vft_basis unit cases.

## Applying (coordinator)
1. Copy `new/tools/...` into the tree (all new paths). `git apply -p1 patches/0*.patch` between landings.
2. Regenerate `coordinator/kit/LEGACY_FORKS.txt` at the applying commit if kits with new forks were committed since a6a9ebeede (the header
   line says how; the test checks that every kit `land_check.sh` in the tree is listed).
3. Run `bash test_tools02.sh <a worktree>` once, commit as `tools:`. The naming_status change moves tracker counts (VFT_SHIFT.tsv); land it
   between kits, and rebase any pending kit's EXPECTED_MOVES on it (a pending kit whose targets carry a `??_7` spelling may move differently).
