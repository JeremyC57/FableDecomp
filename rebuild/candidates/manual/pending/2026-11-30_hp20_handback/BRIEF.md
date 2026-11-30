# HP20 (2026-11-30): the 11 sibling drawers' DeleteData copies, the first two drawers on their headers, 0x0056FAD7's LowerBound copy (three items only)

HP19 landed 0x00686240's TransferIn copy, the 0x0057D8BE binder (0x00437920 closes) and the CDrawStatUpdates destructor pair
0x00441B90 / 0x00442CC0. agree_pdb 31,909. It held 0x0043B570: on CDrawBase's retail branch (`_IMPLICIT_DTOR` + `_HANDLES`) 11 sibling
drawers' DeleteData copies flip EQ -> NEQ, because their one-line local models carry only `_body` pads. Rulings RHP19-1..3 are in the
batch brief.

**The owner ruled on one-PDB names (2026-11-30): "One pdb, use the name but note that it is one".** A self whose spelling is in one PDB
set needs no descriptive line. Expect agree_pdb; the tracker notes the set count itself.

This brief has three items. Write each item's result into NOTES.md as soon as it is done, and hand back after item 3 or when context is
getting short.

You are the only agent that may change `rebuild/include`. Work in a sandbox include tree in your folder (`FABLE_HDR_OVERLAY` puts a
directory ahead of rebuild/include, and is set for the new-side compile only); the coordinator lands it. **New declarations go in a new
opt-in, never in one that landed rows already define (RHP15-6).** env.sh `cd`s into the repo: write only to absolute paths under your
folder.

## Read only
- `/home/user/FableDecomp/CLAUDE.md`: the shared-header rule, byte purity, and names.
- `docs/pipeline/NAMING_QUEUE_PLAN.md`; docs/pipeline/ASM_RULES.md; docs/pipeline/GOTCHAS.md by grep only (LNK2005, pick-any, equiv_check,
  pin_asserts, r449d, land_scripted, head/payload, R503-6, row_sha1, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, ln -s).
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section and the rulings from "NF487 (2026-11-29" to the end
  (through RHP19 and R512, and the owner's one-PDB ruling).
- **HP19's hand-back:** `rebuild/candidates/manual/pending/2026-11-30_hp19_handback/` (NOTES.md: item 3 above all, the 11-drawer
  flip list; UNITS/hp19_dsu_dtor and hp19_renown_binder: the forms for items 2 and 3; rows/i3/0043b570.cpp: the held try; HOLDS.tsv;
  DEBT.tsv; evidence/; tools/). The landing READMEs are `batches/2026-11-30_landing_hp19_*/README.md`. Copy what you use into your
  folder and fix the hard-coded agent paths first.
- **The R502-2 copies:** `rebuild/candidates/manual/batches/2026-11-29_research_r502_copies/` (README.md, BY_COPY.tsv, ROWS.tsv, pk/).
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP20/`, lock owner `HP20`.
**The naming agent beside you is NF513** (lock owner NF513): a compile-only CCreatureAction census, a pk count on 68 NPlayerGui rows, and
0x006AFDE0 GetAirResistance with its binders 0x008E5670 / 0x00724010. Stay off its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`; stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The 11-drawer table, DRAWERS.tsv (a table only).** For each drawer HP19 lists (2DText, AbilityButtons, GuildSeal, Health,
   MeleeActionButtonEffects, MiniMap, Perceivers, QuestInfo, QuickAccessIcons, SpiritTargetingCursor, Stamina), write:
   - its `??1`, `??_G` and ctor rows (landed selves);
   - its header and whether that header carries the real members. Check HP19's "no header" claims: `engine/CDrawMiniMap.h` exists.
   - which landed rows model it locally, and their DeleteData copy status on the retail CDrawBase branch.

   Also identify 0x00443080 by the destructor its leaf calls. It moved standin -> agree_unverified only as a side effect of HP19's unit.
   End with the drawers sorted by fewest blockers.
2. **The first two drawers that have headers with real members, in hp19_dsu_dtor's form.**
   - Port each drawer's local-model rows onto its header and the retail CDrawBase branch.
   - **Added gate:** in a scratch copy of 0x0043B570 on the retail CDrawBase branch, that drawer's `DeleteData<Drawer>` copy must read EQ.
   - **Stop rule:** if a drawer's port needs a body change to a shared header, write the route and go to the next drawer. Stop after
     two drawers.
3. **0x0056FAD7 by the PASS26 LowerBound route.** HP19's 0x0057D8BE fix (`FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26`,
   CVectorMap.h above the row's size pragmas) made the same leaf-referenced LowerBound copy EQ.
   - Apply it to 0x0056FAD7 (research HOLDS line 27) as its own unit.
   - **Stop rule:** after two spellings, write the difference (sizes, the first differing instruction class, no bytes) and stop.

**Not yours:** 0x0043B570 itself (it lands after the 11 drawers), the GetSubDef family, the CCreatureAction family (NF513's census
first), CENSUS_DTOR.tsv, GetEvent, 0x009A60D0's Reset, `_M_insert_overflow`, GetScriptThing's rows, 0x013B8790, 0x004437C0's
`@OnDie@4` self (naming lane), the r449d NPlayerGui mapping, and NF513's rows.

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
