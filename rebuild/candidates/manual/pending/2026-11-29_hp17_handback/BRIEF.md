# HP17 (2026-11-29): the GetSubDef pilot retry, CPersistTraits<float>::TransferIn, the CDrawStatUpdates header (three items only)

HP16 landed 3 rows and three add-only HP16_DECLS opt-ins (commits 3c9d41cfb5 / 2a0dcbfe88, agree_pdb 31,902). Its hand-back is in
`rebuild/candidates/manual/pending/2026-11-29_hp16_handback/`. Rulings RHP16-1..4 are in the batch brief. **RHP15-1 is suspended:** add
no one-source descriptive lines for one-set selves (the brief says why).

This brief has three items. Write each item's result into NOTES.md as soon as it is done, and hand back after item 3 or when context is
getting short.

You are the only agent that may change `rebuild/include`. Work in a sandbox include tree in your folder (`FABLE_HDR_OVERLAY` puts a
directory ahead of rebuild/include); the coordinator lands it. **New declarations go in a new opt-in, never in one that landed rows
already define (RHP15-6).**

## Read only
- `/home/user/FableDecomp/CLAUDE.md`: the shared-header rule, byte purity, and names.
- `docs/pipeline/NAMING_QUEUE_PLAN.md`; docs/pipeline/ASM_RULES.md; docs/pipeline/GOTCHAS.md by grep only (LNK2005, pick-any, equiv_check,
  pin_asserts, r449d, land_scripted, head/payload, R503-6, row_sha1, witness501, self_symbols, pk_all, --leaf, FABLE_ROOT, /dev/null, ln -s).
- `rebuild/candidates/manual/naming/briefs/BRIEF_NF_BATCH.md`: the top section and the rulings from "NF487 (2026-11-29" to the end
  (through RHP16 and R509, and the one-set suspension note).
- **HP16's hand-back:** NOTES.md (item 3 above all), RULINGS_NEEDED.tsv, HOLDS.tsv, DEBT.tsv, evidence/ (i3: objcmp_i3.txt,
  pilot_007275c0.cpp), tools/. **HP15's** (`pending/2026-11-29_hp15_handback/`: item 2, the R502-2 family method and its stop rule). Copy what you use into your
  folder and fix the hard-coded agent paths first.
- **The R502-2 copies:** `rebuild/candidates/manual/batches/2026-11-29_research_r502_copies/` (README.md, BY_COPY.tsv, ROWS.tsv, pk/).
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP17/`, lock owner `HP17`.
**The naming agent beside you is NF510** (lock owner NF510): 0x013CAA28's binders 0x00407040 / 0x004A2D70 / 0x004A05C0, the 0x009D5EB0
ctor port, and the vorbisfile vorbis_ftoi rows (0x00C8BB20, 0x00C8BEE0, 0x00C89BE0). Stay off its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`; stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **The GetSubDef route-2 pilot, one retry (RHP16-3).**
   - Same row as HP16: 0x007275C0 (T = CTextureReplacementDef), on the retail def headers with the genuine body from
     CDefClassBase_GetSubDef.h.
   - HP16's only difference was the Entries loop bound: the header's `CArray::size()` is unsigned, where HEAD's local `size()` is
     long. Use the header's signed `GetNoEntries()` / `GetEntry(i)` accessors (FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29). The stack
     adjust that also differed must clear too.
   - **Stop rule:** if the leaf still differs, write the difference (sizes, the first differing instruction class, no bytes) and stop.
     No third spelling and no new header.
   - If it lands, the owner 0x007086F0 joins under R495-1. Then write the route for the other GetSubDef rows (0x00582944, 0x00757C90,
     0x006A2540, 0x007F1930, 0x008E7A00) and say whether 0x007498E0's stand-in GetDef copy fits the same route. Do not take them.
2. **`CPersistTraits<float>::TransferIn`: 0x00816000 and 0x00816150** (the R502-2 family in BY_COPY.tsv).
   - Each row's leaf references its own NEQ copy of
     `?TransferIn@?$CPersistTraits@M@@QAEXAAVCPersistContext@@AAVCStringParser@@PAM@Z` (retail 0x0040F7E0, 27 B v 135 B).
   - Take one of HP15's routes:
     - a declaration of a shared-header member that has a landed row;
     - make the copy's body EQ;
     - an add-only declaration in a shared header.
   - Prove the copy is EQ (or gone) with pk_all `--leaf`, then hand each row back as its own unit.
   - **Stop rule:** if the route needs a body change to a shared header, write the route and stop.
3. **The CDrawStatUpdates header (RHP16-2).**
   - Put the Ego_r member names, types and order on the retail-sized `engine/NPlayerGui_CDrawBase.h`, so the offsets fall at +0x28 /
     +0x2c by construction. Do not hand-write offsets.
   - Pin every offset to retail code (the ctor 0x0064E0A1 plus one reader), in the form of the sibling drawer headers.
   - Port the ten local-model rows (HP16 DEBT.tsv: 0x00644334, 0x006443AC, 0x0064A060, 0x00644393, 0x0064E0A1, 0x00441B90, ...) as
     CCombatSequenceDef was ported (HP13 port_csd.py). The gate is "not worse".
   - **Stop rule:** if fewer than half grade, write the sub-shapes and stop.

**Not yours:** GetEvent, 0x009A60D0's Reset, `_M_insert_overflow` (0x008B0B60), GetScriptThing's rows, 0x013B8790, 0x00437920 (unless
item 3 lands; then it may follow HP16's minimap template in a separate unit), and 0x006AFDE0's QAE -> QBE fix.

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
- Every name character-for-character in a PDB set, or a registered best guess with its basis. RHP15-1 is suspended: no one-set descriptive lines.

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
