# FableDecomp: Codex hand-off pass 33 (2026-12-12): everything that is still not landed

## What this is
Pass 32 (2026-12-10) gave you the whole remainder: 216 rows. You returned 210 byte-matching texts. The coordinator regated every row on the
repo's own tools and has landed 104 of them so far (batches `rebuild/candidates/manual/batches/2026-12-1[12]_landing_c32*`). This pass is
**everything else**, 128 rows in `ROWS.tsv`:

| set | rows | what it is |
|---|---|---|
| `C32_UNMATCHED` | 105 | your pass 32 rows that are not landed |
| `C32_T1B` | 7 | your pass 32 Tier-1b rows that are not landed (no manifest line yet) |
| `C32_FIX` | 2 | 0x00BDC510 / 0x00BF4570: the LANDED source no longer byte-matches; your pass 32 replacement is held |
| `C32_BAKED` | 2 | 0x00C16580 / 0x00C22A00: landed and byte-matching, but the landed source types in a retail address |
| `TAIL_NEW` | 12 | function starts found while landing pass 32 (your true extent ended before the catalog's next start); never drafted |

Together these are every known function that is not landed as genuine byte-matching C++ (`tools/landed_metrics.py` on 2026-12-12: 58,660
known functions, 58,541 genuine, 119 not; the other 9 rows are open T1B rows with no manifest line and the 2 FIX rows, which count as landed
but do not match). Partial progress counts: return every row's best text and residue.

**Most of these rows already byte-match.** 91 of them grade RELOCATION_MATCH on the repo's own tools (`repo_grade`); for those the bytes
are fine and something else stops the landing: the test, the tree's names, a header, a pick-any copy. `ROWS.tsv` says which, per row.

## ROWS.tsv
One line per row:
- `address`, `name`, `length`, `set`;
- `codex32_grade` (your grade), `repo_grade` / `repo_test` (the coordinator's grade and test result on the repo's tools, against HEAD's include/);
- `gate`: the landing gate that stops the row (the first one the coordinator recorded; after you fix it, run the others too);
- `reason`: what that gate means for this row;
- `what_to_change`;
- `how_to_find`: how you can see the problem yourself with the package;
- `then`: a second gate already known (e.g. the test after a source fix);
- `detail`: the row's own recorded detail (split addresses, NEQ copies, unit order);
- `codex32_text`: where your pass 32 text for the row is in this zip (`codex32/rows/<addr>/` or `codex32/t1b/<addr>/`).

Counts by gate: test_port 35, no_test 20, SRC_FAIL 13, TAIL 12, tracker 9, pk_all 8, not_matched 6, strong extra 4, naming 4, vtgate2 5,
Codex hold 3, LEAF_MISMATCH 2, DIFFER 2, NOT_GENUINE 1, asm 1, RELOC_IDENTITY 1, no_new_split 1, in-place route 1.

## The landing gates (what the coordinator checks, in order), and how to check each yourself
Every gate must pass. Check all of them before you call a row done.
1. **Grade.** MATCH or RELOCATION_MATCH against the retail bytes at the true extent, compiled by VC7.1 RTM cl 13.10.3077 with the row's own
   `// Flags:` line (the catalog default is `/O2 /Oy /W3`; add `/EHsc`, `/Gr`, `/Os` etc. only on that line). Two strict modes:
   - **strict headers:** every class modelled through `include/engine/<Class>.h` (or `include/libpk/...`); no row-local struct for a class
     that has a header. The include tree is THIS package's `include/` (HEAD), not your pass 32 tree: the coordinator took only the parts of
     your hdr/PATCHES.json that were equivalence-proven (`verify/README.md` of the pass 32 return). An opt-in you need and HEAD lacks comes
     back as an add-only `FABLE_RETAIL_*` block in hdr/PATCHES.json.
   - **strict leaf:** the object's function symbol equals the row's `// Leaf:` line exactly.
2. **Test (repo contract).** One self-contained test per row: C++03, `/Od /W3`, no `/EHsc`, `-I include` only. It links either alone
   (model-only tests are accepted only as recorded debt) or **with the row's own object** (preferred: `#define FABLE_TEST_LINK_SUBJECT`
   before including the row source, or link the row .obj). It must not define the row again, must not define any symbol a landed row
   defines (LNK2005), and must not use `#pragma comment(linker, "/alternatename:...")`. Each callee gets a fixture under its retail mangled name.
   It must PASS, with a case for every condition in the row.
3. **Purity.** No `__asm` / `naked` / `_emit` / `register`, no typed-in retail address, `volatile` only where retail used it. Retail asm
   goes through `docs/ASM_RULES.md` (intrinsic, else a macro-wrapped `__asm` in a shared header with a `FABLE_PORTABLE` twin and a
   dual-path test).
4. **Pick-any copies (pk_all).** Every function your object emits besides the leaf (inline copies, COMDATs, `??_G`, helpers) is compared
   with Fable.exe at the address the tree binds it to (`tree/reloc_bindings.tsv`, `tree/self_symbols.tsv`). A copy that reads NEQ there, or
   a new copy that the leaf reaches and that is not EQ, holds the row. Check with `tools/pickany_vs_retail.py`. (Exception, coordinator ruling
   R-EHSTATIC: the compiler's `__ehhandler$` / `$L` unwind statics of an /EHsc row; give the retail `push` operand of the prologue.)
5. **No duplicate strong definitions.** The row's object defines only the row (strong). Another row's function defined non-inline in
   your object collides in the full link (LNK2005). An Unwind row that `#include`s its parent's landed source is the one accepted pattern.
6. **Names.** Exact PDB spellings (one PDB name set is proof). One retail address = one mangled name, the one the tree already uses
   unless you prove it wrong. A best-evidence name only where none exists anywhere, registered in DESCRIPTIVE.tsv with basis `style` or
   `one-source:<which>` (no other basis forms) and marked `// Descriptive:`.
7. **Tracker (no new split).** For every relocation in your row, the symbol must equal the landed self of its target address
   (`tree/self_symbols.tsv`, last line per address; `tree/reloc_bindings.tsv`). Where the landed name is wrong, return a RESPELL unit for
   that landed row (source, test, bytes SAME) in the same pass. **Many names changed since pass 32:** C32X respelled about 100 landed rows
   (records under `batches/2026-12-12_landing_c32x_*`; e.g. the CGridCursor family, the CImaAdpcmCodec ctor / dtor, the
   CLipSyncDataBankEntry helpers, `class CSoundPlayParameters` became `struct`). Re-read the tree's spellings; do not reuse pass 32's.
8. **vftables.** A `??_7` you emit has at least retail's slot count, every slot names retail's function, and its class is the retail RTTI class.

## Contents of the zip
- `pass33/`: this README, PROMPT_CODEX.md, ROWS.tsv, pack33.py.
- `codex32/rows/<addr>/`, `codex32/t1b/<addr>/`: your own pass 32 return for each row here (source, test, PROBES.md, names files).
- `include/`: HEAD's include tree (repo commit in `BASE_COMMIT`).
- `tree/`: `self_symbols.tsv`, `reloc_bindings.tsv`, `descriptive_names.tsv`, `functions.tsv` (manifest) at that commit.
- `landed/`: the landed sources and tests of the FIX / BAKED rows and of the rows named in 0x004A1CB0's unit.
- `docs/`: EXTRA_RULES.md, ASM_RULES.md, and pass 32's README_CODEX.md / NAMING docs (still valid; this file overrides them where they differ).
- `tools/`: pass 32's tools (cut_row.py, pickany_vs_retail.py, xref.py, fwdis.py, fwsym.py, the Ego_d / PDB readers).
Per-row evidence (Ego_d locals and lines, Ego_r / FableWin records, callers, same-TU neighbours) is in your pass 32 package; it is unchanged.
You still need your own Fable.exe (SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8), the VC7.1 RTM compiler and the "debug tlc" PDBs.

## Work order (suggested)
1. `test_port` / `no_test` (55 rows, the 2 `C32_BAKED` among them): the bytes already match; only the test (or the baked address) is wrong. Fastest.
2. `SRC_FAIL` / `LEAF_MISMATCH` / `RELOC_IDENTITY` / `naming` / `strong extra` / `vtgate2` / `tracker` (38 rows): a name, header or
   emission fix; the bytes usually stay.
3. `pk_all`, `DIFFER`, `C32_FIX`, `asm`, `NOT_GENUINE`, `Codex hold`, 0x004A1CB0's unit.
4. `not_matched` (your 6 hand-authored trials: 0x00671600 0x00723E50 0x00A7A8D0 0x00BAA870 0x00BD3070 0x00F1EED0) and the 12 `TAIL_NEW` starts.

## Return (same as pass 32)
STATUS.tsv (every row: grade, test, pick-any result, vftable result, one-line residue, true extent for TAIL rows); each row's `<addr>.cpp`
and `<addr>_test.cpp`; LABELS.tsv; hdr/PATCHES.json (add-only); NEW_NAMES.tsv, DESCRIPTIVE.tsv, REGISTRY_REMOVE.tsv; respell/<addr>/ units
with BINDINGS.tsv; NAME_CONFLICTS.tsv. Do not run anything from this package against the coordinator's tree; it regates with its own tools.
