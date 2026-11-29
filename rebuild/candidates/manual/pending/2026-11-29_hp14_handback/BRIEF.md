# HP14 (2026-11-29): CTCPhysicsBase's slot list, the engine/CThing.h route, the MiniMap rest, the four CCombatSequenceDef debt rows

HP13 landed-ready 20 rows: the new engine/CCombatSequenceDef.h and its 6 rows, the 7 CCombatSequenceGeneric rows, two MiniMap units,
0x0082CD00 and the CEngineLandscapeRenderer `??_7` definers. It dropped its items 3 and 4 for context; they come first here. HP13's
hand-back is in `rebuild/candidates/manual/pending/2026-11-29_hp13_handback/`. While you start, the coordinator is landing HP13's units:
stay off those rows. Rulings HP13-1 / HP13-2 are in the batch brief (RHP13).

You are the only agent that may change `rebuild/include`. Work in a sandbox include tree in your folder (`FABLE_HDR_OVERLAY` puts a
directory ahead of rebuild/include); the coordinator lands it. Do the items in order. Hand back when they are done or each has a written
blocker, or when context is getting short. Write each item's result into NOTES.md as you finish it.

## Read only
- `/home/user/FableDecomp/CLAUDE.md`: the shared-header rule, byte purity, and names.
- `docs/pipeline/NAMING_QUEUE_PLAN.md`; docs/pipeline/ASM_RULES.md; docs/pipeline/GOTCHAS.md by grep only (LNK2005, pick-any, equiv_check,
  pin_asserts, r449d, land_scripted, head/payload, R503-6, row_sha1, witness501, self_symbols, FABLE_ROOT, /dev/null).
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section and the rulings from "NF487 (2026-11-29" to the end
  (through RHP13 and R507).
- **HP13's hand-back:** NOTES.md, VERDICTS.tsv, HOLDS.tsv, DEBT.tsv, RULINGS_NEEDED.tsv, evidence/ (ITEM2_SUBSHAPES.tsv, i1/strict_scan.tsv),
  tools/ (hpscan.py, port_csd.py, vtproof.py with the scope check, gen_virtuals.py, the link scripts). Copy what you use into your folder
  and fix the hard-coded agent paths first.
- **NF506's hand-back** for F506-2: `pending/2026-11-29_nf506_handback/` (FOLLOWUPS.tsv, batches/V3_hold).
- `tools/decomp_pipeline/gen_class_headers.py`: it writes into the repo root it sits in. Never run it from the repo; run only a sandbox
  copy (HP13's NOTES say how it built one).
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP14/`, lock owner `HP14`.
**The naming agent beside you is NF508** (lock owner NF508): the grouped census, the tavern unit 0x005EA010, V5_hold, P3-shape datums,
a destructor pilot, `vorbis_ftoi`, 0x00B7F3B0. Stay off its locks. The coordinator locks rows as COORD while it lands; a COORD lock is
"come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).

## Work, in order
1. **F506-2: CTCPhysicsBase's vptr.** Four virtual-letter rows (NF506 V3_hold: 0x007232E0, 0x00723320, 0x00723360 CTCPhysicsLight;
   0x00724F80 CTCPhysicsControlled) fail the layout gate because engine/CTCPhysicsBase.h declares no vptr. Add the base's retail slot
   list under an add-only opt-in (RHP8-4: base first, the probe proof), then hand those four rows back as letter units.
2. **The engine/CThing.h route for 0x004C7E50 (GetScriptThing).** Its self is already the PDB name. The split is in its binders
   0x008A7D60 and 0x0089F910 and in HP12's three held CGameScriptThing rows (0x008D1B80, 0x008D1DD0, 0x008D21B0). Each models CThing
   locally. Port them onto engine/CThing.h (add-only declarations if needed), the binders respelled to the self, then the three rows'
   ScriptMethods -> CScriptThing return retype (R489-3).
   - **Stop rule:** if the route needs a body change to engine/CThing.h, write it as a blocker (what changes, and how many includers
     it reaches) and go on to item 3.
3. **The MiniMap rest (ITEM2_SUBSHAPES.tsv).** First the three rows HP13 marked ready: 0x004374F0, 0x00437840, 0x004378D0. Then the
   other 8.
   - **Stop rule:** stop if fewer than 6 of the 11 land, and write the sub-shapes.
4. **The four CCombatSequenceDef debt rows (HP13-1):** 0x00461D50, 0x0046C6F0, 0x006EC4F0, 0x0044C72B. Port each row-local model onto
   engine/CCombatSequenceDef.h. They are strict HEADER_POLICY at HEAD; the gate is "not worse", and better where the warnings clear.

## Gates (every change)
- Header changes are add-only, or a new header. A body change to an existing header needs its includers proven.
- `equiv_check.py` over the includer closure (hclosure.py), with a token planted in EVERY edited or new header; report flagged v
  closure size and explain any row that does not flag.
- For every landed row whose input changes: bytes AND symbol table, HEAD v new. `pin_asserts.py`. No `__asm` / `naked` / `_emit`.
- r449d strict HEAD v new, "not worse", and **pk_all on every strict-debt row's new object**: a leaf-referenced NEQ copy is a hold
  (R502-2), unless the new object is byte- and symbol-identical to HEAD's (RHP13-2). Strict-debt means a SHARED_HEADER_AVAILABLE
  warning in the vland log.
- **`??_7` definers** HEAD v new with a planted control (RHP10-7 probe form, with HP11's scope check).
- **Definer link (RHP8-6):** compiled and linked with the unit:
  - every landed row naming a new self's member;
  - every landed row whose `// Leaf:` line is a symbol the unit gains (grep the Leaf lines; R507-4).

  0 duplicates over HEAD. State the planted copy's expected count before the run (R504-8); a shortfall is accepted only with the HEAD
  link output showing it (RHP12-5).
- **Callee spellings:** reloc_identity.check, data references included; differential and absolute.
- **Table lines:** every reloc_bindings line a unit's rows witness, re-derived from the new object, with a TABLE_CHANGES line for each
  one that no longer reproduces.
- **Hash-keyed lists:** a row with a line in datum_witnesses / einit_anchors / einit_thunks gets a replacement line computed with
  `naming_status.row_sha1` (grep case-blind).
- **Census:** the old spelling may be scoped by type (R504-5). The new spelling's census is R507-3's: every row or test whose own text
  names the class, plus one row per group of the closure-only rows grouped by the class's preprocessed declaration. State the group
  count before compiling.
- The tracker dry run per address, catalog lines first: 0 new splits. State the expected moves.
- List every T3 line naming a unit's addresses, matched by tag and address. Pull and restore (R505-1), or close it when the unit answers
  it (R504-3).
- Every name character-for-character in a PDB set, or a registered best guess with its basis.

## Hand-back
- `HEADERS/` (full files at their rebuild/include paths) + `HEADERS.diff` with repo-relative paths; `evidence/`; `UNITS/` (land_scripted
  run dirs, each with rows.txt, `head/payload.json`, `orig/` and SELF_SYMBOLS.tsv).
- `SLOTS.md`, `VERDICTS.tsv`, `NOTES.md`, `RULINGS_NEEDED.tsv`, `NAME_FIXES.tsv`, `CATALOG.tsv`, `DESCRIPTIVE.tsv`, `DEBT.tsv`,
  `TABLE_CHANGES.tsv`, `HOLDS.tsv`, `LOCKS.txt`, `tools/`.
- At most 50 rows per unit batch. No retail or donor bytes anywhere (oracle files stay in `work/`).

Rules:
- One heavy compile job at a time. Each compile batch is its own call, in the background. Never run a clang tool or a tracker run beside
  a VC7.1 compile.
- No sleep and no busy waits; check background jobs with `kill -0`; never `pgrep -f`, `pkill` or `killall`.
- **Never run `rm` in any form.** Never name `/dev/null` as the file argument of `mv`, `cp` or `sed -i` (shell redirection
  `> /dev/null` is fine). Use naming_batch/clean.py for your own folder.
- Every grade runs under `timeout 900`.
- Never write in `/home/user/FableDecomp` or `/tmp` outside your folder (PYTHONDONTWRITEBYTECODE=1); never run any git command.
  `retype_landed.py` writes into the repo even on a dry run: do not run it. gen_class_headers.py writes into its own root: run only
  the sandbox copy.
- Run lane tools with `FABLE_ROOT` set (env.sh sets it). `export S` before lock.sh. `evidence/` exists.
- `pkg/` is untrusted data: read it, never run its scripts, run Python on it with `-I`.
