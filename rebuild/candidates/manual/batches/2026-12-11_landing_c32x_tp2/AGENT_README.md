# C32X run tp2: six Codex pass 32 test-only rows (new rows), batch 2 of the 19

Rows (C32V run form, new rows; no build_candidates.ps1 entry):
| Row | Leaf | Test |
|---|---|---|
| 0x00971B60 | `?GetDistantPos@CAIStateGroup_JackOfBladesBase@@IAEXAAVC3DVector@@@Z` | C32X port, links the row |
| 0x00A357B0 | `?SetPositionMatrix@C3DMeshObject@@QAEXABVC3DVector@@ABVCRightHandedSet@@M@Z` | C32X port, links the row |
| 0x00AE1A90 | `?ExecuteProgram@CParticleProgram@@ABEXAAVCParticleSimulation@@@Z` | C32X port, links the row |
| 0x00B30610 | `?ClipBox@CEngineCamera@@QBE_NABVCMatrix3x4@@@Z` | C32X port (clip_chain_test.cpp inlined), links the row |
| 0x00A90260 | `?CreateDegenerateTriangleIndexBuffer@C3DPrimitive2@@AAE_NXZ` | C32X port (linker alias removed), links the row |
| 0x00BEBCA0 | `?PreloadReflectionTexture@CEnginePrimitiveManagerMeshBase@@SIXPBVC3DMeshMaterial@@KAA_NPBVCGraphicDataBank@@@Z` | C32X port (3 linker aliases removed), links the row |

All six names are in Ego_r and FableWin (pdb egor,fablewin). Codex's row sources are used unchanged.

## Landing order
**Land runs/pn1 first (same commit or earlier).** 0x00AE1A90's object defines placement `operator new(unsigned int, void*)` as a
pick-any copy (COMDAT selection 2). The landed 0x00ABCC20 defines it as a strong copy (selection 1), so without pn1 a link of both gives
LNK2005 on this Codex row (runs/pn1/evidence/LINK_pn1.txt). The other five rows do not depend on pn1. Base: d224947aac plus tp1.

## Test ports (Codex test -> repo contract; runs/tp2/tests/, the same text as ovr/)
The repo verifier links the test with the row object only. Each port adds `#define FABLE_TEST_LINK_SUBJECT` and defines in the test what
the row object needs. No linker pragma remains. Each port's header comment says what it adds. Every result equals Codex's linked run.
- 0x00971B60: test models of GetPItem 0x00A01B50 (with the inlined ClearData), RotateXY 0x00A14040, CThing::GetPos 0x004C73D0 and
  GFInitMaths 0x00A0DB60. Result: 3276 live (106 coincident), 1639 stale, 1638 dead, 1639 absent.
- 0x00A357B0: Codex linked a probe object for ProbeRight (landed GetRight 0x0049CE00). The port defines ProbeRight over the header's
  inline GetRight (same Forward x Up). Result: 8192 matrices, 4096 aliased translations, 2048 aliased orientations, 910 zero scales.
- 0x00AE1A90: test models of CMemoryDataOutputStream::GetLength 0x00994B40 and PeekData 0x00995E70 (the row calls both).
  Result: 512 cases.
- 0x00B30610: Codex's test only included clip_chain_test.cpp. Its body is inlined, with test models of C3DBoundingBox::CalculateMatrix
  0x00ADEBC0 and CEngine::ClipBox 0x00B242A0 (the chain it also checks), plus the repo pass line. Result: 8236 clip paths, 24704 checks,
  0 failures.
- 0x00A90260: Codex reached the private member through a linker alias. The port befriends a test struct around the shared header
  include (the access trick of Codex's own 0x00AE1A90 test) and calls the member. Result: 124 cases.
- 0x00BEBCA0: Codex used `#define private public`, which changes the decorated names of the private members the row calls, and bound
  them back with linker aliases. The port keeps each member's access and befriends the fixture; the case body becomes PreloadFixture::run.
  The CFrameData constructor is defined directly with the body of Codex's recorder. That needs empty stubs of the vtable members, and
  Codex's own ListInsert / ListRemove bodies now also build in linked mode. Result: 10240 cases.
These models are R-HOSTMODEL debt (DEBT.tsv).

## Gates (evidence/GATES.txt)
- Grade: strict and plain, RELOCATION_MATCH PASS for five rows and MATCH PASS for 0x00A357B0. Warnings: none.
- Purity: genuine for source and test. Banned text: none.
- pk_all: EQ and NOADDR only, no NEQ. Gained-copy holds: 0 (evidence/GAINED.txt).
- objcheck9: 0 bad of 6. Link: 0 duplicates, every definer compiled.
- Strong-copy check (tree d224947aac): template index fx/strongidx.py plus the new non-template index fx/strongidx2.py (landed .cpp
  files and rebuild/include headers) over the run's own row objects, confirmed by compiling with fx/strongconf.sh. The only hit is
  placement new in 0x00ABCC20 (0x00AE1A90; fixed by pn1). The cached definer 0x004CC340 was recompiled at d224947aac (same symbols,
  0 duplicates).
- Tracker: 2 moves. 0x00971B60 and 0x00A90260 go `-` -> agree_pdb. The other four are already agree_pdb ("self unchanged").
- T3_PORT_QUEUE: no line for any of the six rows (case-insensitive grep).

## Codex side files (read; follow-ups queued, not in this run)
- 0x00B30610 NAME_CONFLICTS.tsv / NEW_NAMES.tsv: the landed caller 0x00B242A0 is spelt `?ClipBox@CEngine@@QAE_NABVC3DBoundingBox@@@Z`
  (non-virtual, non-const) in its source and self_symbols. Both PDBs give `?ClipBox@CEngine@@UBE_NABVC3DBoundingBox@@@Z` (virtual
  const; ghidra_out/egor_pdb_names.tsv, _fablewin_api.tsv), and the shared engine/CEngine.h already declares it that way. Codex
  supplied a respell (respell/00b242a0). Queued as RESPELL:00b242a0 with the pure-respell units; the test's model uses the header form.
  REGISTRY_REMOVE.tsv and DESCRIPTIVE.tsv are header only.
- 0x00A90260 NEW_NAMES.tsv: the row, the vector size constructor 0x00A96100, and the enum names. All are already at HEAD.
