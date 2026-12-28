# FableTLC / FableDecomp — AI agent guide

Reverse-engineering + byte-exact reconstruction of the **native PC** `Fable.exe`
(Fable: The Lost Chapters, Steam, VC7.1). Public repo: `JeremyC57/FableDecomp` (this tree).

**Two accounts work this repo (2026-11-19):** read `docs/COORDINATION.md` first (branches, claims, sync, message log). Since 2026-11-24 (owner): after every finished piece of work, merge the other branch, then commit and push (section 0).
**Start here, in this order:** `docs/HANDOFF.md` (one page: state + resume commands) →
`docs/ROADMAP.md` (the only task list) → `docs/ARCHITECTURE.md` → `docs/BUILDING.md` →
`CONTRIBUTING.md`. Everything else is indexed in `docs/INDEX.md`. Solved problems go in
`docs/pipeline/GOTCHAS.md` (one line each), not here.

## The one thing to get right
**TLC is native x86-32 Windows — NOT an Xbox port.** No recompilation, no XEX, no decrypt, no packer.
Do **not** copy the Fable2RE recomp workflow (ReXGlue / codegen / guest↔host membase math). This is
Ghidra static analysis + ordinary native debugging of a clean PE32 at ImageBase `0x400000`, and
reconstruction that must compile under VC7.1 to the retail bytes.

## Biggest assets (use them, don't re-derive)
- **PDB-derived types:** `ghidra_out/struct_layouts_egor.tsv` / `fable_types.h` (3,807 classes, real
  member names, from `debug_build/Ego_r.pdb`; FableWin.pdb + Ego_d.pdb also on disk, never committed).
  Compilable per-class headers: `rebuild/include/engine/<Class>.h` via
  `tools/decomp_pipeline/gen_class_headers.py`; retype landed code with `retype_landed.py`.
- **FSE manifest** `refs/fse_api_manifest.json` (933 reversed API functions) and FSE source at
  `D:\Code\FQT\SourceFilesToReference\FSE\FableScriptExtender-master\` (hook `0xCDB355`).
- **Aeon's Lua ports** (`work/aeon_lua_ports/`, 20 packages incl. LUAGameflow) — ground-truth oracle
  for retail quest scripts; audit in `docs/scripts/AEON_LUA_PORTS.md`.
- **EgoCore** (`C:\Users\Cornelio\Documents\EgoCoreInspect\EgoCore-master`) — whole-format answer key
  for defs/meshes/anim/lipsync; check it BEFORE byte-RE.
- **Sibling repos:** FableForge `D:\Code\FableForge` (modding toolchain, the build target),
  ForgeFSE-retail-shadow `D:\Code\ForgeFSE-retail-shadow` (canonical FSE fork), Fable2RE
  `D:\Documents\Fable2RE` (methodology). Modding docs live there (`docs/modding/README.md`).

## Working rules
- **Evidence, not assumption** — cross-check every claim against ≥2 sources; verify before asserting.
- **Byte purity** — coverage is compiler-emitted C++ that byte-matches retail. `__asm` / `naked` /
  `_emit` is grade `asm_bake`: an oracle, never reconstruction. `verify_and_land.py` rejects it.
  Exception (owner, 2026-10-24; tightened 2026-11-05): only where the original code used asm (retail bytes no VC7.1 C++
  spelling emits, cited by address + instruction) may a row go past plain C++: an intrinsic first, else an isolated
  macro-wrapped `__asm` in a SHARED HEADER with a `FABLE_PORTABLE` twin and a dual-path test, else (only if necessary) a
  `__forceinline` helper. Never for a compiler residue. No `__asm`/`naked`/`_emit` in a row source or test, and `volatile` only
  where retail used it (ASM_RULES `volatile` section, owner 2026-11-10); asm rows grade `retail_asm` (`crawl/purity.py`). No instruction-count cap (owner, 2026-10-27). Canonical rule: `docs/pipeline/ASM_RULES.md`
  (it overrides any older asm wording anywhere in the repo).
  Bytes the linker copied from a VC7.1 library (CRT objects of VS 2003 `msvcrt.lib`, import thunks) are grade
  `toolchain_library` (owner, 2026-10-30): a body-less stub with a `// Toolchain-library:` proof line that
  `libsig/lib_verify.py` reproduces, counted as genuine (`docs/pipeline/LIBRARY_SIGNATURES.md`). Same grade and proof for bytes retail got by
  assembling a vendor's shipped `.asm` (owner, 2026-10-31: "if that is the only way to do it how retail does it then that is
  how we should do it"): the build assembles the same file with ML, `lib_verify.py` proves it from the vendor tree
  (`FABLE_THIRDPARTY`; LZO 1.08 `lzo1x_f1.asm` = 0x00C069D0). Never rewritten as C++, never baked as inline asm.
- **Three tests for decisions** (owner, 2026-12-28): "it needs to match retail, match retail behavior, and be clean portable c++". Account A
  (the coordinator), and no other session, decides an exception to a landing check by these three, all of them: one address, evidence from `Fable.exe`, written in the log, the
  owner told each time. The lists `size_stretch.tsv`, `pad_align.tsv` and `slot_copy.tsv` stay A's. No check is weakened for other rows (EXTRA_RULES, 2026-12-28).
- **Shared headers** — model `this` with `#include "engine/<Class>.h"`, never a local
  `struct T { char pad[0x1a8]; ... }` when a header exists (the verifier warns; strict mode rejects).
- **Names right the first time** (owner, 2026-10-28) — every function, callee, global, class, member and script name
  as close to retail as evidence allows (two sources), in the exact PDB spelling; one retail address, one name. Agents
  hand back `NAME_FIXES.tsv` for landed spellings they prove wrong; the coordinator respells those callers at landing.
  Full rule: `tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`.
  Made-up names (owner, 2026-11-10): allowed only when the original name is found nowhere (PDBs, strings, FSE, EgoCore,
  sibling repos), used consistently (one name per address everywhere), and as accurate and sensible as evidence allows
  (say what the function does; no `VirtualNN_<addr>` / `Unproven` placeholders in landed code). Mark them descriptive in NOTES.
  Best-guess names (owner, 2026-11-25): "for anything where proving a name is impossible, as long as you try to make it as close
  to what you believe retail would have named the function based on what it does, it should be fine". Where two sources cannot
  be found after the search, land the best-evidence name: a one-source name (the GameCODA SDK, a layout predictor; one PDB: see below) or
  one in retail's own style for that class and module. Never over a proven name; one address = one name; list it in
  `rebuild/oracles/descriptive_names.tsv` with its basis so later evidence can correct it (the tracker counts it apart from proven).
  Ego_d (owner, 2026-11-25): `ghidra_out/egod_carved_names.tsv` (demangling lines, no `@std@@`) is the third PDB name set.
  One PDB (owner, 2026-11-30): "One pdb, use the name but note that it is one". A name in one PDB name set is used as proven, with
  no descriptive_names line; the tracker notes it (record field `pdb_sets`, `naming/status/ONE_PDB.tsv`). SDK names, layout
  predictors and style guesses still take a descriptive line.
- **Trust the manifest carefully** — module labels are propagated across byte-identical bodies;
  use `label_trust.py` before attributing a function to a class.
- **Reproducible DB** — names as `ghidra_out/labels_*.tsv`, applied with `LabelApply.java`.
- **Loop prevention** — never repeat a failing call >2× with the same args; after 2 failures stop and
  record the gap in `docs/journal/FINDINGS_LOG.md`.
- **Document as you go** — session notes in `docs/journal/YYYY-MM/`, status changes in
  `docs/ROADMAP.md`, resume point in `docs/HANDOFF.md` (keep it one page), gotchas in
  `docs/pipeline/GOTCHAS.md`. Never hand-edit coverage numbers; run `tools/write_decomp_dashboard.py`
  then `tools/update_readme_progress.py`.
- **Git hygiene** — `main` is what the public sees. Commit subjects `land:|docs:|tools:|fix:|hygiene:`
  with a human sentence. Never commit retail bytes, root scratch, or `work/`. A file named `CON` at the
  root hangs git on Windows.

## Toolchain
Ghidra **12.1** at `D:\Subuwu\tools\ghidra-public` + GhidraMCP (port 8089). Era compiler MSVC 2003 /
VC7.1 **RTM cl 13.10.3077** at `D:\Tools\vc71` (the build the retail Rich header names for 1,369 of the 1,380 compiled C/C++ objects; linker 3077, cvtres 3052;
QFE-4035 toolset at `D:\Tools\vc71-qfe4035` for the 5 compiled 4035 objects, which may be WinDDK GUID library objects; the other 6 "QFE" entries are import descriptors). The Linux lane has both since 2026-10-20
(`$S/wine/vc71rtm`, `$S/wine/vc71`; `docs/BUILDING.md`). Ghidra scripts
in `tools/ghidra_scripts/`; pipeline in `tools/decomp_pipeline/`; commands in `docs/BUILDING.md`.
