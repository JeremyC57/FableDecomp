# NF508 grouped census (R507-3)

Tool: `tools/gcen508.py <class> <set.txt> <outdir>` over the tpcensus506 class set (rows whose source or test names the class, plus rows
including a rebuild/include header that names it, transitively). Every row whose own text (source or test) names the class is compiled.
Each closure-only source is preprocessed with equiv_check.py's cpp pass (`cpp -P -nostdinc -undef -D_MSC_VER=1310 -D_M_IX86=600 -D_WIN32
-x c++ -I rebuild/include -I <stub> -idirafter rebuild/include`, plus the row's catalog `/D` defines; stub headers in my folder), and the
class's declaration is cut out of the preprocessed text:
- key A (the ruling): every definition / forward declaration of `class|struct <class>` and every out-of-class `<class>::` member
  definition, whitespace-normalised, in preprocessed order;
- key B (wider, reported): every top-level declaration of the preprocessed text that contains the token (derived-class declarations and
  any header inline code naming it join the key). B refines A (a B key determines the A key), so B's representatives include A's.
A row whose preprocessed text has no class token at all is ABSENT (it cannot spell any of the class's symbols).

## Group counts (stated before compiling; tree of 2026-11-29 20:3x)
| class | set rows | naming rows | closure-only | ABSENT | class-present closure rows | groups A | groups B | A list | B list |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| CTCTrapBase (control) | 74 | 71 | 3 | 0 | 3 | 1 | 3 | 72 | 74 |
| CStringAndCageBase (control) | 172 | 34 | 138 | 132 | 6 | 4 | 4 | 38 | 38 |
| CTCNoise | 4,233 | 18 | 4,215 | 4,215 | 0 | 1 | 1 | 19 | 19 |
| CModeStrafe | 3,264 | 24 | 3,240 | 3,240 | 0 | 1 | 1 | 25 | 25 |
| CTCTavernGame | 9,429 | 235 | 9,194 | 9,180 | 14 | 6 | 10 | 241 | 245 |
(With the catalog CompilerFlags added to the key, AF / BF: CTCNoise 71, CModeStrafe 42, CTCTavernGame 55 / 58 groups; not used: an ABSENT
row cannot name the class under any flags.)

The headers that put the ABSENT rows in the class sets name the class only in comments (e.g. CWorld.h:905 and CThingCreatureBase.h:502 for
CModeStrafe: "NF126 opt-in (row 0x008E9850 NCreatureMode::CModeStrafe::...)"), which cpp strips. That is why the class-scoped sets were
9,429 / 4,233 / 3,264 rows and NF507 estimated 7 h / 3.2 h / 2.5 h.

## Sound list (advisor, NF508): what is actually compiled
The control below cannot test "one row per group" (no closure-only row hits), so the census is made sound by construction instead:
naming rows + EVERY class-present closure-only row + one ABSENT representative (`compile_sound.txt`). For the tavern that is
235 + 14 + 1 = 250 rows; CTCNoise 18 + 0 + 1 = 19; CModeStrafe 24 + 0 + 1 = 25. The R507-3 representative lists (A, B) are subsets.

## Control (R507-3): NF507's full 246-row census of V5's landing classes
Run `tools/ctl508.sh t1` (work/ctl_t1/), on ONE tree: HEAD after the coordinator's landing of NF507 Q1 / V5 / P3 (commit ffe0722a1c,
as the coordinator named it; I run no git) plus HP13's 9429ab609e. Content hashes taken at the stamp (work/ctl_t1/tree_hash.txt):
`1267cd36e60c2457836903f9dcf808b23a6bba49` over every file under rebuild/include, `5cd337198ead0768975610a135e26257153198c7` over the
246 control sources, `684b5c8dbc377e9b9bfa067f6e49f979597bfc56` = sha1 of rebuild/build_candidates.ps1. After the run: 0 files under
rebuild/include, rebuild/src/compiled or the catalog newer than the stamp, NOT_COMPILED 0 in every read: SAME_TREE_OK.
Both sides were compiled on that tree (the full 246 incrementally from the content-keyed cache: 8 rows recompiled, the landed V5 rows
among them), so NF507's pre-landing hit list is not compared across trees.

| read | rows compiled | member-pattern hits (Q and U spellings of the two members) | class-wide hits (`@CTCTrapBase@@`, `@CStringAndCageBase@NCameraModes@@`) |
|---|---:|---:|---:|
| full set (NF507's cen_v5small, regenerated: same 246 rows) | 246 | 3 lines | 114 lines over 64 rows |
| R507-3 key A (naming + 1 row per group) | 110 | 3, IDENTICAL | 114, IDENTICAL |
| key B | 112 | 3, IDENTICAL | 114, IDENTICAL |
| sound list | 115 | 3, IDENTICAL | 114, IDENTICAL |

Member hit list (both sides, identical): `0069e2e0 UND ?Update@CStringAndCageBase@NCameraModes@@UAEXXZ`,
`007888b4 DEF ?FrameUpdate@CTCTrapBase@@UAEXXZ`, `008728c0 DEF ?Update@CStringAndCageBase@NCameraModes@@UAEXXZ` (V5 landed: the two
selves now define the U spellings; no row binds a Q spelling). The class-wide lists are in work/ctl_t1/hits_{full,A,B,sound}_c.tsv.

**What the control shows, and what it cannot:** all 64 class-wide hit rows are naming rows; no closure-only row hits on either side. So
the control proves the grouped census misses nothing on this pair, but it cannot exercise "one row per group" (a positive closure-only
hit was never there to find). The 132 ABSENT closure rows of CStringAndCageBase were all compiled in the full set and hit 0 times, as
the ABSENT rule predicts. This is why the U1 census compiles the sound list, not only the representatives.

## The U1 census as run (tools/census508.sh u1, work/cen508_u1; after the Q1 / V5 / P3 landing)
Regrouped on that tree just before compiling (the class sets grew with HP13's landing: CTCNoise 4,242 rows):
| class | set rows | naming | closure-only | ABSENT | class-present | groups A | groups B | sound list |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| CTCTavernGame | 9,429 | 235 | 9,194 | 9,180 | 14 | 6 | 10 | 250 |
| CTCNoise | 4,242 | 18 | 4,224 | 4,224 | 0 | 1 | 1 | 19 |
| CModeStrafe | 3,264 | 24 | 3,240 | 3,240 | 0 | 1 | 1 | 25 |
Union 293 rows, all compiled (cen507 chunk 150, content-keyed cache), NOT_COMPILED 0. Seven files under rebuild/src/compiled changed
during the run (HP13's MiniMap / CEngineLandscapeRenderer rows, 0x0082CD00, 0x00437830 / 0x00437880); none is in any of the three
class sets or names any of the classes, and no header or catalog line changed, so the census holds for the tree at hand-back
(refsx507's reads, which recompute every key, reported 0 not compiled when the batches were finished). Hits (evidence/census/REFS_U1.tsv):
- `?UpdateValues@CTCTavernGame@@QAE_NXZ`: DEF 0x005EA010, UND 0x007D0850 0x007D4410 0x007D5730 0x007D6F70 0x007D8AB0; UAE: none.
- `?OnCreate@CTCNoise@@QAEXXZ`: DEF 0x007498E0; UAE: UND 0x00749810 (the ctor's vftable store).
- `?FrameUpdate@CModeStrafe@NCreatureMode@@QAEXXZ`: DEF 0x008EA220; UAE: none.

## engine/CTCPhysicsBase.h at 4d9a92e37c (HP14, coordinator note)
- U1: **re-keyed.** After the change 2 of the 293 U1 rows (0x005EABC0, 0x005EB590) had no cache entry under their new key; both were
  recompiled (cen507 `u1rk`), and the reread (evidence/census/REFS_U1_rekeyed.tsv) gives hits identical to the pre-change read. The
  U1 census is current for the tree after 4d9a92e37c.
- Control (work/ctl_t1): **not re-keyed.** Its reads are from the tree before 4d9a92e37c (hashes above); 43 of its 246 rows reach the
  changed header and now miss the cache; the coordinator's equiv_check finds 0 preprocessed differences over the 782 rows the header
  reaches, so their objects cannot have changed and the control result stands for the current tree too.
