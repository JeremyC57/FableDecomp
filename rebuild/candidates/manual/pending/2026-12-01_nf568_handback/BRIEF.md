# NF568 (2026-12-01): naming: the CCreatureAction_PlayAnimation ctor unit (F567-4, 26 rows) and 13 one-binder closures; no `no_time` verdicts

## RELAUNCH NOTES (2026-12-01, new coordinator session) — these override anything below that disagrees
- **HEAD** is FullDecomp 5c6c15eccf (agree_pdb 32,631; tracker re-run, unchanged). The previous scratchpad is gone; every
  `.../w22/agent<X>/` path below that is not your own folder no longer exists. Saved copies of earlier agents' hand-backs are in the repo:
  `/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-01_*` (read only).
- **Lane:** `export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh; export PYTHONDONTWRITEBYTECODE=1`. env.sh cds into the repo: write only to absolute
  paths in your own folder. Locks: `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/nflocks` via naming_batch/lock.sh.
- **Tracker base:** a fresh run at HEAD is `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/trk0/after.json` and `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/trk0/out/OPEN.tsv` (read only; full spellings are in after.json).
- **Tools:** earlier agents' private tools/ folders are lost. Use the repo's: `tools/decomp_pipeline/linux_lane/lane_tools/` (pk_all/,
  name_gate.py, recheck.py, naming_batch/ incl. agent_tools/nf491 chain scripts, land_scripted.py, apply_table.py, clean.py, lock.sh) and
  `.../coordinator/` (land_check.py, witness501s.py, objeq.sh, s_unit_check.py, defcheck.py, hdrcheck*.py). Copy into your folder's
  tools/ before editing; hand tools/ back.
- **Landing marker:** `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS`. While it exists take no base, orig/ copy, lock or compile. The coordinator is about to
  land NF566 R1 / R2 and HP36's unit u1 (rows: 00401670 00401680 00401690 00472095 004720f1 00466a75 00b806c0 0087c8b0 0087cd50 0069f4f0 008448e0 0090e090 008421c0 008492b0 00848db0 00845900 008cafa0 00a00950 00a00940 00a25040 
  and engine/CBankStateBlock.h). Those rows, that header and their relocation targets are the coordinator's until it messages "HEAD moved".
- **Disk is tight** (about 2.5 GB free for everyone). Keep work/ small, clear finished compile dirs with naming_batch/clean.py, and if a
  write fails for space, stop and report rather than retry.
- **Running beside you:** NF568 and NF569 (naming), HP37 (header round; the only agent that edits rebuild/include, in its overlay).
  Three agents compile on this machine: one heavy job at a time each.
- Reply to the coordinator only with the hand-back summary (or a blocker). Rulings questions go in RULINGS_NEEDED.tsv; if a question
  blocks all remaining work, report early with the open question at the top.

- **NF568 specifics:** NF567's census of the unit is now `/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-01_nf567_handback/evidence/census_008424f0/` (census.txt, nm_all.txt).
  NF566 / HP36 are no longer running; their saved folders are `rebuild/candidates/manual/pending/2026-12-01_{nf566,hp36}_partial/`. The closure spellings' full
  forms: `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/trk0/after.json` (the hp35land path below is gone).
- **0x008C6B20** (closure binder, targets incl. 0x0080CBF0): NF566 R2 (0x008CAFA0) references 0x0080CBF0; take this row's tracker base
  only after "HEAD moved". Work the PlayAnimation unit first as the pool says.


A naming agent alongside **NF566** (naming) and **HP36** (header round; only HP36 edits rebuild/include). You may not edit
`rebuild/include`. A row that needs a header change goes to FOLLOWUPS with the exact change it needs.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2), the clang layout check (R484-1, in NF565-1's form for class moves) included.**

**HEAD.** FullDecomp is at 260b85a24c (agree_pdb 32,631; HP35 landed, NF567 recorded). No landing is running, so you may take bases now.
- Never take a base, an `orig/` copy, a lock or a compile while the landing marker exists (last section); check before each.
- Never run git, not even read-only, and never read files under `.git/`.
- **Three agents compile on this machine (NF566, HP36, you): one heavy job at a time each.**

**Your pool:** every row gets a **probed** verdict in VERDICTS.tsv: `ported`, `held`, `header_lane` or `not_naming`, each with the
probe's evidence. `no_time` and "held: not reached" are not allowed. If you cannot reach a row, say so in NOTES and stop.

**Read first:**
- `POOL.tsv` in your folder (39 rows). Order: the PlayAnimation unit first (0x008424F0 + 25 binders), then the closure binders.
- NF567's census of the unit: `.../w22/agentNF567/evidence/census_008424f0/census.txt` (read only). It is a text grep, so 23 + 2 is a
  lower bound: re-census with llvm-nm over every landed object that references either stand-in spelling before you draft.
- **The unit:** the self respell and every binder rebind land in one run. The tracker dry run must show 0x008424F0 closing and no
  binder left on the PAV / PAVCThing spellings, or the unit is held with the census.
- **The closure binders:** POOL.tsv spellings come from OPEN.tsv, which cuts long spellings; read the full ones from `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/r29/hp35land/post_trk/trk/after.json` and reloc_bindings.tsv. each binder row is the only landed binder of a non-PDB spelling of its targets (one-binder closures from
  OPEN.tsv: split_fixable, 2 spellings, self = PDB spelling). Rebinding it to the targets' PDB selves closes each target. A rebind that
  needs a header declaration goes to `header_lane` with the exact change. Your tracker dry run must show which targets close.
- Rulings through NF567's (RN567-1..3) and HP35's (RHP35-1..4) in BRIEF_NF_BATCH.md, especially NF532-3 / NF532-4 / NF559-1,
  NF560-1 / NF561-3 (R499-2), NF561-2, RN564-2, NF565-1.
- **Every row's `// Leaf:` line must name a symbol its new object defines (llvm-nm); the lander holds a row otherwise (0x00BF7F70).**
- **Greps:** never write a grep's output into a directory the same grep searches; drop "(none)" from any `grep -F -f` list.
- **Tools:** copy NF567's `tools/` and `hptools/` (`.../w22/agentNF567/`).
- **relabel.tsv** at the top of your folder: no header row; address (8 lowercase hex), full class as module, bare method name.

**Overlap:** NF566's pool (`.../w22/agentNF566/POOL.tsv`, LOCKS.txt) and HP36's items (`.../w22/agentHP36/`) are not yours.

## The route per row
- **Retype:** the row moves its row-local model onto the class's engine header, or respells the parameter / return / qualifier, and
  takes the PDB self.
  - A row-local retype that agrees with the header is a respell (NF544-1).
  - A retype into a class the row reaches into needs that class's engine header, else the row goes to `header_lane` with the exact
    change.
- **Callee identity:** a callee bound only under a stand-in has to be respelled in the same unit (R499-2), or the row is `held`.

## Not yours
- 0x008A03F0, CWorldMap 0x004FF490, NF554's slot-named rows not in your POOL.tsv, 0x00706800 (its target's self must be fixed first).
- NF559's held rows 0x00BD27F0, 0x00BA6EF0, 0x0071DE20 (RN559-1: NF532-4 governs), 0x0057AE53, 0x009A6610, and its header_lane 0x00A6AAA0.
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
- NF567's pool. HEADER_QUEUE.tsv items. Every other address in HOLDS.tsv that your items do not name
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
- `T3_PULL.tsv` for every T3 line that names a unit row OR any relocation target of a unit row (tag, address, line, action:
  pull_and_restore or close); an empty T3_PULL needs the stated grep (HP33's was empty and missed nf293 0x008424F0).
- `evidence/` holds no binaries, link outputs or files over 300 KB.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/`. Lock owner `NF568`.
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- Write only in your own folder. NF567 is compiling on this machine: one heavy job at a time.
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
  `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS` exists: a landing is
  changing the working tree. Check for it right before every base; if it exists, wait for "HEAD moved".

## Background jobs (NF545 and NF547 both departed here)
- Start a long job only with the tool's `run_in_background`, never with a shell `&`.
- `rmdir` counts as `rm`: clear directories only with naming_batch/clean.py.

## Includers (NF549)
- A row whose port changes a header-visible spelling or a shared definition: grade every includer object that emits the touched symbol
  (HEAD and new) and list them in the run's NOTES; the coordinator re-runs them.
- `orig/` files are named `<addr>.cpp` / `<addr>_test.cpp`. TABLE_CHANGES actions are `add`, `delete` or `replace` only.
