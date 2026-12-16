# PLAN4 agent A: state at handback, round 4 (2026-12-16)

S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round3.md, PAUSE_STATE_round2.md.
Worktree: round 4 used $S/wt_p4a4. It is removed at handback. `gate.sh` and `vft2/env.sh` point at wt_p4a4: recreate it with
`git -C /home/user/FableDecomp worktree add --detach $S/wt_p4a4 origin/FullDecomp`.

## Committed this round
| kit | commit | gate | tracker moves | state |
|---|---|---|---|---|
| P4A_E3B | 50b3aec268 (README fix 6c30571c44) | PASS on a9b701b6e6 (run 3) | 19 (all to agree_pdb) | committed; the coordinator lands it |

- Passed 19, failed 0. Unopened: the rest of the pool (below).
- Open with the coordinator: strike T3 `p4a_e3a 0x00899C90` after E3B lands.

## Lane files (E3B)
- Ports: `$S/p4a/e3b/new/*.cpp`, tests in `new/tests/`.
- Compare lists: `$S/p4a/e3b/*.list` (`all.list` = the 19 rows).
- `e3b/cmpall.sh LIST`: as e3's, plus a symbol diff against HEAD's object.
- Candidate screens: `$S/p4a/e3/cand_named.tsv` (68 PDB-named, headered), `cand_p0.tsv` (35 headered `?M@C` / no name), `pool1.txt` (115 untried).

## Exact next step: P4A_E3C (no header round needed)
- Lead with the 8 `decl=1` candidates that round 4 never opened:
  - IsRunnable x4: 0x00933310, 0x0093B740, 0x009577E0, 0x00967650 (`...Methods` rows, the shape that went 8 of 8 in E3B);
  - 0x00BCFCB0 CEngineInternalPrimitiveAnimatedMesh::InitialiseSimulation;
  - the Copy forwarders 0x004E0A00 / 0x004EAD02 (jmp to ??4CDefClassBase 0x00431F10 / to the next function ??4CTavernGameShoveHaPennyDef 0x004EAD07);
  - 0x009FC540 CResourceList::HandleFailedAllocation (arg set to 0, then jmp 0x009FC170: name the target first).
- Then probe two CreateNewInstance factories (0x00AB9CE0, 0x00AA4CD0). Their "constructors" blocker was never measured: one T3 family line
  only if the new object gains `??_7` / `??_G` / `??1` / STLport over HEAD's.
- Yield in E3A's terms (for the threshold ruling): 19 closed of 68 screened (28 %); 23 set aside for a named blocker; 26 unopened or unprobed.
- SELF_SYMBOLS.tsv of E3B writes RELOCATION_MATCH on all 19 lines; run 3 graded 0x00A23C20, 0x00BB6DC0, 0x009E41C0 MATCH (told to the coordinator).

## After E3C: the blocked groups
- **(a) Header adds** (claim each header with the coordinator first):
  - engine/CInitBaseClass.h: `bool Initialise();` protected, for CIEngine::Initialise 0x00B232D0 (a base call to 0x0099A350; the table already
    binds ?Initialise@CInitBaseClass@@IAE_NXZ there; delete the stand-in line ?InitGraphics_0099a350@CFrontendGameComponent_00495610@@QAE_NXZ);
  - CEnvironment virtuals (0x006B7310 / 0x006B7330 / 0x006B7340: slots 2 / 4 / 5 of 0x0125D53C; name them by slot from the interface base first);
  - the decl=0 rows: TavernServer InitStateGroup, CStreamingFontDataBank::AdjustUpdateEntries, CEngineSimulationManager x2,
    CEngineSurfaceCompositionManager::FrameEnd, CSBGoal::Process, CLandscapeBackgroundPatch::InvalidateEdge, C3DMesh2::CanRelocateData.
- **(b) Identity fixes in forwarder targets:**
  - 0x009FF440, whose self is QAE where the PDBs have `?InitFrames@CGraphicDataBank@@AAEXXZ` (6 KB quarantine row), before 0x009FF580;
  - CWADFile::Open 0x00A39DC0 against 0x00A39CC0;
  - 0x00900216's target 0x0094B730;
  - CNavigatorManager 0x00A17590, which needs the CClassFactory base in its header.
- **(c) Template / helper bodies:**
  - CMemoryAllocatorFixedSize x2;
  - CTextureReplacementDef::Copy (a CArray operator= copy at 0x00456263 with no home: datum / STL lane?);
  - UVTangent / Vertices ReadFromFile (CArray);
  - the ~18 CreateNewInstance factories (probe 0x00AB9CE0 / 0x00AA4CD0 first; one T3 family line if the object gains `??_7` / `??_G` / `??1`);
  - CExplosiveTrailDef / CStealthDef::Transfer (CPersistContext::Transfer stand-ins).
- **(d) Opaque nested CStateBlock:** the Font / StreamingFont BankStateBlock::Set pair.
- **(e) The CCreatureAction / CCombatAction rows:** ask whether the held action family covers them.
If no group yields 5 or more without a header round, take P4A_E1U (no build) and the class kits per the brief.

## Lessons (round 4)
- A free stand-in row's test can call the stand-in through the row object (0x00899C90): grep each test for a declaration it does not define
  before gating.
- Deleting a table line triggers step 3b's text scan by `Class::member`: other overloads hit. Write RESIDUAL_OK before the first gate.
- The one-line catalog blocks already have a gate route: list them in CATALOG_REINDENT.txt (step 1d, kit/catalog_reindent.py).
- Calling verify_and_land.behaviour_of from a lane script hung (cl under wine). Let the gate run the tests.
