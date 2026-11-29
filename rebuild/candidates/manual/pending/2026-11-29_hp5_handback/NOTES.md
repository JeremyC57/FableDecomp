# HP5 (2026-11-29): CVolume.h's nine rows, the CSurface pair, the made-up-class pilot

## Setup
- Sandbox: `work/root` (repo symlinks, `rebuild/include` -> `work/inc_new`), `work/root_head` (-> `work/inc_head`, HEAD's include tree,
  which already had HP4's engine/CVolume.h: the coordinator landed it at 12:09 with the 6-row cvolume_header unit). `inc_head` still
  equals the repo's rebuild/include at hand-back. Tools: HP4's (repathed), plus `gen_cscriptthing.py`, `mkspec_hp5.py`,
  `mkunit_hp5.py`, `link_hp5{,_final,_census}.sh`, `hdrpolicy_rows.py`, `closure.py`, `defsyms.py`, `class_table.py`.
- **Departures (Q8):** one call ran `rm -rf "$S/.../tools/D:\Documents\FableTLC"` (a variable path; the dir did not exist, nothing was
  removed); one call contained `sleep 0`; 0x009F36E0 was locked for a look and released (no compile).
- Prechecks (`evidence/pre/`): every HEAD source and test passed before its lock and grades. Two exceptions (Q8): the 0x00A67DA0
  variant was sed-edited in the call that launched its compile, and `rows/00a673e0.cpp` / `rows/00a67da0.cpp` gained comment
  blocks after their precheck and were graded so. All 46 final rows re-pass the precheck now (`pre_final_rows.log`). No `__asm` /
  `naked` / `_emit` anywhere.
- **HEAD moved during the pass** (73564ffdf8, NF499's 42 rows): none of them is in my 46. The include tree and all 46 landed sources still
  equal my HEAD copies, and the tracker dry run was rerun at the new HEAD (`evidence/tracker/hp5f*`).
- **NF499 overlap:** 0x00A674B0 is a SCREEN_BE member_rename row (the brief assigns it here; its lock was free). 0x009F36E0 and 0x009D5440
  are NF499 member_rename rows: left alone (Q2, Q6).

## Item 1: engine/CVolume.h's nine rows (RHP4-4) -> unit `cvolume_rows9`
- **Header (add-only, HEADERS/engine/CVolume.h):** new opt-ins, none defined by any landed includer:
  `_LIFETIME` (Uninitialise, InitialiseFromVolumeTextureMipmap, GetByteLength, Sizeof, protected ReleaseVolume: declarations),
  `_CTORS` (CVolume(IDirect3DVolume9*), the copy ctor, `const CVolume& operator=`: a TU defining it loses the implicit default ctor),
  `_DTOR_BODY` (forceinline `~CVolume() { Uninitialise(1); }`), `_RELEASEVOLUME_BODY`, `_SIZEOF_BODY` (the bodies 0x00A67770 expanded).
  Spellings Ego_r + FableWin (the IDirect3DVolume9 ctor FableWin only, already the landed self). The 3 unpinned asserts moved, so
  pin_asserts respelled them `FABLE_STATIC_ASSERT_AT(86/87/88, ...)` (the only edited lines).
- **Rows:** every local CVolume / D3D model dropped for the header; members are the PDB `PD3DVolume`.
  - 0x009FCCF0 ~CVolume (out of line), 0x00A67460 Uninitialise, 0x00A67770: symbols unchanged.
  - 0x009FCD10 `??_G`: `_DTOR_BODY`; the scaffolding `new CVolume` now 8 B (Q4).
  - 0x00A673E0 / 0x00A67DA0 ctors: `_DTOR_BODY` measured against declared-only: the ctor-emitted `??_GCVolume` copy goes NEQ (30 B)
    -> EQ at 0x009FCD10 (45 B); UND + `?Uninitialise@CVolume@@QAEX_N@Z` (0x00A67460 defines it).
  - 0x00A67420 ReleaseVolume: emits the header body pick-any (nf88 never-instantiated derived class, the member is protected): strong
    -> pick-any. That removes the HEAD whole-set duplicate with 0x00A67770's EQ pick-any copy.
  - 0x00A674B0: respelled `?GetDimensions@CVolume@@QBE?AVC3DExtentsI@@XZ` (HP4 NAME_FIXES, both PDB sets; forced by the header's inline);
    nf86 address-of helper, strong -> pick-any. Closes its split (Q1).
  - 0x00A67730: respelled `??4CVolume@@QAEABV0@ABV0@@Z` (both PDB sets; the header carries the PDB signature; no binder) (Q1).
- **Gates:** HEAD strict HEADER_POLICY on all 9 -> new strict PASS (MATCH / RELOCATION_MATCH); strict-leaf PASS for 0x00A67420,
  0x00A674B0 (and HP4's 0x00A67410 / 0x00A677D0 / 0x00A67480). objcmp HEAD v final (`evidence/item1/objcmp_final/`): every leaf
  raw-equal; symbol deltas exactly as above. HP4's 6 landed rows regraded on the new header: strict PASS, only `?A0x` helper hashes differ.

## Item 2: the CSurface pair (RHP4-5) -> unit `csurface_lock` (0x009F33E0, 0x009F40A0, 0x009F3B00)
- **RHP3-1 test:** none of the 4 rows has catalog flags, so "the owner's flags" is the default build; the copy is leaf-reached from
  both callers (pk reach y), so RHP3-1's second condition cannot hold. Not a mode difference.
- **Isolating compile** (the owner itself on a header Lock body): 135 B with the default header C2DExtentsI, **141 B EQ** with the landed
  opt-in `FABLE_RETAIL_C2DEXTENTSI_INITIALISE` (the owner's own (x, y)-through-Initialise spelling, the opt-in's comment names
  0x009F33E0). So the cause was the C2DExtentsI model. C2DExtentsI.h is not edited.
- **Header (add-only, HEADERS/engine/CSurface.h):** `FABLE_RETAIL_CSURFACE_LOCK_BODY`: the owner's body verbatim, noinline inline.
- **Rows:** the owner on the header (`_LOCK`, `_BITMAP`, `_DIMENSIONS_INLINE`, `_LOCK_BODY`, nf86 helper), strong -> pick-any; both
  callers drop their same-TU strong copies for the header body. All three take `FABLE_RETAIL_C2DEXTENTSI_INITIALISE`.
- **Gates:** leaves raw-equal (141 / 120 / 664 B); HEAD strict: owner HEADER_POLICY -> MATCH, callers RELOCATION_MATCH both;
  strict-leaf PASS for the owner. pk: the callers' Lock copies NEQ (124 / 135 B) -> EQ 141 B; extra pick-any C2DExtentsI copies NOADDR
  (the owner's HEAD object already emits them; RHP1-3). No Option S needed.
- **Left:** two whole-set duplicates. `?Lock@CSurface` with 0x009F36E0 (Q2). `?GetPixelFormat@CSurface` 0x009F40A0 strong v 0x009F3B00
  pick-any: a noinline-inline body measured, which made Clear NEQ (Q3); reverted, not in HEADERS.

## Item 3: made-up-class rows (packages 3 / 9)
- **Set:** SCREEN_BE self_madeup (755) + class_move (122) = 877 addresses, 445 real classes (scope of the PDB spelling).
  `evidence/item3/CLASS_TABLE.tsv` gives per class: count, header exists, addresses the header names, T3 hits, self stand-ins.
  779 of 877 are in classes with an engine header; 316 addresses are named in their header.
- **Pilot, unit `cscriptthing_slots` (22 addresses landed-ready, 6 held; the made-up class `S`):** engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT) already
  declares all 78 slots with their addresses, so no header edit. `tools/gen_cscriptthing.py` checks each HEAD row's shape (pointee at +4,
  null -> 0, the same slot number as the header) and writes the NF320 0x004AAF40 form. 28 / 28 shape-checked.
  - Gates: leaf raw-equal (all 28); HEAD strict HEADER_POLICY (GENERIC_STRUCT `S`) -> MATCH; DEF delta only old self (strong) -> new self
    (strong); UND / bodies unchanged; no table binder targets these addresses; no T3 line; tests unchanged (self-contained mirrors).
  - **New-name census (advisor):** 45 landed NScript rows define in-TU `inline` CScriptThing wrappers. Census compiles of all 45 at HEAD, with
    catalog flags (`work/census`, `evidence/census_new_names.txt`): 44 objects emit pick-any copies of 6 of the 28 names (MsgIsHitBy 26,
    MsgIsKilledBy 21, MsgIsUsedBy 6, MsgExpressionPerformedTo 4, MsgIsTalkedToBy 1, MsgIsHitByWithProjectileWeapon 1). A strong self over
    them is R493-1 / R495-1 debt, so **0x004AAAF0, 0x004AAB10, 0x004AAB30, 0x004AABB0, 0x004AABD0, 0x004AABF0 are held** (built and graded
    MATCH; rows in `evidence/item3/held6/`; Q9). No copy of the other 22 names, or of the new CVolume spellings, in any landed source.
  - Two sources: all 30 new self symbols are in both Ego_r and FableWin (`evidence/pdbcheck_30.tsv`).
  - **Makes ready: 22 addresses, all directly agree_pdb** (rtti_identified -> agree_pdb). Of the whole-set `?M@S@@...` duplicates among
    these rows, 23 -> 4 are left; the 4 are among the held six's HEAD objects.
- **Items 3 and 4 stopped for context, not because they were complete.** CGameScriptInterface (21) was identified as the next scripted group
  but not attempted.
- **Next groups:** they need row rewrites, not header work (Q7). CGameScriptThing (39): only 5 real-branch slot opt-ins exist; the rows
  reach through CThingNative / PointerView stand-ins. CGameScriptInterface (21): every address is declared in the header; the rows'
  `CGameScriptInterfaceMethods` subclass becomes the class itself. CPlayer (24), CTCHeroStats (17), CPlayerGui (16): `_Methods` stand-ins.

## Item 4: the friend units (analysis only; Q5, Q6)
- 0x00A02140: the DEFRAG branch of engine/CHandleBasedMemoryPool.h defines BeginCritical / EndCritical as private inline bodies (CriticalSection
  +0x44C, the self's layout). The self cannot define them out of line on that branch, and the nf88 helper cannot reach a private member,
  so the unit needs a body opt-in (decl-only) or Option S with the pool TU, before the `friend class CMovableResourceMemoryPool;` line.
- 0x009D52D0: its table binder 0x009D5440 (`QAE_N_N` witness) is an NF499 member_rename row, so the AAE respell is held for coordination.
- 0x008F5FA0: RESEARCH_HOLDS.tsv.

## Gates (all units)
- **Strict grades** (`evidence/grades/`): HEAD v new as above; every final grade PASS. Final CVolume grades are on the frozen headers
  (`evidence/inc_new.frozen.sha1` = HEADERS/).
- **r449d static** (the grader's own check): over all 57,422 landed sources, inc_head v inc_new: **0 rows differ** (no new header file).
  Over the 40 new row texts: 0 warnings (HEAD: 10 rows SHARED_HEADER_AVAILABLE, 28 GENERIC_STRUCT, 2 none) (`evidence/r449d/`).
- **equiv_check** over the includer closure of CVolume.h + CSurface.h (17 headers, 429 rows), copy v copy: **0 differ**; planted
  `typedef` at the top of both headers: 289 lines, 247 rows flagged (`evidence/equiv/`).
- **pin_asserts:** 3 pinned (CVolume.h); CSurface.h 0 (all `_AT`).
- **pk** HEAD v new (`evidence/pk_final/`): NEQ copies 5 -> 0 new; the 2 left (0x009F3B00's GetWidth / GetHeight at 0x00415BD0 / BF0) are
  unchanged HEAD copies.
- **Link, final** (`evidence/link_census/`): the 40 unit rows new + the held six's HEAD objects + definers + the 44 census objects, both
  sets: **HEAD 29 duplicates -> new 7, 0 added** (left: GetPixelFormat Q3, Lock 0x009F36E0 Q2, 4 `?M@S@@QAEDH@Z` among the held six,
  1 `??1CScriptThing` among the census rows, all HEAD debt). Control: the new 0x004AAAF0 (strong MsgIsKilledBy) planted adds 1 against
  a census copy, the R493-1 collision the hold avoids. Binaries are in `work/linkbin/`, not handed back.
- **Link, earlier** (`evidence/link_final/`, 28-row CScriptThing set, no census objects): 46 rows + definers 0x009F2DC0 and 0x009F36E0 (census compiles: the definer census, `defsyms.py`, found
  only 0x009F2DC0 as a self definer; 0x009F36E0 is a known Lock definer): **HEAD 28 duplicates -> new 2, 0 added**; control (two HEAD
  `?M@S@@QAEDXZ` objects planted) +1. Per unit: cvolume 1 -> 0, csurface 4 -> 2, cscriptthing 23 -> 0.
- **Tracker dry run**, rerun at the new HEAD after 73564ffdf8 (spec: the 34 changed rows of the 3 units; REPO_STABLE): **0 new
  splits**; 1 split closed (0x00A674B0); 24 addresses -> agree_pdb (22 rtti_identified, 0x00A674B0, 0x00A67730)
  (`evidence/tracker/hp5f*`; the earlier 28-row run is `hp5*`).
- **T3:** no T3 line names any of the 46 addresses (address column, unit column or a whitespace token): none to answer.
- **Table:** no binder line changes (0x009FD9B0 already binds the new GetDimensions spelling; no binder of the others). TABLE_CHANGES empty.
- **Census copies with catalog flags:** none of the 46 rows or 2 definers has CompilerFlags.

## For the coordinator
1. HEADERS/ (engine/CVolume.h, engine/CSurface.h; HEADERS.diff: add-only + 3 pinned asserts), then the units (UNITS/): `cvolume_rows9`
   (9 rows), `csurface_lock` (3), `cscriptthing_slots` (22). SELF_SYMBOLS.tsv per unit: 24 symbol changes (22 + 0x00A674B0 + 0x00A67730).
2. No catalog, descriptive or table changes.
3. **Locks held by HP5** (release when you say): 0x009FCCF0, 0x009FCD10, 0x00A673E0, 0x00A67420, 0x00A67460, 0x00A674B0, 0x00A67730,
   0x00A67770, 0x00A67DA0, 0x00A67410, 0x00A677D0, 0x00A67860, 0x00A67950, 0x00A67A20, 0x00A67480, 0x009F40A0, 0x009F3B00, 0x009F33E0,
   0x009F2F60, and the 28 in `work/cst_addrs.txt` (0x004AAA70 ... 0x004AB110; the six held ones included). 0x009F2F60 was locked but not changed (Q3).
