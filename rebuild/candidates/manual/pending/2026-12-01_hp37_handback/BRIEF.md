# HP37 (2026-12-01): the header round, continued from HP36. Port the rows each header item unblocks, largest first.

You continue HP36's round. HP36 was stopped mid-work; its saved folder (text only: drafts, headers, evidence, no objects) is
`/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-01_hp36_partial/` (read only: NOTES are in BRIEF / ITEM_YIELD / evidence; copy what you need into your folder). **NF568** and **NF569** (naming)
also run. Only you edit `rebuild/include` (in your overlay `HEADERS/`, never in the repo).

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

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it.

**Method:** HP31..HP36's recipe. Headers go in `HEADERS/`, graded with `FABLE_HDR_OVERLAY` (new side only). Every header change is
add-only under a new opt-in, or a new header; a body change to an existing header needs its includers proven (RHP14-1). Pin any
static assert whose line moves (`FABLE_STATIC_ASSERT_AT`, as HP36 did in CAIStateGroup_EnemyCreatureBase.h).
**Start every header from the CURRENT repo copy** (HEAD 5c6c15eccf, or later after "HEAD moved"), never from HP36's saved full files: re-apply
HP36's hunks onto it.

## Scope, in order (stop an item whose probe fails twice)
0. **Not yours:** HP36's item 1 (unit u1: 0x00A00950 / 0x00A00940 / 0x00A25040 and engine/CBankStateBlock.h). The coordinator lands it now.
   F-HP36-1 (NAME_FIXES.tsv in HP36's folder: the three other CreateCRC callers of CalcCRC) becomes yours only after "HEAD moved" says
   u1 landed; then it is item 4b.
1. **HP36 item 2, the RHP34-3 unit (0x00909BA0, 0x009064B0, 0x00908A20, 0x00908B50 + 0x00905FD0; and 0x008BFC40 / 0x008BFCA0 /
   0x008BFD00 / 0x008BFD60):** a declaration-only CCountedPointer Reset opt-in; 0x00905FD0's self respelled in the unit if landed; every
   landed emitter of the PDB Reset spelling reads EQ there (`--addrs`); 0x009064B0's two ctor spellings get the same treatment. HP36's
   half-drafted rows are in `rows/f2/` and its evidence in `evidence/u2`, `evidence/u2f`: re-grade all of it at the current HEAD.
2. **F567-1 (+ F567-1b), rows 0x00979260 / 0x0097AAE0 (and 0x00979870 / 0x0097B660 close):** rulings RN567-1..3 and "Sort unit, required
   check" in BRIEF_NF_BATCH.md (NF567 section). HP36 drafted the CThingCompare ctor opt-in and the typed PTargetThing opt-in
   (`HEADERS/` there, `rows/fA/`); the NF567 hand-back is `rebuild/candidates/manual/pending/2026-12-01_nf567_handback/` (FOLLOWUPS.tsv F567-1 / -1b).
3. **F567-2 (0x009A6610 + 0x009A6E80; carries F559-5):** CDriveManager.h Initialise opt-in on the PATH branch (FOLLOWUPS.tsv F567-2);
   census the `??_GCDriveManager` / `??1CDriveManager` landed emitters with `--fold-eg` first (NF532-3).
4. HP36's remaining scope: 0x00932990 + 0x00933250 (F564-4, RHP35-2: probe `FABLE_RETAIL_CCHARSTRING`); F564-2 / F564-3 (CDiskFileWin32
   GetPosition, the 12 NEQ `??_GCDiskFileWin32` emitters, then 0x009CBC50 / 0x004016B0 / 0x0099ABD0; NOT 0x00401670 / 80 / 90, which the
   coordinator lands now); RHP34-4 (0x00AA5A60 / 0x00AC4FE0 / 0x00ABC8E0); F565-1..5 (0x00BABF70 with RN565-1, 0x00961790, 0x008C8F70,
   0x008CD820 / 0x008CDA30, 0x008F47E0).
5. Then HEADER_QUEUE.tsv (`open` / `queued`), largest unblock first. **Skip the NUISystem class branch (RP-9).** Not the AnyGroup unit
   (RHP35-3). Not 0x008C6B20 (NF568's closure binder).
- **Write `ITEM_YIELD.tsv`:** item, rows unblocked, ported, held, and reason.
- **Kept models:** a kept row-local class must stay character-for-character HEAD's unless the port moves that class onto its engine header
  (RHP35-2 / R522-7). **Leaf lines:** every row's `// Leaf:` must name a symbol its new object defines (llvm-nm).
- **Hand back per item** when an item is landable (a UNITS/<name>/ run dir + its HEADERS hunks), so the coordinator can land while you
  continue: send a short summary naming the unit and keep working on the next item.

## Gates the earlier HP briefs omitted (all required)
- **The clang layout gate (R484-1) on every row that swaps a row-local model for a header class** (NF556: not waivable).
- **T3:** list every T3_PORT_QUEUE line that names a unit's rows OR any relocation target of a unit's rows (tag, address, line,
  action), with pull_and_restore or close; an empty T3_PULL needs a stated grep.
- **Locks:** release every lock in the hand-back.
- **Vftables:** compare each new object's `??_7` symbols and slot relocs with HEAD's; a slot pair's table line lands only when its
  target's self already is that spelling or its respell lands in the same run.
- **Includers:** list every edited header's includer rows (`evidence/includers/<Header>.txt`); the coordinator regates naming drafts.

## Not yours
- NF568 / NF569 pools and LOCKS.txt (`/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentNF568/`, `.../agentNF569/`, read only); they keep any overlap.
- The RN561-1 sort rows (NF563-1; a later naming pool).

## Rulings in force
- Everything in BRIEF_NF_BATCH.md through NF564's and HP34's (appended at its landing): NF559-1, NF560-1 / NF561-3, NF561-2 (models a
  port introduces or renames; RHP33-2: not HEAD's unchanged row-local views), NF561-4 amended, NF562-6, NF563-2 / -3, RN564-1..3,
  RHP34-1..4, NF565-1, RN565-1 / -2, RHP35-1..4.
- R524-1, R525-1, R525-2, R527-1 / NF526-3, HP31-1, HP31-2.
- An edited test goes in `<run>/tests/<addr>_test.cpp`. A probe passes on the vland grade, not on pk's `# leaf` line.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/w22/agentHP37/`. Lock owner `HP37`.
- The slot reader is `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/witness501s.py`. Set `RV_A` to a
  work dir in your folder.
- Every grade runs under `timeout 900`; let the timeout end a hang. Start long jobs only with run_in_background, never a shell `&`.
- Never write a grep's output into a directory the same grep searches. Quote heredoc delimiters that contain backticks.
- `relabel.tsv` at the top of your folder, no header row: address (8 lowercase hex), full class as module, bare method name.
- **Hand-back shape:**
  - unit run dirs under `UNITS/`, as few as the rows allow (UNITS.tsv from the UND sets; one RESULTS header);
  - lines witnessed outside the run go in HAND;
  - `relabel.tsv` (address, module, name);
  - `EXPECTED_MOVES.tsv` from your tracker compare, not from a stated list;
  - no binaries, link outputs or files over 300 KB in `evidence/`.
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
