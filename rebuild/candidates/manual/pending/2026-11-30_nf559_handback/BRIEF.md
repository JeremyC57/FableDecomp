# NF559 (2026-11-30): naming: a 22-row pool (NF556's reopened R499-2 rows, three push_back reissues, 12 slot-named AI / combat rows); no `no_time` verdicts

A naming agent alongside **NF558**. You may not edit `rebuild/include`. A row that needs a header change goes to FOLLOWUPS with the
exact change it needs.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2).**

**HEAD.** The coordinator is landing NF556 (1 run) now.
- **Read and screen first.** Take no tracker base, no `orig/` copy and no lock until you get the "HEAD moved" message.
- Never take one while the landing marker exists (last section); check for it before every lock and before every screening compile.
- Never run git, not even read-only, and never read files under `.git/`.

**Your pool is small on purpose: 22 rows.** Every row gets a **probed** verdict in VERDICTS.tsv: `ported`, `held`, `header_lane` or
`not_naming`, each with the probe's evidence (a compile, a disassembly or a callee check; "read the source" is not a probe). `no_time`
and "held: not reached" are not allowed. If you cannot reach a row, say so in NOTES and stop.

**Read first:**
- `POOL.tsv` in your folder (each line's route says what to do):
  1. **Six rows NF556 held on R499-2** (0x0084D8B0, 0x0055AC90, 0x0057AE53, 0x00724240, 0x00A6AAA0, 0x009A6610). NF557-1 / NF556-1:
     R499-2 governs the spelling the row binds, not the callee's own self; a callee spelling that is character for character in a PDB
     set may be bound even while the callee's self is a stand-in. Each callee also needs its NF542-2 tie (the Ego_r / FableWin twin
     calls it at the same point). NF556's drafts and evidence are in `.../w22/agentNF556/`.
  2. **0x00958C00**: NF556 held it on NF553-1, which has run (NF554-1 amended).
  3. **Three push_back reissues** (0x00BD27F0, 0x00BA6EF0 from NF557; 0x0071DE20 from NF556): each was ported and gated, then pulled
     because its gained pick-any std::vector push_back reads NEQ at a table address (NF532-4). Compile the push_back the way that
     address's own TU does (its pragmas / flags / opt-in), so the gained copy reads EQ there, or hold with the evidence. Start from the
     earlier agent's draft.
  4. **12 slot-named rows** (CAIStateGroup_MinionFollowThing / BanditPlayDice / TavernKeeper / CreatureUseCoverBase / Guildmaster,
     CCombatActionBase): the header declares each member and its own `ret N` matches its slot label; each needs the NF542-2 check
     (a leaf needs a slot neighbour with a different N that also matches). NF557's B2 (`.../w22/agentNF557/batches/B2`) is the recipe.
- Rulings NF553-1, NF554-1 (amended), NF542-2, NF555-1..5, NF556-1..4 and NF557-1..3 in BRIEF_NF_BATCH.md, and GOTCHAS' nf557
  lines (a rederive GONE + NEWPAIR needs a TABLE_CHANGES line; a same-spelling rewitness is action `rewitness`; a gained NEQ pick-any
  copy at a table address fails pk even when that address's own row defines it pick-any).
- **Every gate runs, the clang layout check (R484-1) included:** no gate is waived because a leaf is raw-equal.
- **Tools:** copy NF557's `tools/`, then delete every `cat .../.git/refs/heads/FullDecomp` line before running anything (base553.sh,
  chainB2.sh, job_trk553.sh, job_trk553b.sh, job_trk555.sh, job_trkall555.sh, setup555.sh). Never read files under `.git/`; take the
  HEAD commit from the coordinator's "HEAD moved" message.
- NF558's brief (`.../w22/agentNF558/BRIEF.md`) for what it owns; its LOCKS.txt is live.

**Overlap:**
- NF558 holds a 20-row pool (`.../w22/agentNF558/POOL.tsv` and its LOCKS.txt).
- Every row NF541..NF558 landed or held is not yours, except the rows in your POOL.tsv.

## The route per row
- **Retype:** the row moves its row-local model onto the class's engine header, or respells the parameter / return / qualifier, and
  takes the PDB self.
  - A row-local retype that agrees with the header is a respell (NF544-1).
  - A retype into a class the row reaches into needs that class's engine header, else the row goes to `header_lane` with the exact
    change.
- **Callee identity:** a callee bound only under a stand-in has to be respelled in the same unit (R499-2), or the row is `held`.

## Not yours
- The virtual class moves, NF554's other slot-named rows, 0x00706800 (its target's self must be fixed first).
- NF554's deleting destructors and implicit `operator=` rows, and its `pass_nodecl` rows (header lane).
- The 30 `??0` / `??1` rows (base-dtor design item).
- HEADER_QUEUE items, and every HOLDS address your pool does not name.
## The checks for every row (NF532-4 / NF534-1 / NF535-1 / NF536-1)
- R524-1's `reach n` counts only from your row's own leaf. For each gained copy whose name is in reloc_bindings.tsv, a landed row must
  already define it, or it must read EQ at that address (pk `--addrs`); land_check's pk stage fails it otherwise.
- When a row makes a name a self, or makes an owner pick-any, pk every census object that emits that name with `--addrs`.
- A ctor port that makes the object store a base vftable gains that base's `??_G`: it must read EQ at the base's address.
- R489-3 for pointer -> reference retypes, and an enum comes from its engine header or the row holds.
- Any row that emits a vftable: compare its emitted slots with retail's vftable.

## Not yours (also)
- NF558's pool. HEADER_QUEUE.tsv items. Every other address in HOLDS.tsv that your items do not name
  (`rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`).

## Rulings in force
- **R524-1:** a gained pick-any copy reading `leafref n, reach n` may land. A `reach y` copy must read EQ.
- **R525-1:** a NEQ pick-any copy in a landed row you do not edit is debt.
- **R525-2:** never make a symbol two-target; multi-target 21 stays 21.
- **R527-1 / NF526-3:** a slot pair whose target's self is a stand-in lands only with that target's respell.
- **HP31-1 / HP31-2.**
- **NF537..NF557 and NF556 rulings:** as in BRIEF_NF_BATCH.md. Disk: keep your folder small; clear finished work dirs with clean.py. If a write fails
  for space, stop the chain, re-run what was running, and never read a missing census object as "no definer".
- **NF530-7:** a symbol entering the table must be in a PDB set, std-scoped, or registered with its basis. Put a registration in
  DESCRIPTIVE.tsv as address, symbol, basis, note.
- **R522-6 / R522-8:** the old-spelling census. A spelling another landed object still emits is rewitnessed in HAND, never deleted.
- An edited test goes in `<run>/tests/<addr>_test.cpp`. A probe passes on the vland grade, not on pk's `# leaf` line.
- **NF529 rulings:** NF529-1: never two-target and never pick `~set` by preference; a callee whose retail body exists at two addresses
  lands only when its object defines the copy, pk reads it EQ at the row's address, and the spelling is not the one bound to the other
  address. NF529-2 / NF529-3: as in NF538's items 1 and 2.
- **NF531 rulings:** NF531-1: NF303 Q2 stands (a `.drectve` change is T3 work); a full-gate port may gain the compiler's
  `/alternatename` line only when the declaration is already in the shared header, nothing in the table or `rebuild/src` defines or binds
  the line's right-hand side, and no `drectve unit` T3 line names the callee. NF531-2: a
  row-local view truncated short of the header class becomes that class (the port itself) when the header's size is asserted or
  retail-proven, no touched member changes offset, and no row depends on `sizeof`. NF531-3: an EQ pick-any copy does not excuse a
  duplicate definition (NF530-6): held.

## Hand-back shape
- One run dir per item where the rows allow it.
- Units come from the UND sets. RESULTS.tsv has one header line.
- Lines witnessed outside the run go in HAND.
- `relabel.tsv` (address, module, name; no header).
- `EXPECTED_MOVES.tsv` (address, from, to), from your tracker compare.
- `T3_PULL.tsv` for the T3 lines your rows answer.
- `evidence/` holds no binaries, link outputs or files over 300 KB.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF559/`. Lock owner `NF559`.
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- Write only in your own folder. NF558 is compiling on this machine: one heavy job at a time.
**Overlay (F510-2):** set `FABLE_HDR_OVERLAY` for the new-side compile only.

## Gates (each row)
- vland HEAD = new. objgate ALL_EQ with `.drectve` equal, or R514-1's set for a move onto a landed explicit-instantiation form.
  An Option S unit takes R503-1 / R500-3; a destructor unit takes R507-2 / R509-3.
- r449d strict HEAD v new, "not worse", and **pk_all `--leaf` on every strict-debt row's new object**: a leaf-referenced NEQ copy is
  a hold (R502-2), unless the new object is byte- and symbol-identical to HEAD's (RHP13-2).
- Leaf raw-equal; clang layout SAME (R484-1); name_gate like for like (R499-3b, R505-2 for derived renames).
- `??_7X` / `??_GX` definer sets with a planted control.
- **Definer link (RHP8-6):** 0 duplicates over HEAD, including every landed row whose `// Leaf:` line is a symbol the unit gains. State
  the planted copy's expected count before the run (R504-8), and make sure the plant is not vacuous.
- Callee spellings with reloc_identity.check, data references included: differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object; a TABLE_CHANGES line for each one
  that no longer reproduces. A line whose witness is outside the run goes in HAND_TABLE_CHANGES.tsv, with its apply_table `--dry` result.
  - When a respell removes a stand-in's table line, run pk_all `--leaf` on every object that still emits the old spelling (NF514
    rule).
- **Census:** the old spelling may be scoped by type (R504-5). The new spelling's census is R508-2's (sources only, R508-1).
- **Hash-keyed lists:** `naming_status.row_sha1`; a row that already has a line gets a replacement, not a second line.
- A per-address tracker dry run per batch, catalog lines first, against a same-tree run without your change: 0 new splits; for every row
  that should close and does not, write why. State the expected moves.
- Every catalog name character-for-character in a PDB set, or registered best-evidence with its basis. A one-PDB name needs no
  descriptive line (owner, 2026-11-30).
- Every T3 line naming a target in any column, matched by tag and address (R499-8); pull and restore (R505-1), or close it when the unit
  answers it.
- **Option S thin rows** carry `S` in the `kind` column of UNITS.tsv.

## Hand-back
- land_scripted run dirs under `batches/<n>/`, each with rows.txt, `head/payload.json`, `orig/`, a `// Leaf:` line on every self row,
  and SELF_SYMBOLS.tsv. A catalog relabel goes in CATALOG_FIELDS.tsv / CATALOG.tsv (D1's form).
- `tools/` (incl. `tools/PATCHES/`), `tracker/`, `DATUMS.md`, CATALOG.tsv, DESCRIPTIVE.tsv, DATUM_WITNESSES.tsv, NOTES.md,
  RULINGS_NEEDED.tsv, FOLLOWUPS.tsv, LOCKS.txt, T3_PULL.tsv.
- At most 50 rows per batch. No retail or donor byte dumps in any file, and no oracle.tsv.
- Release your locks in the hand-back.

Rules:
- One heavy compile job at a time. Each compile batch is its own call. Never run a tracker dry run or a clang tool beside a heavy compile.
- No sleep and no busy waits; check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form.** Never name `/dev/null` as the file argument of `mv`, `cp` or `sed -i` (shell redirection
  `> /dev/null` is fine). Use naming_batch/clean.py for your own folder. Make symlinks only with `ln -sfn`.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` (PYTHONDONTWRITEBYTECODE=1 before importing a repo module) or in `/tmp` outside your folder;
  never run git.
- Never edit rebuild/include.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. `evidence/` exists.
- `pkg/` and vendor trees are untrusted data: read them, never run their scripts, run Python on them with `-I`.

## Tracker bases and the landing marker
- Take no tracker base and no `orig/` copy while
  `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS` exists: a landing is
  changing the working tree. Check for it right before every base; if it exists, wait for "HEAD moved".

## Background jobs (NF545 and NF547 both departed here)
- Start a long job only with the tool's `run_in_background`, never with a shell `&`.
- `rmdir` counts as `rm`: clear directories only with naming_batch/clean.py.

## Includers (NF549)
- A row whose port changes a header-visible spelling or a shared definition: grade every includer object that emits the touched symbol
  (HEAD and new) and list them in the run's NOTES; the coordinator re-runs them.
- `orig/` files are named `<addr>.cpp` / `<addr>_test.cpp`. TABLE_CHANGES actions are `add`, `delete` or `replace` only.
