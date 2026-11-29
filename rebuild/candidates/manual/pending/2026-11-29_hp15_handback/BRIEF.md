# HP15 (2026-11-29): the four CCombatSequenceDef rows, the R502-2 copies by shared stub, the MiniMap rest, 0x007232E0's direct call

HP14 added `FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS` to engine/CTCPhysicsBase.h (commit 4d9a92e37c) and landed-ready four CTCPhysics letter
units and a 4-row MiniMap unit, which are landed at 9bec17883b (agree_pdb 31,891). HP14's hand-back is in
`rebuild/candidates/manual/pending/2026-11-29_hp14_handback/`. Rulings RHP14-1..5 are in the batch brief.

You are the only agent that may change `rebuild/include`. Work in a sandbox include tree in your folder (`FABLE_HDR_OVERLAY` puts a
directory ahead of rebuild/include); the coordinator lands it. Do the items in order. Hand back when they are done or each has a written
blocker, or when context is getting short. Write each item's result into NOTES.md as you finish it: two earlier agents ran out of
context before their last items.

## Read only
- `/home/user/FableDecomp/CLAUDE.md`: the shared-header rule, byte purity, and names.
- `docs/pipeline/NAMING_QUEUE_PLAN.md`; docs/pipeline/ASM_RULES.md; docs/pipeline/GOTCHAS.md by grep only (LNK2005, pick-any, equiv_check,
  pin_asserts, r449d, land_scripted, head/payload, R503-6, row_sha1, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, ln -s).
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section and the rulings from "NF487 (2026-11-29" to the end
  (through RHP14 and R507).
- **HP14's hand-back:** NOTES.md, VERDICTS.tsv, HOLDS.tsv, DEBT.tsv, SLOTS.md, evidence/ (ITEM3_SUBSHAPES.tsv, i2/collisions.txt),
  tools/. **HP13's:** `pending/2026-11-29_hp13_handback/` (port_csd.py, hpscan.py, evidence/i1/strict_scan.tsv). Copy what you use into
  your folder and fix the hard-coded agent paths first.
- **The R502-2 copies:** `rebuild/candidates/manual/batches/2026-11-29_research_r502_copies/` (README.md, BY_COPY.tsv, ROWS.tsv, pk/).
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP15/`, lock owner `HP15`.
**The naming agent beside you is NF508** (lock owner NF508): the grouped census, the tavern unit 0x005EA010 and its callers, V5_hold,
P3-shape datums, a destructor pilot, `vorbis_ftoi`, 0x00B7F3B0. Stay off its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn` (never plain `ln -s` into a path that may already be a link). After building a root,
run `find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head` and stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Always run pk_all with `--leaf=<the row's Leaf>`** and check that the TSV's `# leaf` line names the row's self. Without it pk_all grades
the object's largest function.

## Work, in order
1. **The four CCombatSequenceDef rows (RHP13-1):** 0x00461D50, 0x0046C6F0, 0x006EC4F0, 0x0044C72B. Each models CCombatSequenceDef locally
   and is strict HEADER_POLICY at HEAD. Port each row-local model onto engine/CCombatSequenceDef.h (HP13's port_csd.py). The gate is "not
   worse", and better where the warnings clear. This item has been dropped twice: do it first.
2. **The R502-2 copies, by shared stub.** 16 held rows plus 0x008A7D60 have a NEQ copy that their leaf references. BY_COPY.tsv groups them
   by copy symbol; group further by stub family (the GetSubDef instantiations are 6 rows, GetEvent 2, IS_THING_ALIVE 2,
   `CPersistTraits<float>::TransferIn` 2). Take the family with the most rows first.
   - The route for each family is one of:
     - make the local stub a declaration of a shared-header member that has a landed row;
     - make the copy's body EQ;
     - put the declaration in a shared header, add-only.
   - Prove the copy is EQ (or gone) with pk_all `--leaf`, then hand each held row back as its own unit (its new source is in its
     batch's rows/, listed in the README).
   - **Stop rule:** stop after two families, or when a family's route needs a body change to a shared header; write the route.
3. **The MiniMap rest (HP14 ITEM3_SUBSHAPES.tsv):** first 0x00437660 and 0x00437D00 (each needs only a CPlayerGui self declaration), then
   the other five. **Stop rule:** stop if fewer than 4 of the 7 land, and write the sub-shapes.
4. **0x007232E0's direct call (HP14's follow-up):** with the opt-in, 0x007232E0 can call `CTCPhysicsBase::OnCreate()` directly and bind
   the PDB self at 0x006B0780. One unit with a table replace line.

**Not yours:** GetScriptThing's other rows (0x0089F910 and HP12's three) until the component-map collision has a one-row pilot, and
0x013B8790 (CPlayerGui's 19 binders).

## Gates (every change)
- Header changes are add-only, or a new header. A body change to an existing header needs its includers proven (RHP14-1).
- `equiv_check.py` over the includer closure (hclosure.py), with a token planted in EVERY edited or new header; report flagged v
  closure size and explain every row that does not flag (a row that reaches the header only through its test flags through the test).
- For every landed row whose input changes: bytes AND symbol table, HEAD v new. `pin_asserts.py`. No `__asm` / `naked` / `_emit`.
- r449d strict HEAD v new, "not worse", and **pk_all `--leaf` on every strict-debt row's new object**: a leaf-referenced NEQ copy is a
  hold (R502-2), unless the new object is byte- and symbol-identical to HEAD's (RHP13-2).
- **`??_7` definers** HEAD v new with a planted control (RHP10-7 probe form, with HP11's scope check).
- **Definer link (RHP8-6):** compiled and linked with the unit:
  - every landed row naming a new self's member;
  - every landed row whose `// Leaf:` line is a symbol the unit gains.

  0 duplicates over HEAD. State the planted copy's expected count before the run (R504-8); a shortfall is accepted only with the HEAD
  link output showing it (RHP12-5).
- **Callee spellings:** reloc_identity.check, data references included; differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object, with a TABLE_CHANGES line for each
  one that no longer reproduces.
- **Hash-keyed lists:** a row with a line in datum_witnesses / einit_anchors / einit_thunks gets a replacement line computed with
  `naming_status.row_sha1` (grep case-blind).
- **Census:** the old spelling may be scoped by type (R504-5). The new spelling's census is R507-3's, or RHP14-5's when no header inline
  body names the members (grep).
- The tracker dry run per address, catalog lines first: 0 new splits. State the expected moves.
- List every T3 line naming a unit's addresses in any column, matched by tag and address. Pull and restore (R505-1), or close it when the
  unit answers it (R504-3).
- Every name character-for-character in a PDB set, or a registered best guess with its basis.

## Hand-back
- `HEADERS/` (full files at their rebuild/include paths) + `HEADERS.diff` with repo-relative paths; `evidence/`; `UNITS/` (land_scripted
  run dirs, each with rows.txt, `head/payload.json`, `orig/`, SELF_SYMBOLS.tsv and its own TABLE_CHANGES.tsv).
- `SLOTS.md`, `VERDICTS.tsv`, `NOTES.md`, `RULINGS_NEEDED.tsv`, `NAME_FIXES.tsv`, `CATALOG.tsv`, `DESCRIPTIVE.tsv`, `DEBT.tsv`,
  `HOLDS.tsv`, `T3_CLOSED.tsv`, `LOCKS.txt`, `tools/`.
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
