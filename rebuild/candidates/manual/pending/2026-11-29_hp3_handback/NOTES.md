# HP3 (2026-11-29): header items 1-3, then the booked header work

## Setup
- **Sandbox.** `work/root` holds repo symlinks with `rebuild/include` -> `work/inc_new` (HEAD copy plus the HP3 edits, frozen before the
  final grades: `work/inc_new.frozen.sha1`). `work/root_head` uses `work/inc_head`, an unchanged HEAD copy (checked equal to the repo at
  hand-back).
- **Tools** (`tools/`). HP2's tools, repathed. New: `fncmp.py` (one function v retail at an address, verdict only), `objcmp2.py` /
  `objcmp_g.sh` (objcmp with a separate new leaf for a renamed self), `zs.sh` (VC7.1 /Zs precheck), `link_hp3.sh`, `mkspec_hp3.py`,
  `mkunitsspec_hp3.py`, `mkunits_hp3.py`.
- **Rules kept.**
  - No git, and nothing was written under the repo. pkg/ was not used.
  - No `__asm` / `naked` / `_emit` appears in any new row, test or header (scan clean; HEAD's own 0x0054A510 test, kept only in orig/,
    has an `__asm`).
  - Every grade ran under `timeout 900`. The link DLLs were removed with clean.py, every hand-back file is text, and the hex grep is
    clean.
  - Two departures, both noted here:
    - The whole-catalog equiv_check (cpp only, `timeout 3000`) ran alongside one single-row grade, the link gate and the tracker dry
      run. Never more than one compile job ran.
    - 0x00BF8030's clang precheck fails inside the row itself, identically at HEAD and new, so it is outside D1's toolchain-header case.
      It was cleared by a VC7.1 `/Zs` on both (`evidence/pre_item3b.log`).

## Result
**Items 1-3 are done, except 2 written blockers.** Items 4-5 were not started, apart from the 0x00A02140 analysis (blocker Q5).
- **7 units, 20 landed rows** (`UNITS/`, land_scripted run dirs), on 4 header edits (`HEADERS/`, `HEADERS.diff`):

  | Unit | Rows | Needs header | Ruling |
  |---|---|---|---|
  | profile_volume | 0x0047CFC2, 0x0047CFD3, 0x0054A510, 0x0054A4F0, 0x00621720, 0x00621C80 | none | Q1, Q2 |
  | profile_gamma | 0x00437470, 0x00437490 | none | - |
  | freebuffer | 0x009D5410, 0x009D5BF0 | engine/CBankFileAsyncData.h | - |
  | fogcolour | 0x009897C0 | none | (Q4) |
  | shieldactive | 0x0079DCB0 | engine/CTCPhysicalShieldSpell.h | Q8 (T3 line 412) |
  | worldmap_protected | 0x004FCA50, 0x004FDBC0, 0x004FE030, 0x00507C30 | engine/CWorldMap.h | - |
  | bgtree_private | 0x00BF6530, 0x00BF65B0, 0x00BF8030, 0x00BF8810 | candidates/background_tree_static_lod_compiled.h | Q3 |

- **Held:** 0x00919A30 (Q6: three ICF losers wear its name) and 0x00A02140 (Q5: a 4-row access unit with a `friend` line).
- **No land/ payload:** every row is a landed row in a unit (`land/NONE.txt`).

## Item 1: CUserProfileManager
- **The header body is not wrong.** The same `UseNewProfileValues ? X : Y` body gives both retail forms, depending on the TU's mode
  (`evidence/item1/spelling_variants.tsv`, compiled as a local model plus an nf88 address helper):
  - under `#pragma optimize("s",on)`: GetSoundVolume is EQ at 0x0047CFC2 (17 B), for both the `?:` and the two-return spellings;
  - at /O2: GetCameraSensitivity is EQ at 0x0054A510 (18 B, the `mov al / test al` form). The size pragma makes it NEQ (17 B).
  - 12 /O2 spellings of GetSoundVolume all fail at 0x0047CFC2: the `?:`, two-return, `else`, `!= 0`, `!= false`, `!x` swapped,
    `== 0 ?:`, `(int)`, pointer select and local temp spellings give 18 B, and `== true` gives 17 B with different bytes.
  - 0x0047CFC2 and 0x0047CFD3 are contiguous at odd addresses (size-TU COMDATs, no 16-byte alignment), while 0x0054A510 is aligned
    (a speed TU).
- **Conclusion.** The 4 NEQ copies (0x005FCE60, 0x004A2F10, 0x006286F0, 0x005E78F0) are what VC7.1 /O2 emits for the retail body.
  Retail's own /O2 TUs would have emitted the same 18 B pick-any copies, and its linker kept a size-TU copy. The brief's two-return lead
  does not reach 17 B at /O2. No header body change is made (ruling Q1).
- **GAMMA.** NF493's BYTES_DIFF for 0x00439070 (len 50) came from an unoptimised census object. The /O2 /d2inlT63 objects of
  0x00439070 (NF486 / NF491 caches) have GetGamma EQ at 0x00437470 (18 B). This is re-proven below on fresh grades.


- **The selves.** Each self is ported onto the header class and emits the header body pick-any through an nf88 address helper. That is
  the form every includer's copy already has, so a self no longer lands a strong definition over the includers' pick-any copies
  (R493-1). The rows:
  - 0x0047CFC2 / 0x0047CFD3 use the VOLUME block. `#pragma optimize("s",on)` sits above the include, as in the EQ size-TU includers.
  - 0x0054A510 uses CYLINDER_INPUT (the block of the EQ copy in 0x0085C470).
  - 0x00437470 / 0x00437490 use GAMMA.
  - 0x0054A4F0 uses fable_user_profile.h, whose inline GetMusicVolume cites this COMDAT. No header edit, and no extra symbol.
- **Results.** All 6 selves: new strict MATCH PASS (strict-leaf too); HEAD strict was HEADER_POLICY (0x0054A4F0: MATCH). Every leaf is
  raw-equal HEAD v new; the only symbol change is the strong old self -> the pick-any new name plus a TU-local helper.
- **The definer census** (fresh HEAD grades, catalog flags). These are the 19 rows that name an accessor (no header calls one).
  - pk: the 4 /O2 NEQ copies are already NEQ at HEAD, and the port adds none.
  - The size-TU definers (0x0047D78B, 0x00587847, 0x00589D30, 0x0059E2C7, 0x0059F304, 0x0056F30B) are EQ at 0x0047CFC2 / 0x0047CFD3.
  - 0x00439070's GetGamma / GetHUDAlpha are EQ. 0x0085C470 and 0x006286F0 are EQ at 0x0054A510 / 0x0054A4F0.
  - No definer's leaf calls a copy out of line (pk leafref n). In the fresh 0x005FCE60 object, the only relocations to the copies are in
    `.debug$F`, so the copies are unreferenced emissions.
  - The nearest definer to the kept copies (0x0047CFC2 / 0x0047CFD3) is the size-TU row 0x0047D78B, whose copies are
    EQ. Every /O2 definer sits above it (0x004A2F10, 0x005E78F0, 0x005FCE60, 0x00621720, 0x00621C80, 0x006286F0).
- **New finding, fixed in the unit (Q2, NAME_FIXES).**
  - 0x00621720 / 0x00621C80's local model named the +0x2C / +0xEC accessor GetMusicVolume. It is GetDialogueVolume, and its copy was NEQ
    at 0x0054A4F0: a different function under that name.
  - It is respelled with its members to the PDB names. The leaves are raw-equal, and only the unreferenced copy names change.
  - Their two new copies are Q1-class (18 v 17 B).
- **Old spellings.** No landed caller or table line binds the free `GetCameraSensitivity`, `?Get@T@@QAEMXZ` (the other T::Get rows
  define their own) or `?fn_0054a4f0`; the table already binds every new name at its self (witness 0x0054BBB0).

## Item 2: 0x009D5410 + 0x009D5BF0
- **The header.** engine/CBankFileAsyncData.h takes FABLE_RETAIL_CBANKFILEASYNCDATA_FREEBUFFER_BODY, an add-only opt-in at the end of
  the header. It holds the inline body of the private FreeBuffer, and it includes CMovableResourceMemoryPool.h for FreeResource.
- **0x009D5BF0.** The row-local body is gone; the row defines the opt-in instead. Its object is identical HEAD v new: leaf raw-equal, no
  defined or undefined symbol changes (the earlier pool-header include changes nothing). Strict RELOCATION_MATCH both sides.
- **0x009D5410.** The row is ported onto the header class. FreeBuffer is private, so the row uses HP1's explicit-instantiation access
  device to emit it pick-any.
  - Self: QAE (strong, local model) -> `?FreeBuffer@CBankFileAsyncData@@AAEXXZ` (pick-any).
  - Strict HEADER_POLICY -> RELOCATION_MATCH PASS (strict-leaf too); leaf raw-equal.
  - The link set shows 0 duplicates (NF493's LNK4006 came from the strong AAE self).

## Item 3
- **0x009897C0** is defined on engine/CShaderRenderManager.h, which already declares the private UpdateFogColour. No header edit.
  - The four-float CRGBFloatColour constructor gives the retail 99 B. A class copy of FogColour gives 92 B (DIFFER, superseded); both are
    in `work/exp3`.
  - Strict MATCH -> MATCH, leaf raw-equal. The test links the row object, so it now models the class and makes main a friend.
  - One extra pick-any copy, the inline `??0CRGBFloatColour@@QAE@MMMM@Z` (NOADDR, Q4).
- **0x0079DCB0** uses an add-only opt-in in CTCPhysicalShieldSpell.h's retail branch (FABLE_RETAIL_CTCPHYSICALSHIELDSPELL_ISSHIELDACTIVE,
  a declaration). The row defines IsShieldActive on the header class: strict HEADER_POLICY -> MATCH PASS, leaf raw-equal.
- **0x0054A4F0** is in item 1 (no opt-in needed).
- **NF495 R491-1, CWorldMap.** CWorldMap.h takes the add-only nested opt-in FABLE_RETAIL_CWORLDMAP_LOADFROMFILE_PROTECTED, a
  `protected:` / `public:` pair around each of the three declarations.
  - The binder 0x00507C30 defines it, and its 3 UND spellings go QAE -> IAE.
  - The 3 selves flip access in their own local models.
  - Every leaf is raw-equal. The binder stays strict RELOCATION_MATCH; the selves are HEADER_POLICY both sides (unchanged local-model
    debt), MATCH / RELOCATION_MATCH non-strict.
  - Left out: LoadAllLoadableGlobalThingsFromSingleFile 0x004FE2A0 is IAE in the PDB too, but its line is not in NF495's list
    (NAME_FIXES, follow-up).
- **NF495 R491-1, background tree.** candidates/background_tree_static_lod_compiled.h takes FABLE_RETAIL_BACKGROUND_TREE_LOADTASKS_PRIVATE.
  The old declarations sit under `#else`. The new branch is private and takes the LOD argument as `long`: the header spelled it
  `unsigned long`, so 0x00BF8810 called an unrecorded `QAE_NK`.
  - 14 asserts after the edit are pinned (pin_asserts; a rerun pins 0).
  - The selves 0x00BF6530 / 0x00BF65B0 and the local-model binder 0x00BF8030 flip access. The binder 0x00BF8810 defines the opt-in, and
    its test stubs follow.
  - 0x00BF8810 is a landed DIFFER (behaviour) row: DIFFER(794v912) PASS both sides, leaf raw-equal (Q3).
- **Blockers.** NF494's 0x00919A30 (Q6), and NF491's 9 header-edit lines (Q7, a blocker per line).
- **Tests.** The tests of the access-flipped selves are self-contained mirrors and stay unchanged (Q9). The two tests that link the row
  object were changed.

## Gates
- **Grades.** Each row was graded at HEAD (non-strict; strict) and new (strict; non-strict where strict stops at HEADER_POLICY), plus
  strict-leaf for the 7 pick-any selves (`work/g*`, final `work/gF`).
  - Every final grade is on the frozen tree; all PASS. The verdict per row is in VERDICTS.tsv.
  - The superseded first tries are kept: 0x009897C0 DIFFER(92v99) and a test LINK_FAIL; 0x00BF8810 test LINK_FAIL before its test
    change.
- **objcmp HEAD v new** (`evidence/item*/objcmp`; rerun on the final frozen-tree objects, `evidence/objcmp_final`, identical): every
  leaf is raw-equal. The symbol-table changes are exactly the ones listed above.
- **Relocation pairs** (the tracker spec, `mkspec_hp3.py`): identical HEAD v new for every self. Only the binders 0x00507C30 /
  0x00BF8030 change, and only in the respelled names, with the same targets.
- **pk** (`evidence/pk`, HEAD v new): no new NEQ except the two Q1-class copies in 0x00621720 / 0x00621C80, which replace the
  different-function copy.
- **Link** (`evidence/link`, /FORCE, HEAD set v NEW set). The profile set has 25 objects: 8 rows + 17 unchanged definers.

  | Set | HEAD dups | NEW dups |
  |---|---:|---:|
  | profile (25 objects) | 2 | 0 |
  | freebuffer | 0 | 0 |
  | item3 | 0 | 0 |
  | whole (37 objects) | 2 | 0 |
  | control (planted second strong 0x009897C0) | - | +1 |

  The 2 HEAD duplicates are existing debt between selves: `?Get@T@@QAEMXZ` (0x00437470 v 0x00437490) and the free
  `GetCameraSensitivity` (0x0054A510 v 0x0047CFC2). Both go.
- **Tracker dry run** (`work/trk/hp3.*`, 20 units + 6 relabels): **0 new splits**, 8 splits closed, 6 lines agree_unverified ->
  agree_pdb, REPO_STABLE.
  - Closed: 0x00437470, 0x00437490, 0x0047CFC2, 0x0047CFD3, 0x0054A4F0, 0x0054A510, 0x0079DCB0, 0x009897C0.
- **pin_asserts:** 14 pinned (background tree); a rerun pins 0.
- **T3.** No line names a unit address in column 2 or the unit column, except **line 412** (nf296 0x0079DCB0), which the shieldactive
  unit answers (Q8). Lines 1809 (nf314) and 3405 (nf374) name unit addresses only in their reason text, so they are not reserved.
- **equiv_check** (copy v copy, inc_head v inc_new, the whole catalog): **0 of 57,425 rows differ** (`evidence/equiv/equiv_head_v_new.tsv`).
  - Control: a planted typedef at the top of each of the 4 headers, checked over their include closure (416 rows,
    `work/closure_rows.txt`). It flagged **275 rows, including all 258 direct includers** (`evidence/equiv/equiv_control.tsv`).
  - So no landed row's input changes. Only the 20 unit rows change, and each one was compared HEAD v new above.

## For the coordinator
1. **Order.**
   1. Land the 4 HEADERS/ first: the freebuffer, shieldactive, worldmap_protected and bgtree_private units need their opt-ins.
   2. Then the 7 units with land_scripted. profile_volume waits on Q1 / Q2, and bgtree_private on Q3.
2. **Catalog** (CATALOG.tsv): 6 relabels and their file renames, 0x0079DCB0's Module, and 8 changed tests (from each unit's tests/). The
   PassPatterns are unchanged.
3. **Self symbols:** take them from each unit's SELF_SYMBOLS.tsv (14 change).
4. **Locks.** HP3 holds the 20 unit rows; release them (`lock.sh HP3 <a> release`) before land_scripted.
   The definer locks are released.
5. **T3:** close line 412 with the shieldactive landing.

## Item 4 leads (not started; no edits)
- 0x00A02140: see Q5 (the unit is 4 rows plus a `friend` line).
- The rest of item 4 was not reached: 0x0042D9E0 / the CScriptGameResourceObjectBase and MakeOne duplicates, engine/CVolume.h, and the
  R495-3 friend pair.
