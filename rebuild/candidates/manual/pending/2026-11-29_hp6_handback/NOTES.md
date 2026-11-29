# HP6 (2026-11-29): made-up-class generator, HP5's open rows, the CSurface guard

## Setup
- Sandbox: `work/root` (repo symlinks, rebuild/include -> `work/inc_new`), `work/root_head` (-> `work/inc_head`, a copy of the
  repo's rebuild/include taken at start; `work/inc_head.sha1`). HP5's tools were copied into tools/ with agentHP5 -> agentHP6.
  New tools: `count_declared.py`, `shape_census.py`, `gen_madeup.py` (the generator), `pick_pilot.py`, `census_madeup.py`,
  `gates_madeup.py`, `mkspec_hp6.py`.
- Every compiled source (HEAD row, landed test, new row) passed a clang precheck in an earlier call after its lock
  (`work/pre/*.log`; one landed test, 0x00BEACA0's, is TOOLCHAIN_ONLY, E1). Every vland ran under `timeout 900`. There was one heavy
  job at a time. No sleep, no rm, no git, nothing written in the repo. There is no `__asm` / `naked` / `_emit` in any row or header.
- Departures: see RULINGS_NEEDED Q8.

## Item 1: the made-up-class rows (RHP5-7) -> unit run dir `UNITS/madeup_gen` (15 rows, one unit name per row)
PILOT.md has the counts, the pilot table per gate, the failures by reason and the projection. In short:
- **567 of 877** sit in a class whose header declares the member (text check). **855** are still open (22 are HP5's, already landed).
- The pilot of 50 (21 CGameScriptInterface, then 29 classes; seed 6; frozen before any compile) passed **5 (10%)**, all CGameScriptInterface.
- Scaled under R499-1 inside the generator-ready subset (46 in all): 10 more pass. That is **15 landed-ready**, and every compiled row
  passed every object gate.
- The generator is exhausted at 15 / 855. The rest is split by sub-shape with routes (PILOT.md).
- Rows: 0x00898940, 0x00894AA0, 0x00897630, 0x008986D0, 0x00898840 (CGameScriptInterface), 0x006CEC90 CTCWife, 0x00851860
  CVirtualKeyboard, 0x0099AC90 CDiskFileWin32, 0x009E3940 / 0x009E3970 CPixelFormat, 0x00A0B520 CRenderManagerCore, 0x00B6DAF0
  CEngineWaterRenderer, 0x00B871B0 CEngineScreenEffectDisplacementRenderer, 0x00BDE160 CLocalDetailCacheMap, 0x00BEACA0 CWaterPatchMesh.
  Tests unchanged (self-contained mirrors).

## Item 2: HP5's open rows
- **The six CScriptThing slots (RHP5-9):** I ran pk over HP5's 45 census objects (still current: no source or included header is newer)
  against each self address (`evidence/item2/pk_six.txt`).
  - **0x004AABD0 MsgIsTalkedToBy:** its one copy (0x00DEE2E0) is EQ. It lands as a pick-any self in the NF326 form (0x004AA8D0),
    unit `UNITS/cscriptthing_talkedto`: leaf raw-equal (17 B); strict HEADER_POLICY -> MATCH; pk 0 NEQ; link 0 added.
  - **The other five are not done (stopped for context).** RHP5-9 sends them to port the NEQ census rows first. pk over all 59 copies:
    7 EQ, 52 NEQ. The wrapper's spelling predicts the verdict (`evidence/item2/spelling_v_pk.txt`): `PImp->X(..)` 6 / 6 EQ,
    `PImp.Data->X(..)` 0 / 51 EQ, a local `imp` 1 EQ, other 1 NEQ. The route is to respell the NEQ rows' wrappers to the EQ form and
    regrade each leaf. That is untested: not one row was probed.
- **0x009F36E0 (RHP5-2), unit `UNITS/csurface_dups`:** ported onto engine/CSurface.h in the landed 0x009F3B00 form (`_COPYFROMMEMORY_BODY`
  declares the private PDB member; `_LOCK` + `_LOCK_BODY` + `FABLE_RETAIL_C2DEXTENTSI_INITIALISE`).
  - **Self respelled:** `?CopyFromUnsignedDataToSignedSurface@CSurface@@AAEXPBXABVCPixelFormat@@J@Z` (Ego_r + FableWin).
  - **Body:** unchanged but for `const void*` read through a `const unsigned char*`, and the long pitch cast unsigned for the stride.
  - **Gates:** leaf raw-equal (253 B); strict HEADER_POLICY -> RELOCATION_MATCH.
  - **Lock:** strong NEQ 144 B (leaf-reached) -> pick-any EQ 141 B at 0x009F33E0.
  - **Extra pick-any copies:** C2DExtentsI / CSurfaceLockedRect are NOADDR. GetWidth / GetHeight are NEQ, as at HEAD (Q4).
  - **Tracker:** split closed.
- **GetPixelFormat duplicate (RHP5-3), same unit:** 0x009F40A0's own definition becomes a plain `inline`.
  - Clear's leaf stays raw-equal (120 B), against HP4's earlier measurement of a plain inline.
  - GetPixelFormat goes strong -> pick-any, EQ at 0x009F2F60.
  - No link debt (Q3).
- **Guard:** HEADERS/engine/CSurface.h (add-only, HEADERS.diff 4 lines): `#error` when `FABLE_RETAIL_CSURFACE_LOCK_BODY` is defined
  without `FABLE_RETAIL_C2DEXTENTSI_INITIALISE`.
  - equiv_check over the closure (16 headers, 423 rows), copy v copy: 0 differ. The planted typedef flags 241 rows.
  - The guard control: a TU defining LOCK_BODY alone errors on the new tree and not on HEAD; with INITIALISE it errors on neither
    (`evidence/item2/guard_control.txt`).
  - pin_asserts pinned 0 (all `_AT`).
  - All 4 LOCK_BODY includers (0x009F33E0, 0x009F3B00, 0x009F40A0, 0x009F36E0) define INITIALISE.

## Item 3: the friend units (not started: Q6)
- **0x00A02140 design (RHP5-5, Lock form; UNTESTED, nothing compiled):**
  - An add-only opt-in in engine/CHandleBasedMemoryPool.h's DEFRAG branch puts `__declspec(noinline)` on the private inline
    BeginCritical.
  - The self row defines DEFRAG plus the opt-in. It references the body through the friend `CScopedCritical` (its access level in the header is still to be confirmed), whose inline
    ctor calls BeginCritical, from an nf86 anonymous-namespace helper. It then emits `?BeginCritical@CHandleBasedMemoryPool@@AAE_N_N@Z`
    pick-any.
  - The DEFRAG includers 0x00A02DF0 / 0x00A03A50 do not take the opt-in (equiv 0). Their copies, if emitted, need pk EQ at 0x00A02140.
  - 0x00A02170 (free fastcall stand-in self, binder 0x00A62E40), 0x00A028B0 and the CMovableResourceMemoryPool friend line go in the
    same unit.
- **0x009D52D0 / 0x009D5440 (RHP5-6):** not looked at beyond HP5's notes.

## Gates (all three run dirs)
- **HEAD check at hand-back:** work/inc_head equals the repo's rebuild/include, and every UNITS/*/orig file equals the landed source /
  test.
- **Names:** both new PDB spellings of the hand units are in Ego_r and FableWin (0x009F36E0, 0x004AABD0). No landed row outside the unit
  binds 0x009F36E0's old spelling: its two callers 0x009F37E0 / 0x009F4390 already declare the private PDB signature, and the table
  binds the PDB name (witness 0x009F4390).
- **Strict-leaf:** 0x004AABD0 (the pick-any self) grades MATCH PASS under LANDVERIFY_STRICT_LEAF=1 + STRICT_HEADERS=1.
- **Comment edits:** 0x009F36E0 / 0x009F40A0 had comment-only edits after their gates. They were re-prechecked and regraded
  (strict + non-strict, all PASS), and objcmp v HEAD was rerun (leaf raw-equal, the same DEF deltas). The link / pk / tracker runs used
  the pre-edit objects (same code).
- **Generator reproduction:** the final gen_madeup.py regenerates all 15 madeup_gen rows byte-identically, and the pilot verdicts are
  identical.
- **Grades** (`work/g/*/done.txt`, objects in `work/g`; not handed back):
  - non-strict HEAD and new: all MATCH / RELOCATION_MATCH PASS;
  - strict HEAD v new: no row worse; 004AABD0 and 009F36E0 improve.
- **objcmp2** (`evidence/objcmp/`, `evidence/item2/objcmp/`): every leaf raw-equal. DEF deltas: exactly old self -> PDB self (15 rows),
  plus the reviewed pick-any changes for the three hand units.
- **R499-2, full:** the relocation pairs of all 18 new objects equal HEAD's (`pairs_delta +0/-0`). Every symbol a new object binds at
  an agree_pdb address (dry-run tracker) equals that address's self leaf: 28 equal, 0 differ. 6 targets have no self row (data /
  library) and 39 are not agree_pdb (`evidence/R499_2_full.tsv`, empty = none differ).
- **`??_7` definers (R487-1):** no object of the 18 rows or 3 definers defines any `??_7`, HEAD or new. The planted census object
  (`??_7CScriptThing`) flags (`evidence/vtbl/`).
- **Link** (`evidence/link/`): the 18 rows, the 3 CSurface definers (HEAD / new compiles) and HP5's 45 census objects, one /FORCE set
  each: **HEAD 5 duplicates -> new 1, 0 added**.
  - The one left is `??1CScriptThing` between two census rows (HEAD debt).
  - Cleared: 3 Lock duplicates and the GetPixelFormat duplicate.
  - Control: a duplicate new 0x00898940 and the HEAD 0x009F36E0 object, planted: +2.
- **Tracker** (`evidence/tracker/`, trkpair2 at the current tree, REPO_STABLE): 17 addresses -> agree_pdb (7 rtti_identified, 10 split
  closes). 0 new splits; 0x009F40A0 is unchanged.
- **Census:** old spelling (table + text) and new name (definitions, in-class bodies, self_symbols): `evidence/CENSUS_TEXT.tsv`.
  Census copies with catalog flags: none of the 18 rows or 3 definers has CompilerFlags, and two of HP5's census rows carry flags
  (HP5 built them with them).
- **r449d:** strict HEAD v new on every touched row (above). No new header file, so no static all-rows run.
- **T3** (`evidence/T3_MATCH.tsv`): no line names a unit address in the address or unit column. Two lines name 0x00BDE160 / 0x008986D0
  in reason text only (nf374 0x00BE04F0 / 0x0057C999, about those rows' callee stand-ins); the units do not answer them.
- **Table:** no binder line changes; TABLE_CHANGES.tsv is empty.

## For the coordinator
1. HEADERS/engine/CSurface.h (the guard), then the run dirs `UNITS/madeup_gen` (15), `UNITS/cscriptthing_talkedto` (1),
   `UNITS/csurface_dups` (2; needs the guard header in place; no other header changes). SELF_SYMBOLS.tsv per run dir: 17 symbol
   changes (0x009F40A0 keeps its symbol).
2. CATALOG.tsv: 3 Module relabels (Q7). NAME_FIXES.tsv: 0x009F2F60 (not applied). No descriptive or table lines.
3. **Locks held by HP6 (45)**, release when you say. They are the 18 unit rows; the definers 0x009F33E0 / 0x009F3B00 / 0x009F2F60 and
   0x00DEE2E0; and the generated rows that are held: 0x008A7F60 and the 22 scale compile failures. All 45:
   004379f0 004aabd0 005dad10 00661600 006b0130 006cec90 006d6470 007899e0 00789b00 00789c90 008023c0 008389a0 00851860 00894aa0 00897630 008986d0 00898840 00898940 008a7f60 008fd1b0 00994570 0099ac90 009e3940 009e3970 009f2f60 009f33e0 009f36e0 009f3b00 009f40a0 009fcef0 00a01f80 00a0aa30 00a0b480 00a0b520 00a755c0 00aa4e40 00aa5030 00b5a160 00b6daf0 00b871b0 00b8fad0 00b99670 00bde160 00beaca0 00dee2e0.
