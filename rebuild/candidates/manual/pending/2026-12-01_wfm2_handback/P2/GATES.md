# wfm2 pool 2: gates per row (finisher P2, 2026-12-01)

All grades are the stock `vland.py` (no `--land`), non-strict and strict (`LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1
LANDVERIFY_STRICT_RELOCS=1`), on payloads built from `rows/<addr>.cpp` + `tests/<addr>_test.cpp` (`work/tools/mk.py`, the
mk_recheck_payload.py form; oracle cut from Fable.exe at the BOUNDS_FIX length, kept in `work/pay/<addr>/`). `$S/LANDING_IN_PROGRESS`
was absent before and after every grade. name_gate ran with `S` pointed at `work/ngS` (its oracle glob and scratch), `--test`,
`--descriptive DESCRIPTIVE.tsv`. pk_all ran on the strict object with `--leaf=<self> --row-length=<n> --tsv`. The definer check is
`work/tools/definer.py`: every external definition of the strict object with its COMDAT selection; strong (non-COMDAT or nodup)
definitions other than the leaf are looked up in self_symbols.tsv and reloc_bindings.tsv. Its planted control was 0x00E70460 as
returned: expected at least the three strong Allocs of the 2026-11-27 ESCALATE, found 6 strong (3 Allocs bound at 0x00E75590 /
0x00CDEFB0 / 0x00E16D10, plus GetParentScript / Init / OnPredicateFail of CWB_Guard1); output in
`work/pay/00e70460/definer_asreturned_control.txt`, from a fresh compile of `work/orig/00e70460_asreturned.cpp`).
Behaviour controls (`work/tools/ctl.sh`): one token of the pasted row body is changed in the TEST text only and the grade must turn
`RELOCATION_MATCH FAIL`. Logs: `work/pay/<addr>/{vland_ns.log,vland_strict.log,name_gate.txt,pk.tsv,definer.txt,ctl/controls.txt,
flagprobes.txt,srcprobes.txt}`. `work/` is evidence for the coordinator and holds objects and oracles: it is not part of a commit.

| address | non-strict | strict | test | name_gate | pk_all (strict object) | strong defs other than leaf | verdict |
|---|---|---|---|---|---|---|---|
| 00a6cc10 | RELOCATION_MATCH | RELOCATION_MATCH | PASS | PASS | 7 EQ, 60 NOADDR (all n/n) | 0 | ready |
| 00a79b30 | RELOCATION_MATCH | RELOCATION_MATCH | PASS | FAIL (2) | 18 EQ, 2 EQ_AMBIG, 69 NOADDR (all n/n) | 0 | held |
| 00ab4bb0 | RELOCATION_MATCH | RELOCATION_MATCH | PASS | PASS | 7 NOADDR (all n/n) | 0 | ready |
| 00b4ef80 | RELOCATION_MATCH | RELOCATION_MATCH | PASS | PASS | 2 EQ, 10 NOADDR (all n/n) | 0 | ready |
| 00c0af90 | RELOCATION_MATCH | RELOCATION_MATCH | PASS | FAIL (2) | 2 NOADDR (static EH funclets) | 0 | held |
| 00c604e0 | RELOCATION_MATCH | RELOCATION_MATCH | PASS | FAIL (1) | 1 EQ, 3 NOADDR (all n/n) | 0 | held |
| 00d89710 | RELOCATION_MATCH | RELOCATION_MATCH | PASS | PASS | 9 EQ, 18 NOADDR (all n/n) | 0 | ready |
| 00e70460 | RELOCATION_MATCH | RELOCATION_MATCH | PASS | FAIL (8, all in the test) | 10 EQ, 13 NOADDR (all n/n) | 0 | held |
| 00ebe620 | RELOCATION_MATCH | RELOCATION_MATCH | PASS | FAIL (8, all in the test) | 14 EQ, 13 NOADDR (all n/n) | 0 | held |

No row uses `__asm` / `naked` / `_emit` / `volatile` (grep, rows and tests). No row defines a class locally (name_gate LOCAL_CLASS /
SHARED_HEADER_AVAILABLE on the row text: 0 for all nine).

## 0x00A6CC10 CPhysicsMesh::GetMeshDataFromFileData -- ready
- Self `?GetMeshDataFromFileData@CPhysicsMesh@@AAEXABVC3DMeshFile@@@Z`: Ego_r + FableWin. Flags `/Gr /GS`: without `/Gr` the row
  DIFFERs (1271 v 1082); without `/GS` the grader's own sweep re-adds it (`RELOCATION_MATCH[/GS]`), so both stay.
- name_gate PASS: 19 OK, 1 DEBT (`___security_cookie`). Two of the OK lines are open splits the row's PDB spelling narrows
  (FindFirstSubMesh / FindNextSubMesh v landed 0x00A9B460's GetFirstSubMesh / GetNextSubMesh): FOLLOWUPS F-M2P2-4.
- pk: the five copies the leaf reaches all read EQ (GetRoot 0x00A32620, both `_M_insert_overflow` 0x00A71550 / 0x0066E370, both
  `__uninitialized_copy` 0x00A6E350 / 0x0066DDF0). No NEQ.
- The 2026-11-28 blocker (Codex "EXTERNAL_OWNER_LINK_HOLD": landed 0x00A32620 defines GetRoot strongly) does not hold under this
  repo's rule: the row's GetRoot is a pick-any copy that reads EQ at 0x00A32620, and the row defines nothing strongly but its leaf.
- **Changed: the test.** The pass 30 test ran a retyped copy of the body on local `Fixture*` structs and never called the row
  (brief step 5). `tests/00a6cc10_test.cpp` now pastes the row verbatim and runs it on the real CPhysicsMesh / C3DMeshFile objects
  (zeroed storage, no constructors), with the 14 unresolved callees as instrumented stubs keyed on `this`; the fixture's 2304 cases
  and expected values are kept, and it also checks the root's reference count, that the file object is unchanged and that no mesh
  byte outside the two arrays changes. Controls: dropping `+ index_offset` on SetB, trimming the wrong array, and reserving without
  the vertex count each turn the test FAIL. The old test is `work/orig/00a6cc10_test_fixture.cpp`.

## 0x00AB4BB0 CMouseDX::GetNonExclusiveModeDeviceMouseEvent -- ready
- Self: Ego_r + FableWin. No flags. Nothing changed.
- name_gate PASS: 12 OK, nothing else. pk: 7 pick-any accessors of CSystemManager / CDisplayManager / C2DBoxF, no table address,
  none reached by the leaf (it expands them).
- The 2026-11-28 blocker (Codex "EXACT_DEPENDENCY_LINK_HOLD": GFSmoothFadeValue at 0x00AF9000) concerns a particle companion of
  the Codex package, not this object: the object defines no such symbol (definer.txt: 11 externals, the leaf and 10 pick-any).
- Test: pastes the row verbatim on the real engine/CMouseDX.h class; 13 scenes x 32 old button states x 32 new = 13312 cases, with
  the Win32 calls redirected by macro to counters. Controls: swapping MMB_RELEASED for MMB_PRESSED, and storing the Y history into
  X, each turn it FAIL.

## 0x00B4EF80 CEngineShadowRenderer::UpdateSpotLightShadowSpace -- ready
- Self: Ego_r + FableWin. name_gate PASS: 5 OK, nothing else.
- **Changed: the flag.** The draft carried `/Gr /d2inlS300`. The landed Option S owner of this class's .obj, 0x00B4B8B0
  (CalcLocalWorldToBaseShadowSpace; 0x00B4D370 UpdateShadowSpace is its thin row), carries `/d2inlT314` for the same residue (PostMultiply
  expanded; its line measures the score as 313). This row matches with that flag alone: T313 DIFFER (990 v 1028), T314
  RELOCATION_MATCH. The row, its payload and the test's pasted copy now carry `/d2inlT314`, and the `// Inline-budget:` line says
  so. Also measured: `/d2inlS174` matches and S173 does not, and `/Gr` is not needed (none of the landed CEngineShadowRenderer rows
  carries it). The row lands standalone: it defines nothing but its leaf strongly, so it need not join the Option S unit.
- pk: `??_H` vector-constructor iterator EQ at 0x004038C0. `?PostMultiply@CMatrix4x4@@QAEXABV1@@Z` (186 bytes, pick-any) has no
  table line; given 0x00B507E0 with `--addrs` (work/pay/00b4ef80/pk_addrs.tsv) it reads EQ. That clears the 2026-11-28 blocker
  (Codex: landed 0x00B507E0 defines the product strongly): the row's copy is pick-any and equal. The other 10 copies are DEBT.tsv.
- **Changed: the test.** Same finding as 0x00A6CC10 (a retyped copy on a local `SpotlightFixture`). The new test pastes the row
  verbatim and runs it on the real CEngineShadowRenderer (raw storage filled with 0xA5), stubs the four out-of-line callees with
  call-order and argument checks, keeps the fixture's 256 cases and expected matrices, and checks that every byte outside the two
  SceneData matrices is unchanged. Controls: 0.5 -> 0.25 in PostScale, and the wrong callee in the inactive arm, each FAIL.

## 0x00D89710 NScript::CQ_HeroSoulsNostroScript::DealWithCreatureGeneration -- ready
- Self: Ego_r + FableWin. name_gate PASS: 12 OK (nine are open splits where the row uses the PDB spelling: DEBT.tsv).
- pk: 9 EQ incl. the one the leaf reaches (`~CScriptThing` 0x004AA840) and the two the 2026-11-28 blocker named (`??0CTimer`
  0x00CD4450, `?IsAlive@CScriptThing` 0x004AB130): both are pick-any and EQ, so the "competing strong definitions" are the landed
  owners and this object adds no duplicate.
- **Changed: one comment; the flag stays `/d2inlT64`.** The leaf alone matches for T56..T65 (T55: 903 v 960; T66..T73 and the
  default T74: 1264 v 960). T56 was tried as "the smallest N" and backed out: at T56..T63 the object emits a 30-byte
  `??_GCScriptThing` that reads NEQ at its table address 0x004AB170 (retail 87 bytes; pk on the T56 / T60 / T63 objects), which is
  a hold under NF559-1. T64 and T65 emit the retail copy. So 64 is the smallest N for which the leaf and every copy match, which is
  what the draft's line meant by "the first value"; the `// Inline-budget:` line now says it with the numbers (row and the test's
  pasted copy). `work/pay/00d89710/{flagprobes.txt,pk_T56.tsv,fp_T60/pk.tsv,fp_T63/pk.tsv,fp_T65/pk.tsv}`.
- Test: pastes the row verbatim on the real headers, drives it through a 326-slot fake game interface, 8 variants x every
  termination point, with an event-order oracle and a model of rand(). Controls: delay 3 -> 4, and `UndeadAlive < 8` -> `< 0`, FAIL.

## 0x00A79B30 CNavQuadTreeNode::Initialise -- held (naming port of landed binders)
- Bytes, test, pk and definer are clean. The 98-byte inline constructor copy has no table line under its PDB spelling; with
  `--addrs` at 0x00A7A570 it reads EQ. The 1042-byte `IsAreaClear` copy from engine/CNavQuadTreeBuild.inl reads EQ at the landed
  0x00A78E20 (whose Leaf has the same `V?$vector` spelling). Test: row pasted verbatim on the real headers; control FAIL.
- name_gate FAIL (2), both splits this row would open against landed binders:
  1. self: landed 0x00A7A570 (row-local `struct vector`) binds 0x00A79B30 as `...AAU?$vector@_KU?$allocator@_K@std@@@std@@@Z`; the
     row's self is the PDB spelling (`V`, Ego_r + FableWin). FOLLOWUPS F-M2P2-1.
  2. 0x0129DCAC: `?LEVEL_SIZE@@3QBMB` (the header's PASS30 declaration) v landed `?g_QuadTreeLevelSizes@@3QBMB`. FOLLOWUPS F-M2P2-2,
     ruling R-M2P2-2.
  One DEBT line (0x013D2D2C, F-M2P2-3).
- Not changed: respelling the row to the descriptive `g_QuadTreeLevelSizes` would clear only the second FAIL and put a descriptive
  name over one that three PDBs carry.

## 0x00C0AF90 ReadSecond of the libpk audio channel bank -- held (naming port: `CUnproven...` stand-in class)
- Bytes and the test are clean (the 0x01210E95 funclet draft's test, which prints `01210e95_TEST PASS`, not this row's own
  pattern; it needs the row's pattern when the pair lands: row pasted verbatim, 20 x 2 x 14 x 2 cases plus the throwing-guard path;
  control `index>=16` -> `>=15` FAILs). pk: the two EH funclets only. Flags `/EHsc`.
- name_gate FAIL (2): the self's class is `CUnprovenAudioChannelBank` (stand-in; CLAUDE.md allows no `Unproven` name in landed
  code) and `g_lock_0143bb14` is one of six landed spellings at 0x0143BB14. Three DEBT lines (PKCProtectionInstance ctor / dtor,
  `__except_list`). No PDB set, and by the pass 23 search no SDK, names the class.
- Route: FOLLOWUPS F-M2P2-6. It is not small: the header and two landed rows carry the same stand-in. Lands with 0x01210E95.
- CATALOG.tsv keeps today's label `_gapscan::sub_00c0af90`: the relabel (class::ReadSecond) comes with the class's name.

## 0x00C604E0 CEAXListener::CEAXListener(EAXVERSION) -- held (binder respell in the same unit)
- Bytes, test (both EAX versions on prefilled storage, untouched fields checked; control FAIL), pk and definer are clean.
- **Changed: the catalog label** in the payload, `CEAXListener::CEAXListener` (CATALOG.tsv). The strict WARN `STANDIN_LEAF ...
  names another function` is gone with it. DESCRIPTIVE.tsv has the self's line (one-source: GameCODA SDK; not re-read here, the
  SDK lib is not on the lane disk).
- name_gate FAIL (1): landed 0x00C4E2F0 binds this address as `??0CProgress_00c4e2f0@@QAE@J@Z`, so the row opens a split. Three
  DEBT lines (EAX GUIDs). Route: FOLLOWUPS F-M2P2-5 (the binder's respell matches but cascades to 0x00C52840), ruling R-M2P2-1.

## 0x00E70460 CDF_BeEvil::Main and 0x00EBE620 CVO_Woman::Main -- held (the tests); the rows themselves are now clean
- The 2026-11-27 ESCALATE named three blockers: (1) whole bodies of other landed scripts in the row text, (2) strong Allocs that
  duplicate landed rows, (3) the named `const CPredicateBase& guard` reference. It asked whether a single-row form should be
  tried. It was tried here, and all three are gone:
  - As returned, each object defined 6 functions strongly besides an INLINE leaf (definer control above); making them inline alone
    stops the leaf being emitted (DIFFER 87 v 1665 / 1482). With the leaf a plain out-of-line definition the row matches, and then
    every other block can go, each step graded RELOCATION_MATCH / PASS (`work/pay/<addr>/srcprobes.txt`, sources in `work/probes/`):
    COF_MainGates (ctor, Alloc, GetParentScript, Main); CWB_Guard1 (Alloc, ctor, GetParentScript, Init, OnPredicateFail, Main); the
    level script's ctor / Alloc / Main; the leaf class's own Alloc / ctor / GetParentScript; CIsThingConscious; the CScriptThing ctor
    and GetPos; the `vector::resize` specialization with its explicit instantiation; the three unused includes; the movie
    `ReleaseData` (and, in 0x00EBE620, `~CCountedPointer`) FORCEINLINE specializations; the `CCountedPointer(T*)` / `DeleteData`
    template bodies; the scripted-thing `ReleaseData` FORCEINLINE specialization (0x00E70460); `~CIsThingAlive`.
  - The row-local `CIsThingAlive` ctor and `~CScriptThing` bodies are replaced by the existing header opt-ins
    `FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31` and `FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31`.
  - The predicate is the generator's plain `SetPredicate(CIsThingAlive(Me));` again: no named reference, no `// Inferred:`.
  - 0x00E70460 needs none of its four `#pragma inline_depth(0)` pairs. 0x00EBE620 keeps one, round the `speech_movie`
    declaration (without it DIFFER 1500 v 1482), marked `// Inline-budget:`.
  - Two probes of the 0x00E70460 series (H_I, H_K) were cut with an off-by-one line range and are not evidence (SRC_FAIL; a cl.exe
    that ran to the 900 s limit). The same removals were then made correctly (P2, P3 above).
- The rows in `rows/` are now defines + engine includes + `extern pGlobalScriptDef` + the leaf: 164 lines (was 409) and 146 (was
  343). Objects: 37 / 40 externals, the leaf `nodup`, no other strong definition; every copy the leaf reaches reads EQ
  (`~CScriptThing` 0x004AA840, `~CScriptGameResourceObjectScriptedThingBase` 0x007E74D0; in 0x00EBE620 also the movie ctor 0x006E7B60
  and dtor 0x006E7B80). All name lines read OK (26 / 20), the open splits are the landed stand-ins of DEBT.tsv.
- **What still holds them: the tests** (brief step 5). name_gate FAIL (8) is eight `SHARED_HEADER_AVAILABLE (test)` lines per row:
  the Codex pass 29 tests model CScriptThing, TRetVoid, CPredicateBase, CIsThingAlive, both resource bases, the pause object and the
  level script locally, and their pasted body is the draft's old text (named guard), which no longer equals the row. They still
  PASS, but they run a stale copy on local models. Writing the two tests on the shared headers is the 0x00D89710 kind of fixture
  (a fake 326-slot game interface, about 300 lines each): not small, so it is FOLLOWUPS F-M2P2-7 and the rows are held on it.
- Not pruned: opt-in `#define`s that the removed blocks needed (for example `FABLE_RETAIL_DEMON_DOORS_REGISTRATION_PASS29`,
  `FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL`). Each removal needs its own grade; listed in DEBT.tsv.
- As-returned drafts: `work/orig/00e70460_asreturned.cpp`, `work/orig/00ebe620_asreturned.cpp`.

## Tracker moves the ready rows cause (for the dry run's EXPECTED_MOVES)
`work/tools/moves.py` compares every (symbol, retail target) pair of a row's name_gate listing with reloc_bindings.tsv and
self_symbols.tsv (`work/MOVES_ready.tsv`, `work/MOVES_held.tsv`). name_gate reads all of these OK; the coordinator decides whether a
1 -> 2 move on an address whose only landed spelling is not a PDB name counts as a new split.
- 0x00A6CC10: two addresses go from one landed spelling to two: 0x00A9B030 (landed `GetFirstSubMesh`, row `FindFirstSubMesh`) and
  0x00A9B0C0 (landed `GetNextSubMesh`, row `FindNextSubMesh`). The row's are the PDB names (Ego_r 00c0c130 / 00c0c1c0); both close
  with the rename of landed binder 0x00A9B460 (F-M2P2-4). One first binding: `?DeallocateUnusedMemory@?$CArray@VC3DVector@@@@QAEXXZ`
  at 0x00A725D0 (a PDB name).
- 0x00AB4BB0: none. Every pair is already in the table.
- 0x00B4EF80: one first binding, `?CalcSpotLightClipVolume@CEngineShadowRenderer@@AAEX...@Z` at 0x00B4C550 (a PDB name).
- 0x00D89710: none. All nine "split_fixable OK" lines are pairs the table already holds (checked; DEBT.tsv).
Each row also adds its own self (a PDB name in two sets) at its own address.
