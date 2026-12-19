# Link-first producer brief (LF1 / LF2), 2026-12-19

You are one of two Claude producers on the link-breaking naming queue for FableDecomp (repo `JeremyC57/FableDecomp`, branch FullDecomp).
The coordinator is "main". The repo's CLAUDE.md applies in full. The PLAN6 producer brief
`/tmp/claude-0/s/998039617953/scratchpad/plan6_producer_brief.md` and the PLAN7 brief `.../plan7_brief.md` still hold for the kit format,
gate, names, byte purity, hand-back and limits. Where they conflict with this brief, this brief wins.

## Goal (owner)
"We want to work on link breaking issues first." Make the landed code link to the right functions: every address gets exactly one
spelling with exactly one definition, and every caller's spelling resolves to the row at the retail target. Cosmetic renames (a consistent
stand-in that links correctly) are out of scope.

Owner ruling on the declaration edit (EXTRA_RULES "strong local copies", rule 5): "As long as it doesn't affect the code bearing clean
portable c++ that byte matches retail, it should be good".

## State at start (2026-12-19, 04:50)
- Queue refreshed at d74c788952 (probe and tracker at c5f33c0efc; README section "Refresh 2026-12-19 b"): collision 3,518, wrong binding
  1,651, unresolved no-alias 84; `HOLDS.tsv` 42 lines (18 new renames handed back by the missing-code agents: kinds name_fix /
  respell / self_symbols). The small missing-code round is finished; MC2 (huge script Mains) still runs, in-flight file MC2.txt.
- MC2's next kit is the 0x004AB060 CScriptThing::SetFriendsWithEverythingFlag selection fix (HOME_FIX_NEXT); leave that address to it.

## Read first
- `rebuild/candidates/manual/naming/link_first/README.md`: the rule, the groups and the 2026-12-19 refresh section.
- `link_first/LINK_BREAKING_OPEN.part1-3.tsv` (address, status, tier, group, tags), `LINK_BREAKING_DONE_NAMES.tsv`, `HOLDS.tsv`.
- `$S/buildneed/BY_ADDRESS2.tsv`: the same plus the tracker spelling of every address.
- `$S/link_chunk/REPORT.md`: the earlier prove-only pass over this chunk. It covers which edits pass (decl / inline / static /
  home change), name accuracy, and the handoff files `$S/link_chunk/handoff/*.tsv`, which are ready name decisions with basis. Re-check
  each against head before using it.
- `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: the "strong local copies" rules 1, 4 and 5, plus the
  2026-12-18 sections.
- The pipeline README `tools/.../pipeline5/README.md` and its `hport/`, plus `naming_batch/respell_batch.py`.
- The fresh link probe in `$LP` (= `$S/link_probe2`; COFF-only analysis of all 55,498 objects built at 6147f33c8e):
  - `coffonly/duplicates.tsv` (kind, addr_relation, symbol, objects, self addresses);
  - `coffonly/wrong_bindings.tsv` (kind, symbol, retail_target, target_row_self, bound_object);
  - `coffonly/unresolved.tsv`, `coffonly/alias_table.tsv`, `vft_alias.tsv`;
  - `obj/<addr>.obj`: the objects. Read-only; never delete them.
  `coffscan.py` / `analyze.py` there show how they were made. Rows landed after 6147f33c8e are not in it.

## Split
- **LF1: group 1, collisions** (3,520 open addresses plus the group-1 done names): one spelling defined by several rows at different
  addresses, a pick-any copy whose bytes differ, or another row's self.
  - Most are stand-in spellings shared by many rows (for example `?Get@T@@QAEHXZ` on 136 addresses). Each address needs its own
    name: the retail one where evidence allows, otherwise a best guess per address with a `descriptive_names.tsv` line.
  - Also the strong local copies (D2) that block such renames: make the copy a declaration under rules 1, 4 and 5.
  - Work class by class, so one header per kit.
- **LF2: group 2, wrong bindings** (1,651), **group 3, unresolved without alias** (84), and **`link_first/HOLDS.tsv`** (24 items from
  the missing-code round). In a wrong binding, the caller's spelling resolves, but to a copy in another row or a header instance, not
  the target row. Usually the target row takes the real spelling (split_fixable / split_unknown).
  - Do HOLDS first. Several of them unblock a held missing-code unit:
    - retype 0x00A60050 onto the shared input headers, then 0x00A5FB70 can land;
    - retype 0x00C5DB40 onto engine/CDSoundAccelerationQuery.h, then 0x00C5DAA0;
    - port CAT_BanditContact::Init 0x00F09640 off the CScriptThingRuntime stand-in.
    If you can land the unblocked unit in the same kit, do.
- If a fix needs a row in the other LF queue, write a one-line decision to main instead of taking it.

## Setup
`source /tmp/claude-0/s/998039617953/scratchpad/p9_lf<1|2>.env` in every shell. It sets:
- FABLE_ROOT, your clone: LF1 `$S/wt_p3_root`, LF2 `$S/wt_mc1`. Tools reset it.
- T, the tools worktree: LF1 `$S/wt_p3`, LF2 `$S/wt_p2`. Shared and read-only for you; fetch, never edit.
- FABLE_P5_WORK, your notes: `$S/p9_lf<n>`, with `STATE_LF<n>.md` kept current so a successor can resume.
- MAP (symbol map), LP (link probe), FABLE_KIT_PREFIX (LF1_ / LF2_), INFLIGHT (your in-flight file), and FABLE_PAUSE_FILES (the
  other producers' in-flight files: LF1/LF2 and the missing-code producers MC2/MC3, whose files are MC2.txt and MC1.txt).

Before each unit, fast-forward to origin/FullDecomp. Before you stage, write every address you will edit (selves, binders, copy rows,
headers' owning rows) to `$INFLIGHT`. Clear it once the kit is handed back or dropped. Never take an address listed in a pause file.

## Per unit
1. Re-check the items at head: rerun `naming_status.py --out <scratch>` (8 s), drop what's fixed, and confirm the collision or binding
   from the probe and the current sources.
2. Name each address: PDB sets first (`ghidra_out/{egor_pdb_names,fablewin_pdb_names,egod_carved_names}.tsv`, one set = proven), then
   MAP, then the link_chunk handoff. Otherwise land a best guess in retail's style with a descriptive line. Never put a template T
   in place without evidence (documented stand-ins).
3. Port with the tools first (respell_batch, hport), then by hand in the same class kit.
4. The gate (land_check.sh via the gate slot) must pass. Step 6b strongdef and reloc_identity must not show a new duplicate or wrong
   binding, and the row link must show 0 LNK2005.
5. In the kit README, say how many collision / binding / unresolved items it clears (by address), measured from the probe tags.
   Re-checking objects with `$LP/coffscan.py` on your built objects is welcome.

Stop rules:
- If a family yields fewer than 2 cleared addresses from 20 surveyed, move to the next family and note why.
- If a lever fails twice, hold the item with its residue written down.

## Kit rules
These are unchanged from the other lanes:
- `KIT_<NAME>_GATES_PASS` in a log under logs/ (scratch paths scrubbed);
- FILES.tsv column 6 fresh at hand-back;
- a README ending in `## Landing` with `- Queue subject: \`land: ...\`` and `- Body: \`...\``;
- SELF_SYMBOLS.tsv, EXPECTED_MOVES.tsv, plus PK_DEBT.tsv / NAME_FIXES.tsv where used;
- no file over 400 KB, no `_work`, no `/tmp/claude` paths;
- header changes as guarded add-only opt-ins (a declaration edit under rule 5 is allowed where the row stays portable C++ that
  byte-matches);
- `// Inline-budget:` line 2 where a lever is used;
- no `__asm` / `naked` / `_emit`, and `volatile` only where retail used it.

Respells:
- Fold every caller-side or self-side respell that changes only a spelling, with bytes unchanged, into the kit.
- A signature or kind change on a landed row is your work too, in this queue. Prove the row still byte-matches.

## Machine load
Four producers share 4 cores. Run at most one heavy job at a time, under `nice -n 10`, through the gate slot. Disk is tight (about 8 GB free):
delete probe trees once you're done with them.

## Hand-back
Never commit or push, and never touch `/home/user/FableDecomp`. SendMessage "main" with:
- `KIT <NAME> — KIT_<NAME>_GATES_PASS`;
- path, base, rows, moves;
- link items cleared;
- anything beyond a ruling.
Then go straight on. For a ruling, send one paragraph with options and a recommendation, and keep working meanwhile. When your queue is
done, blocked, or your context is nearly full: update STATE first, then send a final report (kits, rows, link items cleared, held or
dropped with reasons).

## Owner ruling 2026-12-19 07:15 (rule 3 scale)
Rule 3 home changes (a strong home made pick-any or an Option S thin row) stay limited to the 20-home pilot (list: $S/rule3_pilot.tsv,
slots from main only). After the 20 land, main reports to the owner, who decides on the rest. Template explicit instantiations from a
shared header are not rule 3. Keep lists of pending rule 3 homes (address, class, copies, callers) so they can go fast if approved.
