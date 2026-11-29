# HP16 (2026-11-29): 0x00724010's BaseOnCreate, two MiniMap rows, one GetSubDef route-2 pilot (three items only)

HP15 landed-ready 6 units and its headers, which are now in the tree (commit 6e175a3cd2). The coordinator is landing HP15's units now:
stay off 0x00461D50, 0x0046C6F0, 0x006EC4F0, 0x0044C72B, 0x007E00D0, 0x008D29C0, 0x00437660, 0x00437D00, 0x004379B0, 0x00437A10,
0x00437A00 and 0x007232E0 until HEAD has them. HP15's hand-back is in `rebuild/candidates/manual/pending/2026-11-29_hp15_handback/`.
Rulings RHP15-1..6 are in the batch brief.

This brief has three items because the last three header agents each ran out of context before their last item. Write each item's result
into NOTES.md as soon as it is done, and hand back after item 3 or when context is getting short.

You are the only agent that may change `rebuild/include`. Work in a sandbox include tree in your folder (`FABLE_HDR_OVERLAY` puts a
directory ahead of rebuild/include); the coordinator lands it. **New declarations go in a new opt-in, never in one that landed rows
already define (RHP15-6).**

## Read only
- `/home/user/FableDecomp/CLAUDE.md`: the shared-header rule, byte purity, and names.
- `docs/pipeline/NAMING_QUEUE_PLAN.md`; docs/pipeline/ASM_RULES.md; docs/pipeline/GOTCHAS.md by grep only (LNK2005, pick-any, equiv_check,
  pin_asserts, r449d, land_scripted, head/payload, R503-6, row_sha1, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, ln -s).
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section and the rulings from "NF487 (2026-11-29" to the end
  (through RHP15 and R508).
- **HP15's hand-back:** NOTES.md (items 3 and 4), VERDICTS.tsv, HOLDS.tsv (the GetSubDef family line and its route 2), DEBT.tsv,
  evidence/ (i3, i4), tools/. **HP14's** (`pending/2026-11-29_hp14_handback/`: ITEM3_SUBSHAPES.tsv, SLOTS.md). Copy what you use into your
  folder and fix the hard-coded agent paths first.
- **The R502-2 copies:** `rebuild/candidates/manual/batches/2026-11-29_research_r502_copies/` (README.md, BY_COPY.tsv, ROWS.tsv, pk/).
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP16/`, lock owner `HP16`.
**The naming agent beside you is NF509** (lock owner NF509): 0x00B7F3B0 / 0x00B751F0, the 0x009D5EE0 / 0x009D8140 destructor unit, the
held letters deriving from CTCPhysicsBase, and the vorbis_ftoi rows. Stay off its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`; stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **0x00724010's `BaseOnCreate`.**
   - 0x006B0780 (`?OnCreate@CTCPhysicsBase@@UAEXXZ`) is narrowed to two spellings by HP15's 0x007232E0 unit. The last rival is 0x00724010's
     `?BaseOnCreate@CTCPhysicsStandard@@QAEXXZ`.
   - The route: under `FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS` (with `FABLE_RETAIL_CTCBASE` beside it, above the first include, RHP14-4),
     0x00724010 calls `CTCPhysicsBase::OnCreate()` qualified, so it binds the PDB self.
   - One unit with a table line. Expected: 0x006B0780 closes.
   - The T3 line nf303 for 0x006B0780 closes with it (R504-3).
2. **MiniMap: 0x00437800 and 0x00437930** (HP14's ITEM3_SUBSHAPES.tsv routes). Put any new declarations in a new opt-in.
3. **GetSubDef route 2: a one-row pilot.** HP15 held six rows whose leaf references their own NEQ same-TU GetSubDef stand-in. Route 1
   (declaration only) turned 0x00582944's leaf DIFFER. Route 2 moves the row's def models onto the retail headers, with the real body from
   CDefClassBase_GetSubDef.h.
   - Pick one row that needs no new header and has no strong duplicate at HEAD (not 0x00582944 or 0x00757C90).
   - Take it end to end; make no new header until the pilot grades.
   - **Stop rule:** if its leaf differs, write the difference (sizes, the first differing instruction class, no bytes) and stop.
   - If it lands, say whether 0x007498E0's stand-in GetDef copy (`?GetDef@CDefinitionManager@@QBE_NJPAV?$CDefPointer@VCThingNoiseDef@@@@@Z`,
     25 B v 108 B at 0x00749AC0) fits the same route.

**Not yours:** TransferIn, GetEvent, 0x009A60D0's Reset, GetScriptThing's rows, 0x013B8790.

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
- Every name character-for-character in a PDB set, or a registered best guess with its basis. A one-set name that becomes a landed self
  gets its descriptive_names line (RHP15-1).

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
