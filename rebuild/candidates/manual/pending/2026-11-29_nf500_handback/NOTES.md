# NF500 hand-back (2026-11-29): vftable units (R499-6), the held alloc rows (R499-2), measurements

Status: hand-back.

## Ground rules followed
- Read only in the repo; no git (tracker copy `tracker/ns500.py`, git stubbed, NS_ROOT = repo read only, NS_OVERLAY for dry runs).
- Locks owner NF500; every compiled row locked first and clang-prechecked in an earlier call (`work/pre_<b>.log`). One heavy job at a
  time, every vland under `timeout 900`. No `rm` (clean.py only). FABLE_ROOT always set (sandbox roots under work/).
- HP5 / HP6 stay-off rows (coordinator note 2026-11-29) are in vtunit500's and prescreen500's stay-off lists.

## Item 1: vtunit (R499-6). Details: VTUNIT.md, rate: MEASURE.md M1
| Batch | Units | Rows | Gates | Rests on |
|---|---:|---:|---|---|
| batches/v1 (pilot) | 3 (CXMVPlayerBuffers, CPhysicsMeshObject, CManagedTexture) | 6 | all PASS (evidence/GATES.tsv); tracker dry run: exactly the 3 ddtors rtti_identified -> agree_pdb, 0 other moves | R500-1 (all 3), R500-2 (CPhysicsMeshObject) |
| batches/v2 (screen of the 101) | 1 (CEngineLandscapeMeshBuilder) | 2 | all PASS, no ruling; tracker: 0x00BE32D0 only | - |
| batches/v2_hold | 1 (C3DClothPrimitive) | 2 | census ggcopies FAIL (0x00AC3E00 NEQ copy, F500-3) | held |
Exit test (the 3 pilot addresses rtti_identified -> agree_pdb, 0 new splits): met. Screen of the 101 (now 104 on this tree): 2 READY,
limited by the pilot route's one-slot / own-destructor restrictions, not by R499-6 (MEASURE.md M1).

## norm() (tracker/)
`naming_status.pdb_names()` does NOT apply `norm()`. Patch: tracker/naming_status_norm.patch (a PDB `??_E<tail>` also stands for its
`??_G<tail>`). Tracker compare on the working tree (tracker/TRKCMP_norm.txt): 46 addresses agree_std -> agree_pdb, 0 other moves, done
count unchanged; every one is a `??_G` self whose `??_E` twin is in a PDB set and whose `??_G` is in none. The v1 pilot does not depend on
the patch: all three `??_G` spellings are already in a PDB set (CPhysicsMeshObject's only through the Ego_d carved set).

## Item 2: the 30 held alloc rows (R499-2), batch `batches/a1`
- `tools/alloc500.py` (alloc499 + the constructor respell) through gen499 (`ALLOC_TOOL=alloc500.py`, PRESCREEN = work/pre_E2 at the current
  tree, REC500 = work/trk_pre). The row's constructor declaration `X(P* owner)` (P = CThing / CPlayerGuiDef / CInputProcessGameBaseInit /
  void) becomes `X(CThing& owner)` (the constructor's tracker self `??0X@@QAE@AAVCThing@@@Z`), and the call passes the reference (a
  reference is passed as the pointer it binds: same register pushed; objgate proves it per row). Only that self form is respelled; the
  R499-4 `((P*)&owner)` cast is gone from these rows.
- Gate `tools/allocxr500.py`: the constructor call's retail target is agree_pdb AND the relocation symbol string-equals its self; every
  other relocation at an agree_pdb address binds that address's self; no constructor address twice across these 30 and the 33 landed
  NF499 alloc rows. 30 OK; planted control (the HEAD objects): 30 BAD.
- **Result: 30 / 30 ACCEPT** (evidence/GATES.tsv: vland HEAD = NEW RELOCATION_MATCH PASS; r449d strict HEAD = NEW per row (18 HEADER_POLICY
  both sides, 12 RELOCATION_MATCH both); objgate ALL_EQ with `.drectve` equal (the only UND change is the constructor pair); name_gate
  NO_WORSE 30; old-self census NONE outside the unit (census_verdict.txt); new-name census clean; pk OK; /FORCE link with the 30
  constructor rows as definers: duplicates 0 -> 0, HEAD leaves the 30 stand-in constructor spellings unresolved, NEW resolves every one
  (0 unresolved); xrcheck: each constructor relocation lands on the constructor's retail address (30 OK; the self lines are n/a).
  T3: none of the 30 is named in T3_PORT_QUEUE.tsv. Locks NF500 (released at hand-back).
- The old constructor stand-in spellings (the callee side) were NOT fully censused: the census (522 candidate rows, 505 to compile) was
  stopped after ~64 grades for time; census_verdict.txt lists them as INFO NOT_CENSUSED. It is not a gate (the rows do not rename the
  constructor; another landed row that still binds a stand-in constructor spelling keeps its own binding, R481-13a; no table line records
  any of them), but the coordinator may want it run before landing (`tools/census489.sh a1ctor 150`, work/refscan_a1ctor_syms.txt).
- renames.tsv carries the constructor pair per row (old stand-in spelling -> the self, column 4 = the constructor's address) so objgate
  and the link gate see the one expected UND change.

## Item 3 (flatten identity gate, R499-3a / 3b) and item 5 (scope route, R499-5): NOT done this run
Context went to items 1, 2 and 4. Nothing was emitted for NF499's 3 held flatten rows (0x0049BB30, 0x007449E0, 0x009ACCA0) or the
namespaced alloc rows; their verdicts stand as NF499 left them. The R499-3b like-for-like comparison was applied to the vtunit rows
(batches/v1/evidence/symdiff.txt).

## Reporting notes
- vtunit500 is a standalone route (prep / grade / analyze + census500 / ng500 / vtfinal500 / vtchain500), not yet a gen499 phase.
- v1 / v2 owners were also graded under LANDVERIFY_STRICT_LEAF=1 (as land_scripted grades every S row): RELOCATION_MATCH PASS (GATES
  column vland_strict_leaf); s_unit_check runs inside vtfinal500 (evidence/s_unit_check.txt). The census500 candidates were re-checked
  after HP5 landed: 0 to compile (texts unchanged), so the census evidence holds at the current tree.
- a1: the LEDGER verdicts (ACCEPT), the RESULTS reason suffix and the extra GATES columns (alloc_xr, xrcheck_ctor, link_with_ctor_definers,
  census_ctor_old_spelling NOT_RUN) were written by one-off steps after gen499 `finish`; a rerun of `finish` drops them. The final link
  gate ran by hand with the 30 constructor rows as definers (`linkgate438.py a1 a1 <ctor addrs>`, then linkv481): PASS.
- The norm() tracker compare (tracker/TRKCMP_norm.txt) was taken BEFORE the HP5 landing; the batch dry runs were taken after it.

## Tools added (tools/)
| Tool | What |
|---|---|
| vtunit500.py | the `vtunit` route (prep: screen + run dir + sandbox root; grade; analyze: objsec, callee xr v retail + tracker self, links + control) |
| census500.py | compiled census for a vtunit batch: ??_7 / ??_G definer TUs HEAD v NEW with a planted control, old spellings, ??_G copies (R500-1 / R500-2 verdicts), new name |
| vtchain500.sh, vtfinal500.py, ng500.sh, pre500.sh | the serial gate chain; finish from gate files (holds to <b>_hold); name_gate HEAD / NEW from the sandbox; clang precheck with a sandbox include root |
| vtcand500.py | the constructor-adjacent deleting-destructor list from a tracker dump |
| alloc500.py, allocxr500.py | the R499-2 re-emit (constructor respell) and its gate (reloc symbol == target self, no constructor twice, HEAD control) |
| prescreen500.py, famcast500.py | stream-B pre-screen; the R499-4 cast coverage of the family holds |
| gen499.py (changed) | ALLOC_TOOL / RANK499 env; lock owner NF500 in every copied tool; ref_scan491 / census489 / gchain489: no outer timeout, vland timeout 900 |
| tracker/ns500.py, ns500_norm.py, run_trk.sh, trackdry500.sh, trkcmp.py, naming_status_norm.patch | git-free tracker, the norm() patch, the per-batch dry run on the working tree |
