# FableDecomp -- Codex hand-off pass 32 (2026-12-10): every function that does not match yet

## Who you are and what is asked
You are a professional decompiler of Microsoft Visual C++ 7.1 output (Visual Studio .NET 2003, `cl` 13.10.3077 RTM). For every row in
`ROWS.tsv`, the goal is C++ that this compiler turns into the **exact retail bytes** of PC `Fable.exe` (Fable: The Lost Chapters, Steam,
SHA-1 `39fd416ba23a91a89713ec80c789f57ddb22e2c8`, ImageBase 0x400000).

Write it the way the original Lionhead / Big Blue Box engineers wrote it: their classes, member names, headers and idioms. The owner's
words: "readable clean c++ that is portable and byte matches retail code and behaves the same as retail."

**This pass is the whole remainder.** 58,441 of the 58,644 known functions (99.65%) are landed as genuine C++ that byte-matches. These
216 rows (247,021 bytes) are everything else: every claim, lock and reservation on them was released to you (owner, 2026-12-10: "release
any lingering claims on the unmatched rows so we actually give the full amount to codex"). They are reserved for this pass in the repo's
`pending/2026-12-10_codex_pass32/RESERVED.tsv`.

Partial progress counts: hand back every row's best text and its residue, even when it does not match.

**Base:** this package is the project tree at repo commit 9aa0c635ab (include/, names/, landed/).

## The rows: four sets (`ROWS.tsv` column `set`; `ISSUES.tsv` first)
| set | rows | what it is |
|---|---|---|
| **UNMATCHED** | 199 | function starts in `rebuild/manifest/functions.tsv` with no landed row (`docs/UNMATCHED_ROWS.tsv`; re-derived for this pass as the manifest minus the landed catalog minus the 35 interior rows). 188 have a draft on record, 11 were never drafted. |
| **FIX** | 2 | landed rows whose landed source no longer byte-matches: 0x00BDC510 CEngineLandscapeMap::UpdateForeground (near match, one imul operand order) and 0x00BF4570 CEngineLandscapePatch::RenderForeground (one capture-block site left). Their drafts are far better than the landed text; replace the landed source. Use the **true extents** in ROWS.tsv (1134 / 4880; the catalog's 1131 / 4431 are short). |
| **T1B** | 11 | real retail functions with no manifest row (the Tier-1b pool, mangled names from the PDBs): quest-script methods, two CWorld event handlers, two CAIStateGroup_OpinionReactionRoot updates. All have drafts within a few bytes or slot pairs of retail. |
| **BAKED** | 4 | landed and byte-matching, but the source types in a retail address (grade `baked_address`). 12-32 bytes each: replace the typed-in address with the real symbol and keep the match. |

`ISSUES.tsv` gives each row's set, previous holder, length, grade on record, issue classes and draft. The issue classes:
- **EARLIER_CODEX (49):** an earlier Codex pass had the row. Read its notes in `prior/` before repeating a hypothesis.
- **EXTENT_ESTIMATE (40):** the length is an estimate to the next known start (catalogue `boundary` / `gapscan`). Find the true end first.
  **EXTENT (1):** the true extent is known and differs from the catalog (0x00BF4570).
- **NEVER_DRAFTED (11):** no draft on record. Eight are starts account B added to the function list on 2026-12-09 (they replaced bogus rows).
- **UNLISTED (11):** the T1B rows; not in the function list yet (we add the manifest line when one lands).
- **HELD_OBJECT_MODE (6) / HELD_NEAR (8) / HELD (1):** the draft matches or nearly matches, but the row was held.
  - `HELD_OBJECT_MODE`: it matches only when compiled together with its retail object mates in retail's order (an implicit `??_G` or a
    c2 inline decision depends on what the same object compiled first). We have no working object-grouping build mode yet. A plain
    one-row form that matches without that is the prize. Each row's `prior/**/HELD.md` says exactly what differs.
  - `HELD_NEAR`: register / frame-slot residue the T1B agents could not close.
- **ESCALATED (4) / BLOCKED (1) / TERMINAL (1) / PARKED_NEAR (2):** several agents measured the residue. Read `prior/` and the
  escalation notes, then bring a new mechanism (MATCHING_PLAYBOOK, the c2 symbol-order kit).
- **FUNCLET (5):** 0x012xxxxx exception-unwind funclets. They are emitted with their parent function, so they land with it.
- **T3_PORT (7):** a naming-port line in `names/state/T3_PORT_QUEUE.tsv` mentions the row. Spell the PDB name anyway; list the landed
  rows the port would touch in NAME_CONFLICTS.tsv.
- **NOTES_IN_B_SCRATCH (6):** the status cites account B's scratch folder (`$S/w22/b1208/...`), which is gone. What survived is in the
  status text and in `prior/` (`pending/2026-12-08_b_authoring/<addr>/`).
- **LANDED_REPLACE (6):** FIX and BAKED rows. Your text replaces a landed source: grade it, test it, and run the pick-any check like any
  row. The landed source and its test are in the row folder's `landed/`.
- **BAKED_ADDRESS (4):** see the BAKED set.

**Work order (suggested):** the FIX pair and the T1B rows first (closest, and their notes are fresh), then BAKED (small), then the
UNMATCHED rows with recorded DIFFER grades, smallest residue first, then the never-drafted and estimated-extent rows. A TU group is
often faster together: rows that share an Ego_d object (`egod_tu.txt`) or a same-TU neighbour.

## Each row folder (`rows/<addr>/`)
- **`ROW.md`:** extent, set, best grade, where it stands (the full status history), **names to use**, **naming evidence** (Ego_d name,
  mangled candidates from Ego_r and FableWin, queued name fixes), **headers** (class headers and their opt-in macros), callers, landed
  same-TU neighbours, and every earlier file on record.
- **`NAMES_TO_USE.tsv`:** the spelling for the row and for every retail call / jump / data target it references.
- **`best_draft.cpp`:** the draft on record (none for NEVER_DRAFTED rows). It was graded on an older tree: regrade it first.
- **`hdr_overlay_fix9/`** (0x00BF4570 only): FIX9's three add-only header opt-ins the draft needs (engine/CEngineLandscapeRenderer.h,
  CEngineLightingManager.h, CShaderRenderManager.h). Port them onto include/ as patches.
- **`t1b_drafts/`** (T1B rows): every draft folder of the T1B agents (`.cpp` and `.inc` pieces).
- **Ego_d evidence (127 rows):** `egod_locals.txt`, `egod_lines.txt`, `egod_tu.txt`. Where ROW.md says **Check the Ego_d identity**, the
  record found by name may be another overload: confirm the signature first.
- **PDB procedure records:** `ego_r_proc.txt`, `fablewin_proc.txt`.
- **`neighbours/`:** landed rows of the same TU. Copy their includes, opt-ins, pragmas and flags first.
- **`prior/`:** every earlier file for the address (drafts, NOTES, HELD / BLOCKED / ESCALATE / TERMINAL notes).
- **`handback_*`:** the notes of the folder the draft came from. Search them for the address.

## What changed since pass 31 (2026-11-28)
- **Landed since:** pass 31's rows (`lessons/codex_pass31_landing_README.md`), account B's park50 and next50 rounds
  (`lessons/codex_next50_*`, `lessons/acctB_park50_*`), B's B12 / B13 authoring (`lessons/acctB_b12_b13_BRIEF.md`), the naming agents
  (NFB / DEF / BEH rounds moved thousands of landed spellings onto PDB names), the Tier-1b pool (172 of 183), and the FIX campaign:
  25 of 27 landed rows that had stopped matching were re-authored to byte-exact (`lessons/fix_campaign/`). Account B has stopped.
- **The full scan of 2026-12-09** (`lessons/full_scan_2026-12-09.md`): coverage, integrity, regrades and naming metrics at that base.
- **One PDB is enough (owner, 2026-11-30):** "One pdb, use the name but note that it is one." A name found in ONE PDB name set (Ego_r,
  FableWin or Ego_d) is used as proven, with no descriptive line. `names/state/ONE_PDB.tsv` lists the one-set addresses. This replaces
  every "two sources" wording in older text. SDK names, layout predictors, caller bindings and style guesses still take a DESCRIPTIVE line.
- **Interior rows (owner, 2026-12-09):** a manifest address strictly inside a landed parent's extent is not a function start and counts
  through its parent; never write a stand-in source for one. None of your rows is interior.
- **Pragma ruling (owner, 2026-12-08):** a row-head size pragma before a header block that resets `optimize` is allowed when the row
  re-issues its full row-head pragma set right after that header (`docs/EXTRA_RULES.md`).
- **Compile-order scaffolding (advisor, 2026-12-08):** no new address-taking helpers that only reorder c2's compile order. A Main that
  matches only under such a helper waits for object mode: say so in STATUS.tsv.
- **Allowed and often needed** (these were wrongly listed as banned in some agent briefs; they are fine):
  - `FABLE_FORCEINLINE` bodies in shared headers behind a default-off `FABLE_RETAIL_*` opt-in (docs/ASM_RULES.md, Portability), with an
    `// Inline-budget:` line in the row;
  - a guarded `__assume(0)` as an unreachable switch default:
    `#ifdef _MSC_VER __assume(0); #elif defined(__GNUC__) __builtin_unreachable(); #endif` (68 landed rows use it).
- **Fragile neighbour:** landed 0x00BE6F70 CLandscapeBackgroundPatch::Render matches with only about 4 c2 symbol numbers of slack. Any
  change to a header it includes (engine/CEngineLandscapeRenderer.h, CRenderManagerCore.h and the landscape headers) must be followed by
  regrading 0x00BE6F70; report the grade in STATUS.tsv.

## Evidence sources
- **You already have the three PDBs**: Ego_d.pdb (in your "debug tlc" folder), Ego_r.pdb and FableWin.pdb. The shared "debug tlc" folder also
  holds FableWin.exe, the editor build `tools/fwdis.py` reads, and the editor's Fable.vcxproj.
  - Ego_r and FableWin use 1 KB MSF blocks that llvm-pdbutil refuses ("Too many directory blocks"). Repack them first:
    `python3 tools/repack4k.py Ego_r.pdb Ego_r.4k.pdb`, then `llvm-pdbutil dump -symbols Ego_r.4k.pdb > Ego_r.symbols.txt`.
  - For any function, run `tools/pdb_proc.py`.
- **FableWin.exe's /Od body of the same function gives the statement order.** Disassemble it with `tools/fwdis.py` and name its call
  targets with `tools/fwsym.py` (exact PDB spellings). That is how 0x006C0B20 matched on its first grade, and how FIX9 settled two
  statements of 0x00BF4570.
- **Ego_r.pdb** is a second *release* build of the same code (VS 2010). Its body of a function can settle a source-form question: FIX9
  used Ego_r 0x00A39260 to prove the fused capture writes of 0x00BF4570 come from the source.
- **The package carries the PDBs' tables** in `names/pdb/` (`names/README.md`): mangled names (`egor_pdb_names.tsv`,
  `fablewin_pdb_names.tsv`, `egod_pdb_names.tsv`, `egod_carved_names.tsv`), publics (`Ego_r.publics.txt`, `FableWin.publics.txt`,
  `*_publics_noproc.tsv`), per-object function lists (`egor_obj_functions.tsv`, `fablewin_obj_functions.tsv`, `egod_carved_functions.tsv`),
  module lists, class layouts (`struct_layouts_egor.tsv`, `fable_types.h`: 3,807 classes with real member names), signatures and source
  maps, FableWin editor symbols, vtables (`rtti-vtables.tsv`, `cgsi_vtable_slots.tsv`), the FSE manifest, library / vendor signatures.
- **Ego_d.pdb** is the VC10 /Od debug PDB of the same source tree: `egod_locals.txt` (locals, types, `{ }` scopes; no local means the
  source wrote one expression), `egod_lines.txt` (debug bytes per source line, a size oracle; calibration in `docs/FINDINGS_LOG.md`),
  `egod_tu.txt` (the row's object in Ego_d order). Tools for any other function: `tools/egod_locals.py`, `egod_type.py`, `egod_proc.py`,
  `egod_lines.py`.
- **The answer key** (`names/answers/`): `NAME_ANSWERS.tsv`, `descriptive_names.tsv`, `ESTABLISHED_SPELLINGS.tsv` (docs/NAMING_FIRST_TIME.md).
- **What the tree binds today** (`names/state/`): `reloc_bindings.tsv`, `self_symbols.tsv`, `data_vas.tsv`, the tracker's `OPEN.tsv` /
  `SUMMARY.md`, `ONE_PDB.tsv`, `T3_PORT_QUEUE.tsv`, `NAME_FIXES_QUEUE.tsv`, `LOCKS.tsv`.
- **Hints, not evidence** (`names/hints/`): `catalog_names.tsv`, `manifest_names.tsv`, `landed_sources.tsv` (with each row's flags), `labels/`.
- **Headers** in `include/` are the project's tree at the base commit, with every landing through 2026-12-10.
- **The c2 symbol-order kit** (`tools/c2_symbol_order_kit/`): measures c2's kind-15 temp numbering, which decides the operand order of
  commutative operations (0x00BDC510's last site). GOTCHAS has the rule.

## Rules that bind these rows (`docs/EXTRA_RULES.md` is the current rule set and overrides older text; `docs/RULES_DIGEST.md` is the one-page digest)
1. **Genuine compiler-emitted C++ only.**
   - No `__asm`, `naked`, `_emit` or `register`; `volatile` only where retail used it.
   - No typed-in retail addresses (`baked_address`) and no typed-in string addresses (`baked_string`).
   - Where retail's bytes are ones no VC7.1 C++ spelling emits, follow `docs/ASM_RULES.md` (an intrinsic first, else a shared-header
     helper with a portable twin). A row that calls a retail-asm helper carries its own `// Retail-asm:` line (address + mnemonic).
2. **Shared headers for `this` and every class.**
   - Header changes are ADD-ONLY behind new `#ifdef FABLE_RETAIL_*` opt-ins, with the default path unchanged; every edit to an
     existing line needs its own `#ifdef`. Never edit an existing opt-in.
   - Prove it with `tools/lane_merge/equiv_check.py`.
   - Move a `FABLE_STATIC_ASSERT` only by pinning it (`tools/lane_merge/pin_asserts.py`).
   - Hand header changes back as old_text / new_text pairs.
   - No local model of a class that has a shared header.
3. **Inline devices** (owner, 2026-11-08) are only for residues that are purely inline decisions. Try them smallest first: plain C++; a
   per-row `/d2inlT<N>` / `/d2inlS<N>` flag; a scoped source control; a `FABLE_FORCEINLINE` header opt-in. Each needs a
   `// Inline-budget:` line. Never a bare `__forceinline`.
4. **Ego_d decides the text.** Text Ego_d contradicts (an absent or extra local, a contradicted statement order or line size) cannot
   land. A fitted choice Ego_d does not contradict may land as `// Inferred:`, with the measurement. FableWin's order is strong evidence
   but a different build: a fitted reorder needs an `// Inferred:` line and is listed in STATUS.tsv (as FIX9's RN-FIX9-1 / -2).
5. **Names exactly as `docs/NAMING_FIRST_TIME.md` says:** spell NAMES_TO_USE.tsv; settle anything unsettled from the PDBs (one PDB set is
   enough); fix every landed row your names contradict in this pass (RESPELL units; existing PROVEN_LANDED_WRONG splits optional); a best
   guess only where no original name exists, registered in DESCRIPTIVE.tsv.
6. **Pick-any copies:** every function COMDAT your object exports that `names/state/reloc_bindings.tsv` maps to another address must be
   byte-identical to Fable.exe there.
   - Check: `tools/pickany_vs_retail.py Fable.exe names/state/reloc_bindings.tsv <row>.obj <addr>`.
   - A NEQ the leaf references holds the row.
   - A `??_7` your object emits must also pass the slot check (`tools/reference/vtw425.py` shows the method).
7. **No strong definition of a function another row owns** (`docs/RULE7_AMENDMENT.md`).
8. **Never park on "register colouring", "slot order" or "scheduling"** (owner, 2026-11-09). VC7.1 is deterministic: measure the first
   wrong decision in c2, turn it into an inequality, then search source shapes for the natural spelling (`docs/MATCHING_PLAYBOOK.md`).

## How to work and what to return
- **Cut and compile.**
  - Cut retail bytes from YOUR Fable.exe with `tools/cut_row.py`.
  - Compile with the real VC7.1 RTM cl.exe: `/nologo /c /O2 /Oy /W3`, plus any flags a same-TU neighbour uses
    (`names/hints/landed_sources.tsv`).
  - Compare with relocated operands masked, check that every relocation names the right symbol, and run the pick-any check.
- **Pin what the grader masks.** A relocated operand (a float constant, a string, a global) is masked by the byte compare. Pin it with
  the behaviour test or a direct compare.
- **Persist.** Try at least 5 genuinely different source shapes per row before stopping on it, and keep going while the residue shrinks.
  Log each attempt in `rows/<addr>/PROBES.md`.
- **Return per row:**
  - `<addr>.cpp`: one TU with a full mangled `// Leaf:` line, a `// Flags:` line, Ego_d-consistent text, and labelled `// Inferred:` /
    `// Inline-budget:` / `// Descriptive:` lines;
  - `<addr>_test.cpp`: a self-contained behaviour test (C++03, builds at /Od /W3 without /EHsc, include/ only) with a case for every
    condition in the row. It prints `<addr>_TEST PASS`.
  - For an EXTENT_ESTIMATE / EXTENT row: the true end and the evidence (`ret` + padding, next start), in STATUS.tsv.
- **Return once for the whole package:**
  - `hdr/PATCHES.json`: every old_text unique in its file and as short as possible, with the re-pinned `FABLE_STATIC_ASSERT_AT` lines
    for every assert a patch moves; re-verify every matched row (and 0x00BE6F70) on your final include tree;
  - the naming files of docs/NAMING_FIRST_TIME.md: `NEW_NAMES.tsv`, `DESCRIPTIVE.tsv`, `REGISTRY_REMOVE.tsv`, `respell/<addr>/` units with
    `BINDINGS.tsv`, and `NAME_CONFLICTS.tsv`;
  - `STATUS.tsv`: row, grade, pick-any result, vftable slot result, and a one-line residue;
  - `LABELS.tsv`: row, the mangled leaf, the catalog name (demangled: no calling convention, no `class ` / `struct ` keywords).

  No retail bytes, game files or PDB contents beyond the names and types you cite.

## Where the rest is
- `docs/`: the project rules (`PROJECT_RULES_CLAUDE.md`, `EXTRA_RULES.md`, `RULES_DIGEST.md`, `ASM_RULES.md`, `RULE7_AMENDMENT.md`),
  `NAMING_FIRST_TIME.md`, `NAMING_AND_HEADERS.md`, `MATCHING_PLAYBOOK.md`, `GOTCHAS.md`, `FINDINGS_LOG.md`, `BUILDING.md`, `HANDOFF.md`,
  the unlanded lists (`UNMATCHED_ROWS.tsv`; `UNMATCHED_NOW.tsv` is an older, stale list kept for its notes).
- `lessons/`: every earlier pass's landing record and what it taught, plus `fix_campaign/` (the 2026-12-10 FIX / FAB briefs, status and
  the escalations of the two FIX rows), `t1b_held/` (why each T1B row was held), and the full scan.
- `landed/`: the landed rows a RESPELL may have to edit, with their tests (`landed/INDEX.tsv`).
- `tools/`: row cutter, xref, Ego_d / PDB extractors, FableWin disassembler and symbol namer, pick-any checker, header proof tools, the c2
  kit, and (in `tools/reference/`) the coordinator's name gate and tracker, as checklists.
