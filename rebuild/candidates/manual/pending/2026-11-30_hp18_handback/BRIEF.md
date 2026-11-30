# HP18 (2026-11-29): the TransferIn port onto the shared headers, the GetSubDef family rest, the CDrawStatUpdates rest (three items only)

HP17 landed the GetSubDef<CTextureReplacementDef> pilot (0x007275C0 + owner 0x007086F0) and CDrawStatUpdates on its new header
(engine/NPlayerGui_CDrawStatUpdates.h; 3 rows), agree_pdb 31,903. Its two TransferIn units are held (RHP17-2). Its hand-back is in
`rebuild/candidates/manual/pending/2026-11-29_hp17_handback/`. Rulings RHP17-1..3 are in the batch brief. **RHP15-1 is suspended:** add no
one-source descriptive lines for one-set selves.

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
  (through RHP17 and R510, and the one-set suspension note).
- **HP17's hand-back:** `rebuild/candidates/manual/pending/2026-11-29_hp17_handback/` (NOTES.md: all items; UNITS/hp17_r502_0081*: the
  held TransferIn units, your item 1 fallback; HOLDS.tsv; DEBT.tsv: the CDrawStatUpdates sub-shapes; RULINGS_NEEDED.tsv; evidence/;
  tools/). The landing READMEs `batches/2026-11-29_landing_hp17_{getsubdef,dsu3}/README.md`. Copy what you use into your folder and fix
  the hard-coded agent paths first.
- **The R502-2 copies:** `rebuild/candidates/manual/batches/2026-11-29_research_r502_copies/` (README.md, BY_COPY.tsv, ROWS.tsv, pk/).
- **Debt:** `rebuild/candidates/manual/naming/DEBT_BY_CLASS.tsv`. **Holds:** `rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv`.
- **RTTI:** `rebuild/manifest/rtti-vtables-full.tsv`. **Layouts:** `ghidra_out/struct_layouts_egor.tsv`.

Folder: `/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentHP18/`, lock owner `HP18`.
**The naming agent beside you is NF511** (lock owner NF511): 0x0049E740, one destructor class from PRESCREEN_DTOR.tsv, and the lsp.c
vorbis_ftoi rows (0x00CA4570, 0x00CA3B10, 0x00CA3E50, 0x00CA3EA0, 0x00CA3F00). Stay off its locks. A COORD lock is "come back later", not a hold.

**Locks:** lock only the rows you edit. A compile-only census, link set or pk read needs no lock. List your locks in LOCKS.txt.

**Sandbox roots:** make every symlink with `ln -sfn`. After building a root, run
`find /home/user/FableDecomp -maxdepth 3 -newer $A/BRIEF.md -not -path '*/.git/*' | head`; stop if it lists anything of yours.

**A row's self comes from its `// Leaf:` line or the tracker's rec dump, never from `rebuild/oracles/self_symbols.tsv` alone** (R507-4).
**Run pk_all with `--leaf=<the row's Leaf>` every time**, and check that the TSV's `# leaf` line names the row's self (R508-5).

## Work, in order
1. **TransferIn<float> on the shared headers (RHP17-2), with its owner.**
   - The rows are 0x00816000 and 0x00816150, and the owner is 0x0040F7E0. HP17 made each row's same-TU `CPersistTraits<float>::TransferIn`
     copy EQ, but on row-local CPersistContext / CSymbolMap models. Port that body onto `engine/CPersistContext.h` and
     `engine/CSymbolMap.h`.
   - The coordinator's grep: the headers already have `PeekPSymbolMap()` (CPersistContext.h), `PersistError` (CPersistContext.h) and
     `FindSymbol` 0x009E5170 (CSymbolMap.h, under FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL). Use those opt-ins. Anything missing is a new opt-in.
     The comments disagree on PersistError's address (0x009BAA90 in the owner, 0x009BAB40 / 0x009BAA70 in the header): settle it with two
     sources before any declaration relies on it.
   - The owner joins in the same item. Its self `?TransferIn@?$CPersistTraits@M@@QBEXAAVCPersistContext@@AAVCStringParser@@PAM@Z` is a
     stand-in. The PDB spelling is `...QAEXAAVCPersistContext@@AAVCStringParser@@AAM@Z` (both sets; 0x0040F7B0 already binds it;
     HP17 NAME_FIXES.tsv). Do the respell with its census, and make the rows' copies pick-any under the PDB name (R495-1).
   - Rerun the old-spelling letter census and the `??_7` definer link for 0x00816000 / 0x00816150 at your HEAD: their letter change
     dates from NF505 / NF506.
   - **Stop rule:** after two spellings, write the difference (sizes, the first differing instruction class, no bytes) and stop. HP17's
     units are the fallback.
2. **The GetSubDef family rest, by HP17's route:** 0x00582944, 0x00757C90, 0x006A2540, 0x007F1930, 0x008E7A00, then 0x007498E0's GetDef
   copy. HP17's NOTES has the route for each row.
   - One unit per row and its owner.
   - **Stop rule:** stop after two rows whose leaf differs, and write each difference.
3. **The CDrawStatUpdates rest** (HP17 DEBT.tsv sub-shapes): the 11 local-model rows, then 0x00437920.
   - 0x00437920 is `?AddRenownChange@CPlayerGui@@QAEXJ@Z` by donor order. Use HP16's minimap template, with its catalog relabel.
   - Also take 0x0064DD4D's slot that still says `EmptyVirtual_00442760`. It is `?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ`
     (RHP16-1).
   - Then a count only, with no change: in a scratch copy, teach r449d to map `NPlayerGui_<Class>.h` and count the landed rows it would
     newly flag (RHP17-3).
   - **Stop rule:** if fewer than half grade, write the sub-shapes and stop.

**Not yours:** GetEvent, 0x009A60D0's Reset, `_M_insert_overflow` (0x008B0B60), GetScriptThing's rows, 0x013B8790, 0x006AFDE0's QBE fix,
and NF511's rows.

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
