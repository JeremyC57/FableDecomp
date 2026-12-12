# Landing c32x_tp2 (2026-12-11): six test-only Codex pass 32 rows (tests ported)

Agent C32X (test-only batch 2); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates,
after the in-place unit `batches/2026-12-11_landing_c32x_pn1` (placement `operator new` in 0x00ABCC20 made `inline`, so 0x00AE1A90's pick-any
copy no longer collides) in the same working tree; both go in one commit. Codex's row sources are used unchanged. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x00971B60 | CAIStateGroup_JackOfBladesBase::GetDistantPos | RELOCATION_MATCH |
| 0x00A357B0 | C3DMeshObject::SetPositionMatrix | MATCH |
| 0x00AE1A90 | CParticleProgram::ExecuteProgram | RELOCATION_MATCH |
| 0x00B30610 | CEngineCamera::ClipBox | RELOCATION_MATCH |
| 0x00A90260 | C3DPrimitive2::CreateDegenerateTriangleIndexBuffer | RELOCATION_MATCH |
| 0x00BEBCA0 | CEnginePrimitiveManagerMeshBase::PreloadReflectionTexture | RELOCATION_MATCH |

## Test ports
Every case count equals Codex's linked run; each test links its row. 0x00B30610: Codex's clip_chain_test.cpp is inlined with models of the
CEngine::ClipBox chain and a pass line. 0x00A90260: the linker alias is replaced by a befriended probe struct. 0x00BEBCA0: Codex used
`#define private public`, which changes the decorated names of the private members the row calls; the port keeps each member's access and
befriends the fixture, and defines the CFrameData constructor directly with empty vtable stubs.

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on each row's own `// Flags:`, no warnings; tests PASS; purity genuine, no banned text;
  pk_all 0 NEQ, gained-copy check 0 holds; objcheck9 0 bad; full-definer link 0 duplicates with every definer compiled; strong-copy check (template
  and non-template indexes, every hit compiled) finds only the placement-new copy pn1 fixes.
- **Coordinator landing (logs/):** vland --land strict 6 of 6; objcheck 0 bad; manifest lines OK; multi-target 20 -> 20.
- **Tracker:** exactly the 2 expected moves (0x00971B60 and 0x00A90260 `-` -> agree_pdb), 0 new splits.

## Table
Three adds, each witnessed by its new row (the `vector<CParticleProgram::CLoopBegin>::_M_insert_overflow` and
`CParticleSimulation::SatisfyDistanceConstraints` spellings for 0x00AE1A90, `CEnginePrimitiveManagerMeshBase::GetAcceptablePreloadMipmap` at
0x00BEBBE0 for 0x00BEBCA0).

## Debt
- **Test models of landed callees** (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5): one DEBT.tsv line per row.

## Bookkeeping
The six rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
