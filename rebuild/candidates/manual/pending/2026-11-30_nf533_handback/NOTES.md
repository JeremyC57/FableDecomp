# NF533 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF533 (A). Lock owner NF533.
Tools: NF531's tools/, hptools/, tracker/, hp18tools/ copied (agentNF531 -> agentNF533, W501_OWNER NF533). New: tools/screen533.py (klass >= "CF"
screen with the NF531 / NF532 exclusions and a sibling-include column), tools/sib533.py (strict siblings: header included with no
`#define <Class>` carrier and `<Class>::` defined; the row's own model form), tools/shape533.py (the self -> PDB change shape),
tools/gen533p.py (the CPlayer carrier respell), tools/edit533.py (exact-once replacement specs -> rows/ + orig/; the specs are in
work/spec2/), tools/undiff533.sh (llvm-nm defined / undefined HEAD v new), tools/cen533.py (sources census of the new and old self
spellings), tools/job_post533.sh (STRICT=0 vland HEAD v new + name_gate), tools/job_trk533.sh, tools/fin533.py (fin531 with the STRICT=0
grade as the status and NF533 stamps). tools/lockpre491.sh still locks as NF530: not used (lock.sh NF533 called directly).

## HEAD
Start: ref file 4dcead7a1b. base1 tracker (work/trk/base1, REPO_STABLE, agree_pdb 32,134) used for the screen and the grades.
Coordinator "HEAD moved" -> d396bf7787 (NF531 landed 14 rows). Re-check: every orig/ file of C1 / C2 cmp-equal to the tree; no rebuild/include
file newer than base1. base2 tracker read agree_pdb 32,159 with the ref at d396bf7787, where the coordinator stated 32,148: the working tree
was ahead of that ref (NF532's landing was being written). Second "HEAD moved" -> 25fd5af672 (NF532 landed 8 rows, agree_pdb 32,156): none of my
rows names its changed rows; orig/ cmp-equal again, no include / oracle file newer than base2. base3 tracker on that tree reads 32,156 (=
coordinator); the final compares (u3_C1, u3_C2) ran against base3. At hand-back the ref reads 5c7808cba6; orig/, include and oracles are
unchanged since base3 (cmp / find -newer), so the compares stand; apply_table --dry re-ran on it. The coordinator's correction 4 (pick-any copies becoming comparable): none of the new selfs is defined by any
other landed source (census), and no batch object emits a vftable (llvm-nm, 0 `??_7` definitions in 24 + 2 new objects: correction 3).

## Screen (item 1 selector)
evidence/screen533.tsv: 452 P6 / P4 rows with klass >= "CF" and t3 empty; 363 pass. evidence/sib533.tsv: the plain "includes engine/<Class>.h"
count is mostly `#define <Class> <Class>Pdb` carriers (advisor); the strict form shows the P6 pool is 212 row-local models + 11 carriers.
The largest qualifying family was CPlayer (12), whose 9 Init/Uninit mode rows already sit on the header through a carrier, with a landed
sibling in the PDB spelling in the same carrier form (0x00635B30, agentNF16).

## Batch C1 (item 1, 9 rows): CPlayer mode handlers -- GATED, ready subject to RULINGS_NEEDED NF533-1
- Recipe (the 0x00635B30 form): `typedef long EPlayerMode;` -> `#include "engine/EPlayerMode.h"` and the self under `private:`, `// Leaf:`
  set (added where missing). Nothing else in the rows changes: llvm-nm undefined sets HEAD = new 9/9; the defined set changes only by the self.
- Probe 0x00633F10 (and 0x00633CB0): strict vland HEADER_POLICY both sides (identical SHARED_HEADER_AVAILABLE warnings), STRICT=0
  RELOCATION_MATCH PASS both; leaf raw-equal.
- Gates: vland STRICT=0 HEAD = new RELOCATION_MATCH 9/9; strict HEADER_POLICY both with identical warnings 9/9 (not worse); leaf raw-equal
  9/9; .drectve equal 9/9; pk --leaf --addrs source_a=yes 9/9, 0 NEQ (the leaf / reach copies are the EQ LowerBound copies HEAD has too);
  name_gate FAIL(n) -> FAIL(n-1) 9/9 (no worse; the self now PASSes); layout SAME 9/9 (sizeof 556); table: the rows witness 7 lines, all
  re-derive (evidence/table_rederive.txt), TABLE / HAND empty, apply_table --dry misses 0, multi 21 = 21; census: no other definer of the
  new spellings, the old spellings only in the rows' own self_symbols lines.
- Definer link: run 1 (eleven rows) unit +2 as stated (0x00633BF0 / 0x00633CB0 pick-any GetCurrentMode v the landed strong 0x00633BE0) ->
  those two moved to held_rows/C1h; run 2 (nine): unit 0, control exactly +1 (planted strong InitModeBoastUI). EXPECT files first.
- Tracker base2 v u_C1 and base3 v u3_C1 (REPO_STABLE): 9 SPLIT_CLOSED split_fixable (2) -> agree_pdb (1); 0 NEW_SPLIT; agree_pdb +9
  (32,156 -> 32,165 on base3). As stated. Inline-body census: no other landed source or header defines any of the nine selfs.
- NF533-1 cites against itself NAME_FIXES_QUEUE land1123nf286, which calls this change T3 for the two ActiveMode rows.
- Witnesses: 0x0121AF20 (the PlayerModeInfo dynamic initialiser) already binds every new spelling; no slot or table change.

## Batch C2 (item 2, 13 rows) -- GATED, ready subject to RULINGS_NEEDED NF533-3 (layout) and NF533-4 (0x009F2310)
Fifteen rows were graded together; the inline-body census (advisor, coordinator correction 4) then held 0x0050EF30 and 0x00A5C5C0
(held_rows/C2h, HOLDS.tsv): other landed objects define those selfs inline in row-local classes and emit pick-any copies (OverlappingArea:
ten objects, four NEQ at 0x0050EF30; SetCapacity: 0x00A5C570, EQ); the link with them in X read +2. The lines below describe the fifteen
where they say so; the thirteen are the hand-back.
- 10 CThingFilter operator() rows ported onto their engine/CThingFilter_<X>.h (opt-ins where the class is guarded: CanBeUsedAsCover PASS27,
  CanCollideWithThing PASS29, IsWithinArea EXPLOSION_HITS_PASS29, OverlappingArea MINIMAP_AREA_FILTER_PASS31): `T*` -> `const T&`, const,
  `->` -> `.`, members by their header names; row-local vtable models' called slots read `const` (vtable calls: no symbol). 0x0050EF30 also
  respells its callee GetBoundingInfo to the PDB self of 0x006AF640 (`QBEXAAVC3DVector@@AAM@Z`, agree_pdb; the pair is already in the table
  under witness 0x006A7050, NF517). The old pointer stand-in spelling has no table line but six other landed rows still declare it
  (0x00815200 0x006698D0 0x00669110 0x009175E0 0x00917A10 0x00917520: FOLLOWUPS F533-5). 0x0050EF30 is held (above).
- 0x0090C870 CThingFilter_IsValidGossipee ctor on its header (default branch); 0x00A422C0 CPlane::GetIntersectionWithLine (FABLE_RETAIL_CPLANE_LINE,
  out-param pointer); 0x00A5C5C0 CSimpleMemoryPool::SetCapacity(unsigned long) (FABLE_RETAIL_CSIMPLEMEMORYPOOL); 0x00A66B60
  CMouse::GetEventFromStore const protected (FABLE_RETAIL_CMOUSE, the landed 0x00A66B70 include set); 0x009F2310 ~CMemoryAllocator protected
  (R522-7 access respell in the row-local model; the self row, not a binder, so not R523-1).
- Gates: vland STRICT=0 HEAD = new 15/15 (MATCH x6, RELOCATION_MATCH x9); strict: no new warning in any row, one SHARED_HEADER warning fewer
  in 14 (HEADER_POLICY -> MATCH / RELOCATION_MATCH PASS for 0x00A422C0 / 0x00A5C5C0 / 0x00A66B60); leaf raw-equal 15/15; .drectve equal 15/15;
  pk source_a=yes 15/15, 0 NEQ; gained: only NOADDR pick-any inline helpers (CThing::GetPhysicsTC const, the row-local GetTC const forms;
  leaf n reach n, R524-1; none of those names is in reloc_bindings.tsv: coordinator GOTCHA of 25fd5af672); name_gate improves 15/15 (3 to
  PASS); link run 1 (witnesses only) unit 0, control +1; link run 2 (thirteen rows, X = witnesses + the eleven census objects) unit 0, control
  exactly +1 (planted strong HasPhysicsMesh), the two pre-existing X-only _M_insert_overflow duplicates unchanged; table: every witnessed
  line re-derives, TABLE / HAND empty, apply_table --dry misses 0, multi 21 = 21.
- Layout (tools/layout523.py): SAME x4; the CThingFilter rows differ in member names / const and the header's empty std::unary_function base
  only (sizeof and offsets equal); CSimpleMemoryPool 12 -> 28 and CMouse 1 -> 0x3414: truncated HEAD views grown to the header's asserted
  size, the touched offsets (+0x08; +0x04 with 0x34 strides) unchanged (NF531-2).
- Tracker base2 v u_C2 (fifteen): 15 SPLIT_CLOSED, 0 NEW_SPLIT, agree_pdb +15, as stated (evidence/tracker/trkdiff_d396bf7787.*). Final base3 v
  u3_C2 (thirteen): 13 SPLIT_CLOSED split_fixable (2) -> agree_pdb (1); 0 NEW_SPLIT; agree_pdb 32,156 -> 32,169. As stated (tracker/EXPECT_trk.txt).
- Census (evidence/census.txt): out-of-line definers none; in-class inline bodies only the two held selfs.

## Held / not taken
- held_rows/C1h: 0x00633BF0, 0x00633CB0 (HOLDS.tsv, F533-1). held_rows/C2h: 0x0050EF30, 0x00A5C5C0 (HOLDS.tsv, F533-4).
- 16 no-header filter rows: probe 0x006A7960 proves the bytes; the respell is a ruling question (NF533-2) or header-lane work (F533-2).
- The rest of P6 (row-local models of header classes) and the P4 class moves need retail header branches with large prerequisites: P5a
  ports (FAMILY_YIELD). The 47 different-name rows not started (coordinator correction 2).
- Stop rule met: the full batch C2 ports 13 (< 15) after the census holds (12 if NF533-4 refuses 0x009F2310). Naming-only yield in this half
  of the pool is near zero without a ruling (NF533-2 would release 16 rows) or header-lane / P5a work.

## T3 / queues
No T3_PORT_QUEUE line names any batch row, held row or the callee targets 0x006AF640 / 0x00633BE0 (T3_PULL.tsv header only).
NAME_FIXES_QUEUE land1123nf286 (0x00633BF0 / 0x00633CB0) stays (held).
