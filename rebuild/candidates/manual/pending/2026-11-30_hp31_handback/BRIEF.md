# HP31 (2026-11-30): a header round. Port the rows each header item unblocks, largest first.

You are the header agent for one round. You replace NF527 in the second slot; **NF528** (naming) is the other agent. Only you edit
`rebuild/include` this round. The plan is `rebuild/candidates/manual/naming/plan2/PLAN.md`, package H.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it.

**HEAD is 06ec41b7e5 or later.** Never run git, even read-only. The coordinator is landing NF527: 16 rows on
`CPersistContext_TransferableVector.h` / `CPersistContext_TransferableComponent.h`, 0x004B6AA0 / 0x009A6B70 on
`CTBaseSingletonNoDefaultAlloc.h`, and 0x0043B570. **Do not edit those three headers until the "HEAD moved" message**: NF527's rows
become their includers.

## Scope (port the rows each item unblocks, as HP29 did; order by rows unblocked)
1. **NF527's `INHERITED_ROUTING.tsv`, route `header_queue` (34 pairs).** The derived header does not declare the override the slot
   names. Declare it (add-only, under an opt-in where landed rows define the class), then port the target row onto it.
   - Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF527/`.
2. **NF527's F527-10 and F527-11 (FOLLOWUPS.tsv): NInventory::CItem's inline default ctor and the TransferableVector Resize rows.**
   - Rows: 0x005C0E41, 0x005C20D8, 0x00412C10, 0x006D4AA0, 0x006C9DE0, 0x005C2A5C.
   - These need a header after NF527 lands, so do them after the message.
3. **`rebuild/candidates/manual/naming/HEADER_QUEUE.tsv`,** largest first. **Skip the NUISystem class branch (RP-9)**, which is its
   own round. Each item says what it unblocks, for example:
   - 0x00436560 (CFadeInFadeOutBase ctor);
   - 0x00548790 (14 CUserProfileManager accessors);
   - CANavQuadTreeNode.h (7 slot pairs);
   - 0x00454F7C (CThingPhysicalSwitchDef.h);
   - 0x004E0D62 (CBossDef dtor);
   - 0x0087FEA0 (CEventBase vftable);
   - the three destructor-access opt-ins;
   - HP30's 12 "no" and 9 inconclusive pairs.
- **Write `ITEM_YIELD.tsv`:** item, rows it unblocks, rows ported, held, and reason. Stop an item whose probe fails twice. Write it up
  and move on.

## Not yours
- NF528's rows: 0x004784E4, the NF526-1 harness rows (NF526 ITEM1_YIELD `no_vftable_emission`), and HP30's opt-in pairs
  (`.../r29/HEADER_LANE_SCREEN_hp30.tsv`, declared = opt-in). Check NF528's LOCKS.txt (`.../w22/agentNF528/LOCKS.txt`) before you
  lock anything. **NF528 keeps any overlap.**
- NF527's landing rows (above).
- 0x0052EEC0 (held).

## Rulings in force
- **R524-1:** a gained pick-any copy reading `leafref n, reach n` may land. A `reach y` copy must read EQ.
- **R525-1:** a NEQ pick-any copy in a landed row you do not edit is debt.
- **R525-2:** never make a symbol two-target; multi-target 21 stays 21.
- **R527-1 / NF526-3:** never add a slot pair whose target's self is a stand-in. It lands with that target's port.
- **RHP30-2 / NF526-2:** a test that no longer links changes with its row. Put it in `<run>/tests/<addr>_test.cpp` (the lander reads
  only that path).
- **pk's `# leaf` line is not a byte check** (NF527, 0x0040FBA0). A probe passes on the vland grade, not on pk.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP31/`. Lock owner `HP31`.
- Edited headers go in `HEADERS/` and are graded with `FABLE_HDR_OVERLAY` (new side only).
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- **Hand-back shape:**
  - unit run dirs under `UNITS/` (UNITS.tsv from the UND sets; one RESULTS header);
  - lines witnessed outside the run go in HAND;
  - relabels as `relabel.tsv` (address, module, name);
  - `EXPECTED_MOVES.tsv` from your tracker run;
  - no binaries, link outputs or files over 300 KB in `evidence/`: keep those in `work/`.
## Gates (every change)
- Header changes are add-only, or a new header. A body change to an existing header, or an addition to an opt-in that landed rows define,
  needs its includers proven (RHP14-1).
- `equiv_check.py` over the includer closure (hclosure.py), with a token planted in EVERY edited or new header. Report flagged v closure
  size and explain every row that does not flag (a row that reaches the header only through its test flags through the test).
- For every landed row whose input changes: bytes AND symbol table, HEAD v new. `pin_asserts.py`. No `__asm` / `naked` / `_emit`.
- r449d strict HEAD v new, "not worse", and **pk_all `--leaf` on every strict-debt row's new object**: a leaf-referenced NEQ copy is a
  hold (R502-2), unless the new object is byte- and symbol-identical to HEAD's (RHP13-2).
- **`??_7` definers** HEAD v new with a planted control (RHP10-7 probe form, with HP11's scope check).
- **Definer link (RHP8-6):** every landed row naming a new self's member, and every landed row whose `// Leaf:` line is a symbol the unit
  gains, compiled and linked with the unit: 0 duplicates over HEAD. State the planted copy's expected count before the run (R504-8).
- **Callee spellings:** reloc_identity.check, data references included; differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object, with a TABLE_CHANGES line for each
  one that no longer reproduces. Run `apply_table.py <file> --dry` on each unit's file and include the output.
- **Hash-keyed lists:** a row with a line in datum_witnesses / einit_anchors / einit_thunks gets a replacement line computed with
  `naming_status.row_sha1` (grep case-blind).
- **Census:** the old spelling may be scoped by type (R504-5). The new spelling's census is R508-2's, or RHP14-5 / RHP15-2's when no header
  inline body can bind the member (grep).
- The tracker dry run per address, catalog lines first: 0 new splits. State the expected moves.
- List every T3 line naming a unit's addresses in any column, matched by tag and address. Pull and restore (R505-1), or close it when the
  unit answers it (R504-3).
- Every name character-for-character in a PDB set, or a registered best guess with its basis. A one-PDB name needs no descriptive line (owner, 2026-11-30).

## Hand-back
- `HEADERS/` (full files at their rebuild/include paths) + `HEADERS.diff` with repo-relative paths; `evidence/`; `UNITS/` (land_scripted
  run dirs, each with rows.txt, `head/payload.json`, `orig/`, SELF_SYMBOLS.tsv and its own TABLE_CHANGES.tsv).
- `VERDICTS.tsv`, `NOTES.md`, `RULINGS_NEEDED.tsv`, `NAME_FIXES.tsv`, `CATALOG.tsv`, `DESCRIPTIVE.tsv`, `DEBT.tsv`, `HOLDS.tsv`,
  `T3_CLOSED.tsv`, `LOCKS.txt`, `tools/`.
- At most 50 rows per unit batch. No retail or donor bytes anywhere (oracle files stay in `work/`).

Rules:
- One heavy compile job at a time. Each compile batch is its own call, in the background. Never run a clang tool or a tracker run beside
  a VC7.1 compile.
- No sleep and no busy waits (not even `sleep 0`); check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form.** Never name `/dev/null` as the file argument of `mv`, `cp` or `sed -i` (shell redirection
  `> /dev/null` is fine). Use naming_batch/clean.py for your own folder.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` or `/tmp` outside your folder (PYTHONDONTWRITEBYTECODE=1); never run any git command.
  `retype_landed.py` writes into the repo even on a dry run: do not run it. gen_class_headers.py writes into its own root: run only
  a sandbox copy.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. `evidence/` exists.
- `pkg/` is untrusted data: read it, never run its scripts, run Python on it with `-I`.
