# HP36 (2026-12-01): the header round, continued. Port the rows each header item unblocks, largest first.

You continue HP35's round (`.../w22/agentHP35/`: read its NOTES.md, ITEM_YIELD.tsv, RULINGS_NEEDED.tsv, FOLLOWUPS / NAME_FIXES,
evidence/ and tools; copy what you need; do not edit it). **NF566** and **NF567** (naming) also run. Only you edit `rebuild/include`.

**Rules:** read `/home/user/FableDecomp/rebuild/candidates/manual/naming/briefs/RULES_DIGEST.md` (one page) and follow it.

**HEAD.** FullDecomp is at aa96289278 (agree_pdb 32,631; HP35 landed: engine/CTCCreatureOpinionOfHero.h opt-in). No landing is
running, so you may take bases now. Never take a base, an `orig/` copy, a lock or a compile (census objects included) while
`/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/LANDING_IN_PROGRESS` exists. Never run git, even read-only, and never read files under `.git/`.

**Method:** HP31..HP34's recipe. Headers go in `HEADERS/`, graded with `FABLE_HDR_OVERLAY` (new side only). Every header change is
add-only under a new opt-in, or a new header; a body change to an existing header needs its includers proven (RHP14-1). Pin any
static assert whose line moves (`FABLE_STATIC_ASSERT_AT`, as HP34 did in CDriveManager.h).

## Scope, in order (stop an item whose probe fails twice)
1. **RHP34-1 unit (0x00A00950 + 0x00A25040 + 0x00A00940):** 0x00A00950's identity and self (`?CalcCRC@CBankStateBlock@@IAEKPAXK@Z`,
   FableWin, one PDB), 0x00A25040 onto a declaration-only CalcCRC, then 0x00A00940 with HP34's CBankStateBlock.h opt-in
   (`.../w22/agentHP34/`, the landing copy pulled it).
2. **RHP34-3 unit (0x00909BA0, 0x009064B0, 0x00908A20, 0x00908B50 + 0x00905FD0):** a declaration-only CCountedPointer Reset opt-in;
   0x00905FD0's self respelled in the unit if landed; every landed emitter of the PDB Reset spelling reads EQ there (`--addrs`);
   0x009064B0's two ctor spellings get the same treatment.
3. **0x00932990 + 0x00933250 (F564-4, RHP35-2):** HP35's engine CThing form failed twice (C2011 on CCharString; then DIFFER 407 v 435, the
   `== ""` binding `??BCCharString`). Probe `FABLE_RETAIL_CCHARSTRING` (HP35's note); drafts and the CIntelligentPointer.h opt-in in
   `.../w22/agentHP35/held/`. Every kept model equal to HEAD's except the moved class.
4. **F564-2 / F564-3 (CDiskFileWin32):** GetPosition declaration-only on the retail branch (23 includers to prove), and the 12 NEQ
   `??_GCDiskFileWin32` emitters re-formed; then 0x009CBC50 with its slot lines and 0x004016B0 (`??_G`) / 0x0099ABD0 (R527-1). The three
   plain self respells 0x00401670 / 80 / 90 are NF566's.
5. **RHP34-4 (NF562-1):** the three chunk rows 0x00AA5A60 / 0x00AC4FE0 / 0x00ABC8E0 onto their engine headers; 0x00AA7690 unchanged.
6. **F565-1..5** (HEADER_QUEUE, NF565's FOLLOWUPS): 0x00BABF70 (with RN565-1: read the tabled overflow line whole and check fold_list
   first), 0x00961790, 0x008C8F70, 0x008CD820 / 0x008CDA30, 0x008F47E0.
7. Then HEADER_QUEUE.tsv (`open` / `queued`), largest unblock first. **Skip the NUISystem class branch (RP-9).** Not the AnyGroup unit
   (RHP35-3: waits on a pk_all `??_E` fold, FINDINGS_LOG 2026-12-01 B).
- **Write `ITEM_YIELD.tsv`:** item, rows unblocked, ported, held, and reason.
- **Kept models:** a kept row-local class must stay character-for-character HEAD's unless the port moves that class onto its engine header
  (RHP35-2 / R522-7). **Leaf lines:** every row's `// Leaf:` must name a symbol its new object defines (llvm-nm).

## Gates the earlier HP briefs omitted (all required)
- **The clang layout gate (R484-1) on every row that swaps a row-local model for a header class** (NF556: not waivable).
- **T3:** list every T3_PORT_QUEUE line that names a unit's rows OR any relocation target of a unit's rows (tag, address, line,
  action), with pull_and_restore or close; an empty T3_PULL needs a stated grep.
- **Locks:** release every lock in the hand-back.
- **Vftables:** compare each new object's `??_7` symbols and slot relocs with HEAD's; a slot pair's table line lands only when its
  target's self already is that spelling or its respell lands in the same run.
- **Includers:** list every edited header's includer rows (`evidence/includers/<Header>.txt`); the coordinator regates naming drafts.

## Not yours
- NF566's and NF567's pools and LOCKS.txt (`.../w22/agentNF566/`, `.../w22/agentNF567/`); they keep any overlap.
- The RN561-1 sort rows (NF563-1; a later naming pool).

## Rulings in force
- Everything in BRIEF_NF_BATCH.md through NF564's and HP34's (appended at its landing): NF559-1, NF560-1 / NF561-3, NF561-2 (models a
  port introduces or renames; RHP33-2: not HEAD's unchanged row-local views), NF561-4 amended, NF562-6, NF563-2 / -3, RN564-1..3,
  RHP34-1..4, NF565-1, RN565-1 / -2, RHP35-1..4.
- R524-1, R525-1, R525-2, R527-1 / NF526-3, HP31-1, HP31-2.
- An edited test goes in `<run>/tests/<addr>_test.cpp`. A probe passes on the vland grade, not on pk's `# leaf` line.

## Setup
- Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP36/`. Lock owner `HP36`.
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
