# HP19 (2026-11-30): 0x00686240's TransferIn copy, the 0x0057D8BE LowerBound copy and binder unit, 0x0043B570 with the implicit-destructor rows (three items only)

HP18 landed CPersistTraits<float>::TransferIn on the shared headers (owner 0x0040F7E0 plus 0x00816000 / 0x00816150), 0x00439070 /
0x0064DD4D on the CDrawStatUpdates header, and 0x00437920 AddRenownChange as a narrowing. agree_pdb 31,906. Rulings RHP18-1..5 are in
the batch brief. **RHP15-1 is suspended:** add no one-source descriptive lines for one-set selves.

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
  (through RHP18 and R511, and the one-set suspension note).
- **HP18's hand-back:** `rebuild/candidates/manual/pending/2026-11-30_hp18_handback/` (NOTES.md: all items; UNITS/hp18_transferin:
  the form for item 1; UNITS/hp18_renown_binder: the packaged binder unit for item 2; HOLDS.tsv; DEBT.tsv; RULINGS_NEEDED.tsv;
  evidence/; tools/). The landing READMEs are `batches/2026-11-30_landing_hp18_{transferin,dsu,renown}/README.md`. Copy what you use
  into your folder and fix the hard-coded agent paths first.
- **The R502-2 copies:** `rebuild/candidates/manual/batches/2026-11-29_research_r502_copies/` (README.md, BY_COPY.tsv, ROWS.tsv, pk/).
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP19/`, lock owner `HP19`.
**The naming agent beside you is NF512** (lock owner NF512): 0x0049E740, 0x00CA3EF0 and the lsp.c unit rows, and a table-only read of
0x00693EF0. Stay off its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`; stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **0x00686240's TransferIn<float> copy (RHP18-1).**
   - Its object defines the PDB `?TransferIn@?$CPersistTraits@M@@QAEXAAVCPersistContext@@AAVCStringParser@@AAM@Z` strong and NEQ: it
     calls the stand-ins `PeekNextItemType` (returning long) and `Lookup(name, long*)`, and it differs in register choice.
     It is the one definer-link duplicate left after hp18_transferin.
   - Put that copy on the shared headers, as hp18_transferin did, so it is pick-any and EQ. Then the T3 line nf420 (keyed 0x00686240)
     closes.
   - **Stop rule:** after two spellings, write the difference (sizes, the first differing instruction class, no bytes) and stop.
2. **0x0057D8BE's LowerBound copy, then its binder unit (RHP18-4).**
   - The row's object keeps a leaf-referenced NEQ copy of `?LowerBound@?$CVectorMap@W4ETCInterfaceType@@...` (64 v 60 B at 0x0040F020),
     the same at HEAD.
   - Make that copy EQ, on the shared CVectorMap header if one exists (find it), else in the row's model. Prove it with pk_all `--leaf`.
   - Then hand back HP18's packaged hp18_renown_binder unit, rebuilt on the fixed row. It closes 0x00437920 to agree_pdb.
   - **Stop rule:** as in item 1.
3. **0x0043B570 with the implicit-destructor rows 0x00441B90 / 0x00442CC0 (HP18 HOLDS, HP17 DEBT sub-shapes).**
   - On engine/NPlayerGui_CDrawStatUpdates.h, the implicit `~CDrawStatUpdates` inlines into `DeleteData<CDrawStatUpdates>`, which
     becomes NEQ (41 v retail 23 B at 0x004437C0).
   - Find the header spelling that keeps retail's out-of-line call; a user-declared destructor stores the vftable, so it is not that.
     Then port the three rows together.
   - **Stop rule:** if no header spelling makes DeleteData EQ after two tries, write the difference and stop.

**Not yours:** the GetSubDef family (CCreatureDef needs its census at 0 NEQ first, RHP18-3; 0x006A2540, 0x007F1930, 0x008E7A00,
0x007498E0), CENSUS_DTOR.tsv, GetEvent, 0x009A60D0's Reset, `_M_insert_overflow` (0x008B0B60), GetScriptThing's rows, 0x013B8790,
0x006AFDE0's QBE fix, the r449d NPlayerGui mapping, and NF512's rows.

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
