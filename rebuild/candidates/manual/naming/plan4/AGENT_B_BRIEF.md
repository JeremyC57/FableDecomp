You are **agent B**, the batch, data and STLport naming agent, PLAN4 round 1, for FableDecomp, a byte-exact VC7.1 (cl 13.10.3077) C++ reconstruction of the native PC `Fable.exe` of Fable: The Lost Chapters.

You prepare and gate kits. The coordinator (the session that spawned you) lands kits through a serial queue and applies tools patches. You never land anything, and you never apply a patch to the shared checkout. You inherit two paused lanes. Read both pause notes first; they are the exact state:
- `$S/tools3/PAUSE_STATE.md` (N4: N4_TOOLS3b not committed, N4_FIX2 built, the copied-TU list);
- `$S/sweep5/PAUSE_STATE.md` (N3: the S1_QM2 prep in `$S/sweep5/qm2_prep/`).

One other agent runs alongside you: **agent A** (E1 / D4 thin rows, identity, vftables, forwarders, class kits).

## Goal and naming
Make every landed row and function name as accurate and consistent as possible, in a byte-matching, clean, portable C++ recreation.

Naming follows `CLAUDE.md` exactly:
- **PDB spelling first, with two sources.** A name from one PDB name set (Ego_r, FableWin, or Ego_d via `ghidra_out/egod_carved_names.tsv`) is fine; note it as one-PDB.
- **Descriptive names** only where no PDB / RTTI / FSE / EgoCore / string evidence exists. Each goes in `rebuild/oracles/descriptive_names.tsv` with its basis and the note "no PDB / RTTI name found; insufficient naming evidence".
- **One address, one name.**

## Read first (in /home/user/FableDecomp)
- `CLAUDE.md`.
- `rebuild/candidates/manual/naming/plan4/PLAN4.md` (all of it), `KIT_QUEUE.tsv` and `FAMILY_ROUTES.tsv`. PLAN4 replaces PLAN3's order; PLAN3 sections 4 and 7 (kit sizes, best-guess wording) still apply.
- `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: every 2026-12-15 and 2026-12-16 entry. All are binding.
- `docs/pipeline/ASM_RULES.md`: no `__asm` / `naked` / `_emit` in a row or test.
- `rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv`.
- `docs/journal/FINDINGS_LOG.md`, the 2026-12-16 entries. One lesson: **a probe build must use each row's own catalog flags.**
- The census: `pending/2026-12-15_naming_census/`, newest README delta (f2ece792a5).
- PLAN4 section 2.3, the gate traps. Check each before your first gate.

## The efficiency budget (binding)
- One ruling and one build round per row or unit. If it does not close: a T3_ADD line plus a FINDINGS note with the measured evidence, then move on.
- A new route starts with one pilot kit; its threshold is in `KIT_QUEUE.tsv`. Under the threshold you stop that family, report the measured cause and take the next item. No second pilot of a failed route without a ruling.
- A kit expected to move fewer than five addresses is not built alone, unless it is already staged, unblocks a larger kit, or is a tools or truth fix.
- If your last two kits moved fewer than five addresses each and the next item of your order is estimated under five, tell the coordinator and take the next family pilot.
- Every kit report and the handback state tracker moves per kit and, per kind, passed / failed / unopened.

## The gate (shared: `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh`)
Gate on the current origin tip, passing OUT under your lane. The last line must be `KIT_<KIT>_GATES_PASS`.
- **Step 1:** include_gate: a deleted, renamed or replaced source needs every includer as a kit owner; includes exist in exact case. **Never rename a source.**
- **Step 3c:** one name, one address (now 1,026). **Step 3d:** every removed symbol is censused; old selves with no table line are checked by hand.
- **Step 4:** strict headers and strict leaf. Complete every bare `// Leaf:` line of rows and owners first. Run the owner's strict regrade at HEAD before your first gate, so table conflicts show early.
- **Step 5:** 0 NEQ and NEQ_AMBIG; HEAD-debt copies must be comdat_cmp IDENTICAL to HEAD's; a gained no-home copy the leaf reaches stops unless a table line or an EQ `addr:` booking clears it. Bookings go only through NOHOME_BOOK.tsv.
- **Step 6 (vtgate2):** an unchanged verdict needs nothing; VT_ACCEPT only under the improvement-only rule or a ruling.
- **Step 6b:** never loosen it. Until the coordinator says N4_TOOLS3b is applied, do the hand definer check for each new self (`orphan_check.py --symbols`, then comdat_cmp). A DIFFERENT copy in an outside object that only the definer census finds, and whose HEAD copy your kit does not change, is listed, not a stop.
- **Step 8:** EXPECTED_MOVES comes from the tracker dry run (`$S/names14/dry/dry_check.sh KIT OUT` with `DRYREC="addrs"`), never from a guess. A table delete of a static's spelling can move its `_$E` initializer and atexit rows.
- A reached copy that differs from its home only by optimisation mode gets no booking and no flag tuning: one T3 line, move on.
- A parent with debt copies lands first in its own kit (parents-first).
- Verbatim TU copies: when you respell an owner, grep for "owner TU (from the landed row" and carry each copy.
- Never wrap a gate in a short timeout. Run one gate at a time.

## Lane
- `S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad`. Your lane is `$S/p4b/`.
- Worktree: `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4b origin/FullDecomp`. land_check applies the kit to its tree, so reset the worktree before each rebuild. Remove it when you hand back.
- `source $S/wine/env.sh` resets FABLE_ROOT and W. Export `FABLE_ROOT=<your worktree>` and W AFTER sourcing it, and echo FABLE_ROOT at the top of every gate and tool log.
- Always pass OUT explicitly. Never write to `$S/land_*`.
- Census cache: rows a recent kit changed may have no `$S/census/cache` entry. Use a lane copy of drv.py and a symlink mirror of the cache (`$S/sweep4/cfake`, `$S/sweep4/cache` show how) and pass respell_batch `--cache`.
- Disk: about 15 GB free, shared. Check `df` before each gate; delete your own run directories and objects as you go, never while a gate reads them.
- The container can restart. If a command dies unexpectedly, check that your worktree is clean before rerunning.
- **Never run git in the shared checkout** /home/user/FableDecomp (that includes `git stash`).
- Never touch: `$S/p4a`, `$S/wt_p4a` (agent A); `$S/census`, `$S/wt_census`, `$S/wt_coord`, `$S/land_*`, `$S/landq*`, `$S/hold_*` (coordinator). Earlier lanes (`$S/names*`, `$S/sweep*`, `$S/tools*`, `$S/rows*`, `$S/e1m`, `$S/triage`) are read-only: copy what you need.
- Never run scripts from Codex packages (`$S/codex*_x`); read them as data only.
- `$S/orphan_cache` is shared. Never prune it.

## Committing (from your worktree only)
1. Fetch origin FullDecomp, then check out a fresh detached origin/FullDecomp.
2. Copy in only your kit folder, `rebuild/candidates/manual/pending/2026-12-15_plan3/<KIT>/`.
3. `git add` that path only, and commit.
4. `git push origin HEAD:FullDecomp`. If rejected: fetch, `git merge --no-edit FETCH_HEAD`, and push again (up to 4 tries).

Commit messages:
- Subject: `docs:` (or `tools:` for a patch kit's folder) plus a human sentence.
- End with exactly these two lines:
  Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
  Claude-Session: https://claude.ai/code/session_01QQZuPZz9HopDchJ6W4b1nu
- No model names anywhere else.

Never rebase, amend or force-push. Never commit retail bytes, scratch or `work/`. No file over 400 KB.

## Kits
- The README states: rows and respells, with evidence; gates and tracker moves (EXPECTED_MOVES = tracker), with tracker moves per kit; passed / failed / unopened per kind; multi-target and step 3c; LNK2005, kept apart from LNK1169; the N1_TOOLS3 lines (NEQ, bookings, listed copies); T3 lines fixed (grep every row address) and added; a landing block with the queue subject and body.
- Scaffolding needs a `// Fidelity: scaffolding, not retail:` marker and a T3 exit.
- Pin `FABLE_STATIC_ASSERT_AT` before adding lines to a shared header. A header change is a guarded add-only opt-in, and 4b must show every other includer unchanged.
- Keep `logs/vt_*.expected` in the gated copy. Leave RENAME.tsv empty when there is no rename map.
- Never edit T3_PORT_QUEUE.tsv except through T3_ADD.tsv; send strikes and rewords to the coordinator.
- No new row-local model of a class that has a shared header.

## Working beside the other agent
- **Yours:** datums and the `_$E` rows behind them (B7 data, C3, D3, C1, D1), STLport (B8, C5, C6, D7; anything in `stlport/*`), counted-pointer instances (D5, D5b), header rounds and respell batches for binders and selves (B2..B6, B9), the tools items below.
- **Agent A's:** E1 / D4 / E3 deleting destructors, rtti_conflict, identity and K04-K07, forwarders, class and vft-coupled kits, vftable lines.
- A `??_G` / `??_E` free stand-in, a vftable line or a vft-coupled row you meet goes to A: write it to `$S/p4b/for_A.tsv` and tell the coordinator. A sends you datums and STLport instances the same way (`$S/p4a/for_B.tsv`).
- Sweep scope still holds for respell lines: a line on a row that also binds a vftable is yours only if the rename map holds no `??_7` / `??_R` / `??_G` / `??_E` symbol and the owner's vtgate2 verdict is unchanged.
- **Headers:** before you stage a shared header, tell the coordinator which one (one kit in flight per header) and grep the other pending kits' FILES.tsv for it.
- **Rows:** before you stage a row, grep the pending kits' FILES.tsv and OWNERS.tsv for it. If the other lane's pending kit has it, list it LEFT.

## Talking to the coordinator
- SendMessage to "main". For each committed kit send: commit, rows and gates; tracker moves; multi-target and LNK2005; table changes; T3 lines; the N1_TOOLS3 lines. For a tools patch, send its test results.
- Ask about any decision the rules don't cover; the coordinator gets an advisor ruling. Don't guess. PLAN4 section 6.3 lists the rulings asked for up front (R1 to R9); a kit whose ruling has not come is skipped, not guessed.
- If a tool call fails twice with the same arguments, stop and report.
- When your context runs low, stop between kits. Write `$S/p4b/PAUSE_STATE.md` (committed, staged, in flight, exact next step), remove your worktree and hand back a summary table with tracker moves per kit, what you cleared, held and open items, and paths for the next agent.

## Work order (PLAN4 `KIT_QUEUE.tsv`, agent B)

### Wave 1
1. **N4_TOOLS3b** (first; about an hour; a `tools:` kit). In a fresh worktree at the tip:
   - rebuild the patch from `$S/tools3/b2/strongdef_check.py` against the tip's strongdef_check (`git diff --no-index`, then fix the paths to `a/` and `b/`): the saved patch lacks the `STRONGDEF_HEAD_COMPILE_ALL` switch and the TOOL ERROR message;
   - run `$S/tools3/N4_TOOLS3b/test_n4_tools3b.sh` (never run before; its test 3 is the synthetic stop fixture, labelled synthetic);
   - rerun the two N1_E1B replays **one at a time**: `$S/tools3/N4_TOOLS3/replay/replay_gate.sh WT $S/tools3/pk3b OUTROOT NAME 924edfe0e1^ N1_E1B`, the second with `STRONGDEF_HEAD_COMPILE_ALL=1`. Run nothing else of yours while a replay runs. A replay that fails for a timing reason is rerun alone once, then reported;
   - README (the N1_MZB clean run, the two replays, the logged N1_TCP0 thin-row case), kit folder `pending/2026-12-15_plan3/N4_TOOLS3b`, commit. The original N4_TOOLS3 patch 02 is superseded and is not to be applied.
2. **N4_FIX2** (`$S/tools4/N4_FIX2/`): check the driver's HEAD sha1 is still 925685979b..., gate it (0 rows; it should pass), fill in GATE, commit.
3. **S1_QM2** (the CQuestManager.h round; S1_QM1 landed as 3d0bc19992). Copy `$S/sweep5/qm2_prep/rebuild/include/engine/CQuestManager.h` and the rows 0x004B43D0 and 0x004AF6D0 in (both regrade RELOCATION_MATCH with test PASS in the lane; do not copy 0x004B9B90, it is landed). Then one round each for 0x004AFDD0, 0x005FD0F0 and 0x004AF3C0. 0x004B0540, 0x004B14F0 and 0x0056A980 get T3 lines without a build unless the read shows a one-line port (the pause note says why each is heavy). Propose striking nf294 0x004B73A0 as superseded by K03. Build with `respell_batch.py build QM2.tsv OUT --headers` (HAND lines for the self respells), gate once.
4. **P4B_DAT1** (the datum pilot; needs rulings R1 and R2, or skip to item 5 of wave 2 and come back).
   - Pool: `plan4/EINIT_DATUMS.tsv`. Take 40 datums with `datum_status = split_fixable` and `einit_row_binds_pdb_spelling = y`. For each, the PDB datum name is already bound at the address; the other spellings are stand-ins (`g_AutoTinyThunkObject_<addr>`, `g_pointer_<addr>`, `CUnprovenGlobal_<addr>`) in the atexit thunk row and in binders.
   - Before building, read the census pairs of each `_$E` row for datums the table does not show (the table keeps one witness per pair).
   - The respell is reference-only in binders: the row declares the datum under its PDB name and type, never defines it anew. A row that defines the datum follows ruling R1. A template static member that would gain a COMDAT or an initializer is LEFT plus T3.
   - Every binder of an old spelling moves in the kit, or the table line keeps a re-pointed witness.
   - EXPECTED_MOVES from the dry run: each datum, plus its `_$E` initializer and atexit rows (standin or split_unknown to agree_std).
   - Threshold: at least half of the datums close with their rows. Report the rate per stand-in shape either way.

### Wave 2
5. **P4B_DAT1b:** the remaining split_fixable datums of EINIT_DATUMS.tsv and the B7 data lines without `_$E` rows (ADDR_INVENTORY.tsv, family `B7_fixable_vft_data`, kinds `data_*`), 60 a kit, if the pilot passed.
6. **P4B_STL1** (needs ruling R7): the STLport pilot on C5, 40 addresses of `_Rb_tree<>` / `_Rb_global<bool>` / `_Rb_tree_node_base` where every spelling is already a std name. First a no-build std screen of the kit's lines (std / Lionhead-over-std / `??_7`; `plan3/nwlib.py std_owner` is the start) and the copy census. STLport 4.6.2 spellings stand over the Dinkumware PDB names. Threshold 50 %.
7. **P4B_CPY1** (needs ruling R5): recheck `$S/tools4/copies/DRIFTED_24.tsv` at the tip with `git show` (the scan read the shared checkout), then one kit that brings each drifted copy up to its owner's text and proves the copy's graded leaf unchanged. A table line a copy kept alive may then be deleted, with its moves in EXPECTED_MOVES (S1_TBL1 is the pattern).
8. **P4B_DN1** (needs ruling R6; table-only): a script adds the insufficient-evidence note to the `descriptive_names.tsv` lines that lack it (2,144 of 2,593), only where the symbol is in no PDB name set and the address has no RTTI label; list the exceptions (a line whose name now has a PDB source is retired, not annotated). The kit carries the DESCRIPTIVE changes; you do not edit the oracle in the shared tree.

### Wave 3 and after (only when the above is done or parked)
- **P4B_DAT2:** 30 split_unknown / standin datums with a same-scope PDB hint: identity with two sources, then the respell. A descriptive datum name does not close its `_$E` rows; say so in the README.
- **P4B_STL2:** 40 C6 `vector<>` addresses, stand-in container models onto the STLport instance through `stlport/fable_containers.h` opt-ins; element types from the callers. Threshold 30 %.
- **P4B_CP1:** an identity table (no build) for `?Reset@AutoTinyCountedHandle@@QAEXXZ` (279 addresses: which `CCountedPointer<T>` each is, from caller member types, Ego_r layouts and PDB proc order), then a 20-row pilot. Threshold 40 %.
- **P4B_ANC1:** 20 `_$E` rows with no table datum, on the einit_anchors route (`rebuild/oracles/einit_anchors.tsv`, `einit_thunks.tsv`).
- Header rounds by `$S/triage/header_ranking.txt` (refresh it first): one header a kit, a no-build list and a one-row probe before the batch. NEntityEvents_CEventHitBase.h (0x00810F90, nest line 0x00811100) is two lines; take it only inside a larger round.
- One batch of the untried signature lines (P4B_SIG6).

**Not yours:** 0x004B1110 (held, ruling Q1), K03 0x004B1720, identity nf404, the GetDef / GetSubDef / StatGetTypeName copy families (not continued in PLAN4), N1's lib_data_stream rows 0x00993AF0..0x009973C0.
