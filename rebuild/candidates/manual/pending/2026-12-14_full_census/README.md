# Full census of the landed rows (2026-12-14), measured on be6e914ffa

## Delta census at 0669736397 (2026-12-15), after the pass 33 row kits

`LANDED_STATE.tsv`, `NOT_LANDED.tsv`, `NAMING_WORK.tsv` and `TRACKER_DIFF.tsv` are now measured at **0669736397**. The census
worktree was moved from be6e914ffa to that HEAD and `tools/final.sh` recompiled every row whose source, catalog entry, oracle row
or any `#include`d file changed: 246 stale rows (76 oracle, 16 catalog, 154 header-fed) plus every row with a changed source, 322
compiles, 0 errors. The 46 rows the census still marked DIFFER were then regraded with the real `recheck.py` +
`vland.py --recheck-landed` (strict leaf): 45 RELOCATION_MATCH PASS and 1 DIFFER. For those 45 the census override (`tools/ovr.json`)
still forced the pre-fix flag or funclet probe; their lines now carry the real grade.

| grade | rows |
|---|---:|
| RELOCATION_MATCH | 46,107 |
| MATCH | 12,062 |
| LIBRARY_MATCH (lib_verify proof) | 350 |
| LIBRARY_UNPROVEN_LANE | 101 |
| DIFFER | 1 |

**Truly landed: 58,519 of 58,621 catalog rows** (37 rows added since be6e914ffa). `NOT_LANDED.tsv` now holds 102 rows:

- the **101 toolchain_library stubs** this lane cannot prove (Windows import libraries and the dxsdk strmbase tree are missing; no
  byte mismatch found);
- **0x007E2A60** `CTCFineDialogue::GlobalUpdate`, DIFFER(707v707), on hold by the owner (assert-typedef drift).

That is the predicted 149 - 39 funclets (g12) - 5 sweep-only (g11) - 2 byte-wrong (g10, g20) - 0x0065A5BB (g45) = 102.

Of the 88 manifest functions with no catalog row (`UNLANDED_MANIFEST.tsv`, at be6e914ffa): 36 now have landed rows (34
RELOCATION_MATCH, 2 MATCH), 35 are interior to another function, and 17 are pass 33 rows still held
(`../2026-12-14_pass33_rows/RECONCILE.tsv`).

Naming work at 0669736397 (tracker records, object truth, then tracker; the object figures count all 65,183 records, while
`NAMING_WORK.tsv` lists the 63,496 addresses with spelling lines: it leaves out 1,687 self-only records, 685 of them standin, so
it shows 6,631 standin): standin 7,316 / 7,912 · split_unknown 6,419 / 5,249 ·
split_fixable 3,801 / 3,160 · never recorded 3,633 addresses · agree_unverified 3,108 / 3,233 · agree_descriptive 2,305 / 2,460 ·
split_pdb_multi 62 / 40 · rtti_conflict 81 / 81 · done: agree_pdb 34,913 / 34,968, agree_std 5,597 / 5,855, rtti_identified
1,571 / 1,568. fix4 regenerated at this HEAD has no table changes (the row kits left no binding unrecorded). The never-recorded
list is `NEVER_RECORDED_AT_HEAD.tsv` (3,937 spellings: 3,745 never in any table version, 192 removed earlier); adding its
non-conflicting lines (3,308; 629 held because the symbol is at another target) moves 2,192 addresses
(`NEVER_RECORDED_MOVES_AT_HEAD.tsv`). The manifest has 58,673 functions: 58,621 with catalog rows, 35 interior, 17 held; two more
held rows (0x00D0FE80, 0x00D109F0, compile-order) are outside the manifest. The sections below are the original measurement at
be6e914ffa.


Every catalog row in `rebuild/build_candidates.ps1` (58,584 at be6e914ffa) was compiled once with its catalog flags and toolset,
as `verify_and_land.parity_of` does. The census then read the graded function's relocations as (symbol, retail target) pairs, with
`reloc_identity.check` and the built bytes, as the lander's `record_bindings` does. It also recorded the symbol the object defines
(the self symbol). EH funclet rows were read from the relocations inside their graded `$L` slice. The grader skips its reloc check
there, so these pairs are tagged and kept apart.

The run took 2 workers (census-a), then 2 more (census-b, run by the coordinator), all at c93f6c2da2. The worktree was then moved
to be6e914ffa, and the census recompiled every row whose source, catalog entry, oracle row or any `#include`d file changed: 66 rows,
the pass 33 row kits g01 and g02. Result: **0 rows without an object, 0 exceptions.** The 51 rows the census could not read were
regraded with the real `recheck.py` + `vland.py --recheck-landed`, behaviour test included. Every toolchain_library row was proven
with `libsig/lib_verify.py`.

The tools are in `tools/`: `drv.py` is the worker, `nw.py` the inventory, `agg.py` the fix4 kit and `final.sh` the whole
aggregation. Per-row cache: `$S/census/cache/<addr>.<sha1 of source>.tsv` (scratch, not committed).

## 1. What is landed (`LANDED_STATE.tsv`, `NOT_LANDED.tsv`, `UNLANDED_MANIFEST.tsv`)

`LANDED_STATE.tsv` has one line per catalog row: address, grade on be6e914ffa, matches_with (the probe or sweep result, see below),
funclet, source, self_symbol, note.

| grade | rows |
|---|---:|
| RELOCATION_MATCH | 46,025 |
| MATCH | 12,060 |
| LIBRARY_MATCH (lib_verify proof) | 350 |
| LIBRARY_UNPROVEN_LANE | 101 |
| DIFFER as catalogued, matches only with a probe or sweep | 45 |
| DIFFER | 3 |
| NO_OBJECT / compile error | **0** |

**Truly landed: 58,435 of 58,584.** That is 58,085 MATCH or RELOCATION_MATCH, plus 350 proven library stubs.
`NOT_LANDED.tsv` lists the other 149:

- **3 DIFFER, byte-wrong on HEAD** (vland agrees, behaviour PASS):
  - 0x007E2A60 `CTCFineDialogue::GlobalUpdate` (707v707): the assert-typedef-name drift in shared headers, known since 2026-11-13
    (GOTCHAS, FINDINGS_LOG 2026-11-19).
  - 0x00BDC510 `CEngineLandscapeMap::UpdateForeground` (1044v1131) and 0x00BF4570 `CEngineLandscapePatch::RenderForeground`
    (316v4431): known byte-wrong paraphrases of an SSE AABB block, parked in `pending/2026-10-24_bounds_landed_differ`
    (FINDINGS_LOG, retry11).
- **39 EH funclet rows that the project grader marks DIFFER** (0x012114F4 ... 0x01216E40, `global_Unwind<addr>`). Their catalog
  name is `_global::Unwind<addr>`, without the `@`, and their source has no `funclet block offset` line. So `recheck.py` does not
  set `funclet_offset`, and vland compares the whole parent `$L` block against the 8-24 byte oracle (DIFFER(857v11) and the like).
  Graded as funclet slices, all 39 are RELOCATION_MATCH. The fix is to their catalog name or Grade line, not their code.
  Caution: the funclet extractor accepts a relocation-masked match anywhere in the block when the expected offset misses, and the
  slices are 8-24 bytes long, so this is weak proof.
- **6 rows that match only through the verify_and_land sweep**: neither their source nor their catalog entry carries the flag that
  makes them match.
  - With `#pragma optimize("s",on)`: 0x0043020A, 0x00579435 (`_Rb_tree<CCharString,...>::_M_erase`), 0x005BBF80
    (`__destroy_aux<CEngineTextureMorph*>`), 0x005BC0D3 (`vector<CEngineTextureMorph>::~vector`), 0x00658604
    (`CTCVillage::GetIsHeroEnemyOfGuards`).
  - With `/EHsc`: 0x0065A5BB (`CTCVillage::GetRegionLeavingDurationForCurrentCrimes`).
  - As catalogued, the real build (`build_candidates.ps1`) compiles them DIFFER. The fix is to add the pragma or flag to the source
    or catalog entry.
- **101 toolchain_library stubs not provable on this lane**: the import libraries (winmm, wsock32, imm32, advapi32, d3d9, dinput8,
  ole32, gdi32, version, shell32, oleaut32, ...) and the dxsdk strmbase tree are missing from the lane. These are the same 101 that
  the committed `self_symbols.tsv` grades LIBRARY_MISMATCH. No byte mismatch was found. They need the Windows lane, or the libraries
  added to `FABLE_VC71_LIB`.

Also noted, but still landed:

- 3,021 rows grade a function their `Leaf` does not name. These are leaves such as `` `scalar_deleting_destructor' ``, `sub_<addr>`
  and `vfunc_*`, where the grader falls back to the object's largest function. Their self symbol is that fallback (note
  `LEAF_NOT_GRADED`).
- 3 RELOCATION_MATCH rows have multi-block TUs whose pairs `reloc_identity` cannot read: 0x00557C10, 0x006818A0, 0x006818F0.

**Known but unlanded.** `UNLANDED_MANIFEST.tsv` lists the 88 functions of `rebuild/manifest/functions.tsv` (58,672) that have no
catalog row. The catalog has no row outside the manifest. 35 of the 88 are the 35 the other agent is classifying (`$S/other35.txt`,
column other_agent_35); 53 are not. Before the g01/g02 landings there were 150. Some of the 53 (0x00E2EC30, 0x00F1EED0) are in row
kits being landed now.

## 2. What naming work remains (`NAMING_WORK.tsv`, `TRACKER_DIFF.tsv`)

**Object truth.** Every spelling the landed objects bind, plus every row's self symbol, was fed to the tracker's own classifier:
`naming_status.py` run in a separate root whose `reloc_bindings.tsv` / `self_symbols.tsv` are the census pairs and selves. Funclet
rows keep the committed self line, as the tracker reads them.

The census pairs were 42,377 (symbol, target) pairs and 56,764 self symbols. Anonymous-namespace hashes (`?A0x<hash>`, which hash
the build path) were mapped to the committed spelling with the same normalised (symbol, target): 1,280 mapped, 33 with no committed
twin keep the census hash.

`NAMING_WORK.tsv` has 77,457 lines, one per (address, spelling), over 63,471 addresses. Columns:

- object_status and tracker_status;
- class: `pdb:<sets>`, which includes one-set names such as `pdb:egor` (11,831 one-set spellings); `compiler_std`; `descriptive`
  (`descriptive_names.tsv`); `placeholder` (the tracker's stand-in markers and address-in-name); `unverified`;
- in_table: y / n (never recorded), or `-` for a self-only spelling;
- n_binders, only_funclet_binders, binders (rows, `self` first);
- pdb_same_scope_names: for a non-PDB spelling, the PDB names with the same `?name@scope@@` (count:first).

Spelling classes: pdb 39,013 · unverified 15,298 · placeholder 11,380 · compiler_std 9,441 · descriptive 2,325.

### Naming work, ranked by size (addresses, object truth)

| work | addresses | tracker today |
|---|---:|---:|
| placeholder only (`standin`) | **7,324** (6,980 landed) | 7,919 |
| split, no PDB spelling (`split_unknown`) | **6,426** | 5,254 |
| split, one PDB spelling (`split_fixable`: respell the others) | **3,809** | 3,164 |
| never recorded in `reloc_bindings.tsv` (≥1 bound spelling absent) | **3,635** (4,397 spellings) | not seen |
| one spelling, unverified | 3,112 | 3,238 |
| descriptive (registered best guess) | 2,299 | 2,454 |
| non-PDB address with a same-scope PDB name (heuristic, see below) | 1,648 (1,220 with exactly one candidate) | - |
| split, 2+ PDB spellings (`split_pdb_multi`: ruling) | 62 | 40 |
| rtti_conflict | 81 | 81 |
| done: agree_pdb 34,868 · agree_std 5,594 · rtti_identified 1,572 | | 34,927 · 5,853 · 1,569 |

- **Never-recorded spellings.** These are bound by landed code but absent from the table: pdb 922, unverified 1,427, placeholder
  1,724, compiler_std 302, descriptive 22. 457 of them are bound only by EH funclet slices, which the lander never records. The
  other 3,938 are the never-recorded list in `../naming/fix4/NEVER_RECORDED.tsv` (3,747 never in any table version, 191 removed
  by an earlier pass, none on 2026-12-14).
- **"Same-scope PDB name" is a prefix heuristic**, not a proof. It counts a non-PDB address (split_unknown 916, agree_unverified
  619, standin 60, agree_descriptive 53) where some PDB name has the same function name and scope. Read it beside `split_fixable`,
  where the PDB spelling is already used somewhere.

### Object truth vs the tracker (`TRACKER_DIFF.tsv`, 2,828 addresses)

These are the main differences, tracker status first, object status second:

| tracker -> object | addresses | cause |
|---|---:|---|
| standin -> split_unknown | 743 | never-recorded spellings |
| agree_pdb -> split_fixable | 624 | never-recorded spellings |
| - -> agree_pdb | 599 | never-recorded spellings |
| agree_std -> split_unknown | 177 | never-recorded spellings |
| agree_descriptive -> split_unknown | 152 | never-recorded spellings |
| agree_unverified -> split_unknown | 146 | never-recorded spellings |
| agree_std -> standin | 92 | |
| - -> standin | 67 | |
| agree_pdb -> - | 34 | |
| split_unknown -> agree_std | 22 | |

Most of the difference is spellings that landed code binds but the table never recorded. "-" means an address the tracker does not
know at all: 599 callees with a PDB name, bound by landed rows and never witnessed. The tracker's own simulation agrees: adding the
3,309 non-conflicting never-recorded lines to the table moves 2,193 addresses (`../naming/fix4/NEVER_RECORDED_MOVES.tsv`).

Smaller parts of the difference:

- **About 26k rows whose self symbol the committed `self_symbols.tsv` lacks.** The census measured the self symbol of every row.
- **Vftable-slot lines.** The census reads function relocations only. The table also holds lines recorded from vftable slots,
  where the witness is a constructor that relocates the `??_7` table. 2,874 such lines read as "no relocation binds it" (fix4
  DETAILS: `unbound_vtable_slot`, a heuristic split).
  - The object-truth tracker lacks those spellings, so a split that exists only through a vftable slot is not seen here.
  - The 34 `agree_pdb -> -` addresses are table-only spellings of this kind, or stale spellings.
