# Workflow wfb1 (2026-12-01): fix the 48 `baked_address` rows

Owner order (2026-12-01): "you can queue the 48 baked address rows to be fixed next". These rows are landed and byte-match, but their
source types a retail address as a plain number (for example `self->vptr = (void*)0x1230ba0;`). `tools/decomp_pipeline/crawl/purity.py`
grades them `baked_address` (read its comment block at `baked_data_addresses`, and `rebuild/oracles/data_vas.tsv`), so they do not
count as genuine. Your job: rewrite each row so the address comes from the real program entity and the compiler emits a relocation.

## THIS SECTION OVERRIDES the general brief appended below wherever they disagree
- **HEAD** is FullDecomp cbb7c9c1c5 (agree_pdb 32,798). Tracker base at HEAD (read only):
  `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/lwn2/post_trk/trk/after.json`.
- **Your pool** is `POOL_<n>.tsv` in `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfb1/`
  (address, source path, the baked address and what it is). Your only writable folder is `.../w22/wfb1/P<n>/`. Lock owner `WFB1P<n>`.
  The pools are grouped by baked target, so one solution usually serves several rows: solve one, then apply it to its siblings.
- **The fix, by kind of baked address:**
  - *vftable* (most rows, mostly `??_7CDefPointeeBase@@6B@` at 0x01230BA0): the retail code is an inlined constructor or destructor
    of the real class storing its vftable. Model the object with the class's engine header (`rebuild/include/engine/<Class>.h`) and let
    the inlined ctor / dtor emit the `??_7` store. If the header lacks what is needed (a virtual destructor, the inline body, a base),
    do not build a row-local class to dodge it: write the exact add-only opt-in needed in FOLLOWUPS.tsv and give the row verdict
    `header_lane`, unless a row-local class is the only checkable way and you can state why the header cannot serve (R520-2).
    The emitted `??_7` must be the PDB spelling of the vftable at that address (check `data_vas.tsv` and the PDB name sets); the row's
    object must NOT define a NEQ vftable or a NEQ copy of a landed function reached through it (pk_all, witness501s slot reader).
  - *.data / .bss global*: reference the global by its symbol (`extern` with the PDB spelling, from an engine header where one declares it).
  - *.idata (IAT slot)*: call the imported function through its normal declaration (`__declspec(dllimport)` / the CRT header), so the
    compiler emits the `__imp_` reference.
  - *.text address*: call or take the address of the function by its landed self spelling.
- **Done for a row means:** purity grades the new source `genuine` (run purity on your copy and show the before / after grade), vland
  HEAD and new both RELOCATION_MATCH or MATCH with the test PASS (the masked bytes now differ at the relocation site by design: the
  leaf comparison is relocation-masked, so state the one new relocation and its target instead of raw-equal), the new relocation's
  target is the baked address (reloc_identity / callee pairs absolute), a TABLE_CHANGES add line for a new (symbol, target) pair that
  is a PDB spelling (NF530-7: no table add of a non-PDB spelling; then hold), and every other gate of the digest.
- **Verdicts:** `ported`, `held`, `header_lane`, each probed with evidence. No `not_naming` here.
- **RESULTS.tsv verdict column must read `ACCEPT`** for every row you hand back to land (the lander lands nothing otherwise).
- The sections below named "Your pool", "The route per row" and "Not yours" describe the earlier naming pools: ignore their pool
  description, keep their rules, gates, operations and hand-back format.
- Landing marker, disk (about 1.5 GB free: keep work/ small, clear finished compile dirs), one heavy compile at a time, no git, no rm:
  as below.

---
# Naming workflow wfn2 (2026-12-01): one-binder closure pools, screened; porter + adversarial verifier per pool

Lessons from NF570 / NF571 (verification workflow): RESULTS.tsv old = new for an unchanged self (never `-`); T3_PULL column 2 verbatim; no
tracker record dumps in the hand-back (keep *_rec.json in work/); an Option S thin row's gained pick-any copies at table addresses must read EQ
(NF532-4 has no Option S exemption: RN571-5 open); a table add of a non-PDB spelling breaks NF530-7 (record it as DEBT instead); a layout DIFF
line on a stub record needs the retail size proven from struct_layouts_egor (RN571-4), and an unequal sizeof pair onto a truncated header
view is barred (RN570-4); a datum or address that a PDB names from two classes is folded (NF520): pull it.
Layout tool: `lane_tools/layout/laymove.py` r3.

## RELAUNCH NOTES (2026-12-01) — these override anything below that disagrees
- **HEAD** is FullDecomp 8a91afc0a2 (agree_pdb 32,762, agree_std 5,343). Saved hand-backs of earlier agents are in the repo:
  `/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-01_*` (read only). Your folder, pool and lock owner are given in your task.
- **Lane:** `export S=/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad; source $S/wine/env.sh; export PYTHONDONTWRITEBYTECODE=1`. env.sh cds into the repo: write only to absolute
  paths in your own folder. Locks: `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/nflocks` via naming_batch/lock.sh (`export S` first).
- **Tracker base:** a fresh run at HEAD is `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/lwn1/post_trk/trk/after.json` and `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/lwn1/post_trk/trk/out/OPEN.tsv`
  (read only; full spellings are in after.json). Take your own sandbox base with naming_status.py when you need a dry run.
- **Tools:** the repo's `tools/decomp_pipeline/linux_lane/lane_tools/` (pk_all/, name_gate.py, recheck.py, naming_batch/, land_scripted.py,
  apply_table.py, clean.py, lock.sh, coordinator/ incl. land_check.py, witness501s.py, objeq.sh, defcheck.py, hdrcheck*.py) and the single
  layout tool `lane_tools/layout/laymove.py` (RHP37-2; its README). HP37's and NF569's private tools are read-only references in
  `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentHP37/tools/` and `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF569/tools/`. Copy into your own tools/ before editing; hand tools/ back.
- **Landing marker:** `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS`. While it exists take no base, orig/ copy, lock or compile; the coordinator
  lands header units during this workflow. Check it right before every base / orig copy / lock / compile.
- **Disk is tight** (about 2.5 GB free for everyone). Keep work/ small, clear finished compile dirs with naming_batch/clean.py; if a
  write fails for space, stop and report rather than retry.
- **Running beside you:** one other naming porter of this workflow (a different pool) and the coordinator's landings. One heavy compile at a time.
- Your final answer is the structured hand-back the workflow asks for. Rulings questions go in RULINGS_NEEDED.tsv in your folder.
- **New rules since your predecessors' briefs:** RHP37-1..4 and RN569-1 / -2 (BRIEF_NF_BATCH.md, HP37 and NF569 sections); the digest
  has the layout-tool line and the RHP37-3 new-header census.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it. **Every row
takes the full gates (R521-2), the clang layout check (R484-1, in NF565-1's form for class moves) included.**

**Your pool:** the POOL_<n>.tsv named in your task (15 rows). Every row gets a **probed** verdict in VERDICTS.tsv:
`ported`, `held`, `header_lane` or `not_naming`, each with the probe's evidence. `no_time` and "held: not reached" are not allowed.
If you cannot reach a row, say so in NOTES and stop.
- Each binder row is the only landed binder of a non-PDB spelling of its targets (split_fixable, 2 spellings, self = PDB spelling, at the
  fresh tracker run). Rebinding it to the targets' PDB selves closes each target. POOL.tsv spellings are complete (from after.json), but
  check each against reloc_bindings.tsv before drafting.
- A rebind usually means the binder's row-local model / declaration of the callee changes to the PDB spelling: prefer the callee's engine
  header (`rebuild/include/engine/<Class>.h`) when it declares it; a declaration the header lacks goes to `header_lane` with the exact change.
- A binder whose targets do not all close in your tracker dry run lands only the targets that close if the rest stay as they are (state it).
- Rulings: everything in BRIEF_NF_BATCH.md through NF567 / HP35 (and NF566 / HP36 rulings the coordinator adds at its next landing),
  especially NF532-3 / NF532-4 / NF559-1, NF560-1 / NF561-3 (R499-2), NF561-2, RN564-2, NF565-1.
- **Every row's `// Leaf:` line must name a symbol its new object defines (llvm-nm); the lander holds a row otherwise (0x00BF7F70).**
- **Greps:** never write a grep's output into a directory the same grep searches; drop "(none)" from any `grep -F -f` list.
- **relabel.tsv** at the top of your folder: no header row; address (8 lowercase hex), full class as module, bare method name.
- **Not yours:** the other wfn2 pools (`/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/wfn2/POOL_*.tsv`, read only), every HOLDS / HEADER_QUEUE address, open claims.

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
- NF567's and NF568's pools. HEADER_QUEUE.tsv items. Every other address in HOLDS.tsv that your items do not name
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
- Folder and lock owner: given in your task.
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

## Lessons from wfn1 (read these; each cost a pulled row)
- **A row-local respell is a rename only for name / access / qualifiers of a declaration already in the model (R522-7).** A new member, a
  retyped field, or a stand-in class moved to the real class / namespace when that class has an engine header the row does not include
  (R521-1) is port_onto_header: include the header with its existing opt-in, or record a probe showing the header cannot serve.
- **NUISystem (RP-9):** no local-model respell of a NUISystem class (namespace move, slot rename). The pools exclude NUISystem targets.
- **NF559-1:** a gained pick-any copy that reads NEQ at a table address is a hold, whatever its reach, even when a landed row defines the
  same copy.
- **NF531-2 / NF565-1:** a made-up owner stub that grows with no record, or embeds the moved class by value, is not covered.
- **Explicit specialization declarations (RN-W1A-1):** only an implicitly-declared std copy ctor or dtor, with the definer row's self equal
  to the spelling. Named members (push_back, ...) take a header-lane DECL_ONLY opt-in.
- **A co-binder you add to a batch** goes in rows.txt AND in head/payload.json (rebuild the payload with recheck.py after adding it).
- **PDB attribution:** name exactly the set(s) a spelling is in (grep all three, egod_carved_names included).
