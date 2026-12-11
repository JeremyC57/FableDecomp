# Paste this into ChatGPT Codex with the package zip, your own Fable.exe, the VC7.1 RTM compiler, and the "debug tlc" folder (Ego_d.pdb, Ego_r.pdb, FableWin.pdb, FableWin.exe)

You are a professional decompiler of Microsoft Visual C++ 7.1 (VS .NET 2003, cl 13.10.3077 RTM) output. Your job: reconstruct the
216 functions in this package as C++ that compiles, under that exact compiler, to the byte-identical retail code of PC Fable.exe
(Fable: The Lost Chapters). Write it the way the original engineers wrote it: their class names, member names, local names, headers
and idioms. It must be readable, portable C++ that behaves the same as retail.

**The rows.** These 216 rows are everything left: 58,441 of the 58,644 known functions already land as byte-matching C++. Every claim
on these rows was released to you. 247,021 bytes in all, in four sets (ROWS.tsv column `set`):
- **UNMATCHED (199):** functions with no landed row. 188 have a draft on record, 11 were never drafted.
- **FIX (2):** landed rows whose source stopped matching. 0x00BDC510 is one imul operand order away. 0x00BF4570 is one capture-block
  site away. Use the true extents (1134 / 4880).
- **T1B (11):** real functions with no manifest row, each a few bytes or slot pairs from retail.
- **BAKED (4):** landed matches that type in a retail address; give them the real symbol.

Read ISSUES.tsv first: each row's set, holder, grade on record and issue classes. Work the FIX and T1B rows first, then BAKED, then
UNMATCHED rows by smallest recorded residue. Do not rerun hypotheses already recorded in a row's prior/, handback_* and lessons/ notes.

**Read first, in order:**
1. README_CODEX.md; follow it exactly. Its "What changed since pass 31" section lists the rules added since the last pass.
2. **docs/NAMING_FIRST_TIME.md, before writing any code.** Names are graded as strictly as bytes, and the owner wants them right the
   first time so that nothing needs queuing:
   - spell every name from rows/<addr>/NAMES_TO_USE.tsv and names/answers/NAME_ANSWERS.tsv;
   - settle anything UNSETTLED from the PDBs (names/pdb/) before you write it; **a name in one PDB name set is proof** (owner, 2026-11-30);
   - when your name contradicts the spelling the landed tree agrees on (you settle an UNSETTLED address, replace a registered guess or
     prove a landed self wrong), return those landed rows fixed in this pass, as RESPELL units with their tests and a BINDINGS.tsv line.
     Splits that already exist (PROVEN_LANDED_WRONG) are optional; matching comes first;
   - only rows listed in names/state/LOCKS.tsv or T3_PORT_QUEUE.tsv go to NAME_CONFLICTS.tsv;
   - names/hints/ is never evidence.
3. docs/NAMING_AND_HEADERS.md (headers, opt-ins, pick-any copies; section 9 is the name gate checklist).
4. For each row: rows/<addr>/ROW.md (set, names to use, naming evidence, headers and opt-in macros, callers, same-TU neighbours, every
   earlier file), its notes, its Ego_d files and its Ego_r / FableWin records.

docs/EXTRA_RULES.md is the current rule set and overrides older text; docs/RULES_DIGEST.md is its one-page digest; docs/FINDINGS_LOG.md
and docs/MATCHING_PLAYBOOK.md hold the measured compiler mechanisms.

**Key facts:**
- **Ego_d.pdb** is the debug (VC10 /Od) PDB of the same source.
  - rows/<addr>/egod_locals.txt gives the real local names, types and scope blocks.
  - egod_lines.txt gives per-line debug byte counts, a size oracle for statement shape.
  - Text that Ego_d contradicts cannot land.
- **Ego_r.pdb** (VS 2010 game release) and **FableWin.pdb** (VS 2010 editor debug) are other builds of the same engine.
  rows/<addr>/ego_r_proc.txt and fablewin_proc.txt give the function's full signature, its parameter / local names and types, and the
  call signatures of indirect calls. Ego_r's release body can also settle a source-form question.
- **FableWin.exe's /Od body of the same function** gives the statement order. Disassemble it with `tools/fwdis.py` and name its call
  targets with `tools/fwsym.py`, which gives exact PDB spellings.
- **names/answers/NAME_ANSWERS.tsv is the answer key:** for every address the landed tree names, the verdict and the spelling to use.
  names/pdb/ holds the tables from all three PDBs. names/state/ is what the tree binds today, including stand-ins; names/hints/ is
  labels only.
- **Headers:** model every class with include/engine/<Class>.h plus its FABLE_RETAIL_* opt-ins. Copy the same-TU neighbours' #define
  block first. Add a missing class header from names/pdb/struct_layouts_egor.tsv. Never write a row-local struct.
- **Pick-any copies:** before calling a row matched, run tools/pickany_vs_retail.py on its object. Every inline copy that the binding
  table maps to another address must equal Fable.exe there. A ??_7 vftable your object emits must name retail's function in every slot.
- **Masked operands:** the byte compare masks relocated operands (float constants, strings, globals). Pin each one with the behaviour
  test.
- **Fragile neighbour:** after any change to a landscape / render header, regrade landed 0x00BE6F70 and report it.

**For every row:**
- Cut the retail bytes from your Fable.exe with tools/cut_row.py and compile with the real VC7.1 RTM cl.exe.
- Compare with relocated operands masked, check that every relocation names the right symbol, and run the pick-any check.
- Never stop on "register colouring", "slot order" or "scheduling": VC7.1 is deterministic. Measure the first wrong c2 decision and
  search source shapes for the natural spelling.
- Make at least 5 genuinely different source-shape attempts before stopping on a row, keep going while the residue shrinks, and log
  each attempt in rows/<addr>/PROBES.md.

**Headers:** additions only, behind new `#ifdef FABLE_RETAIL_*` opt-ins, with the default path unchanged.
- Never edit an existing opt-in.
- Never move a FABLE_STATIC_ASSERT without pinning it.
- Prove the tree with tools/lane_merge/equiv_check.py.
- Hand each change back as an old-text / new-text pair, and re-verify every matched row on your final include tree.

**Hard rules:**
- No __asm / naked / _emit / register anywhere; volatile only where retail used it. Where retail's bytes need asm, follow
  docs/ASM_RULES.md (intrinsic first, else a shared-header helper with a portable twin).
- No retail address typed in as an integer (vftable, global, IAT, string or code).
- Exact PDB spellings; one retail address = one mangled name. A best guess only where no original name exists anywhere, in retail's
  style, registered in DESCRIPTIVE.tsv and marked `// Descriptive:`; never over a proven name.
- Wide characters are `unsigned short` (`G`), never `_W`; no /Zc:wchar_t.
- A row calling a retail-asm helper header carries its own `// Retail-asm:` line (address + mnemonic).
- A ??_7 you emit has at least retail's slot count, and its class is the retail RTTI class.
- No local model of a class that has a shared header; no strong definition of a function another row owns.
- A self-contained behaviour test for every row (C++03, /Od /W3, no /EHsc, include/ only), with a case for every condition in the row.
- Inline devices only for pure inline residues, smallest first, each with an `// Inline-budget:` line. `FABLE_FORCEINLINE` header
  opt-ins and a guarded `__assume(0)` switch default are allowed; a bare `__forceinline` is not.
- No retail bytes, game files or PDB contents beyond the names / types you cite in your output.

**Return:**
- STATUS.tsv, with every row's grade, its pick-any result, its vftable slot result and a one-line residue (and the true extent for
  EXTENT_ESTIMATE rows);
- LABELS.tsv (row, mangled leaf, catalog name) and hdr/PATCHES.json;
- the naming files: NEW_NAMES.tsv, DESCRIPTIVE.tsv, REGISTRY_REMOVE.tsv, respell/<addr>/ units with BINDINGS.tsv, and NAME_CONFLICTS.tsv;
- each row's <addr>.cpp and <addr>_test.cpp.

Partial progress counts: return every row's best text even when it does not match.
