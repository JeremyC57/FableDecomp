# Landing c32w_c1 (2026-12-11): ten new rows from the Codex pass 32 return, after the C32WH1 owner ports

Agent C32W prepared this run from bucket A of the Codex pass 32 return (`pending/2026-12-11_codex_pass32_return/verify/ROWS_C32.tsv`).
Coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates. The rows depend on the
C32WH1 owner ports (commit c4e57eb222: h1/h2/h4/h5/h7/h8 moved twelve landed strong definers onto their header inlines);
evidence/OWNER_DEPENDS.tsv lists row -> owner -> unit. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x00698170 | CGameCameraManager::IsVolumeInViewingFrustrum (693 B) | RELOCATION_MATCH |
| 0x006AF7D0 | CTCPhysicsBase::ImpulseRespondToCollision (612 B) | RELOCATION_MATCH |
| 0x0093FCD0 | CAIStateGroup_VillageTaskSecuritySweep::Update (1053 B) | RELOCATION_MATCH |
| 0x00941900 | CAIStateGroup_KidPlayHopscotch::IsRunnable (529 B) | RELOCATION_MATCH |
| 0x0099F600 | operator+(const CCharString&, const char*) (130 B, `/Gr`) | RELOCATION_MATCH |
| 0x0099F7A0 | operator+(const CCharString&, char) (130 B, `/Gr`) | RELOCATION_MATCH |
| 0x009A01C0 | CBasicString<char>::ExtendData (316 B) | RELOCATION_MATCH |
| 0x00A18FC0 | CNavigatorFlyer::MoveToPosProximity (1125 B, `/d2inlT114`) | RELOCATION_MATCH |
| 0x00A36A80 | C3DMeshObject::GetDummyObjectPositionAnimated (747 B, `/Gr`) | RELOCATION_MATCH |
| 0x00BCEE20 | CEngineInternalPrimitiveAnimatedMesh::GetBoundingBoxWorldSpace (351 B) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/GATES.txt):** own `// Flags:` only, strict headers + strict leaf and without strict; test PASS under the repo contract;
  purity genuine; pk_all 0 NEQ; full-definer /FORCE link 0 duplicates (the ported owners' new objects); vtgate2 OK (0x0093FCD0, 0x00941900);
  tracker simulation 0 new splits.
- **Coordinator landing (logs/):** vland --land strict 10 of 10 on base flags (no swept tag); objcheck 0 bad; catalog CompilerFlags equal
  each `// Flags:`; manifest lines OK; multi-target 20 -> 20.
- **Tracker:** exactly the 6 expected moves, 0 new splits (logs/tracker.txt), after the table correction below.

## Table correction (coordinator)
The agent's TABLE_CHANGES.tsv had three adds that bound a global's symbol at an address inside the global: `ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM`
(a C3DVector at 0x01397130) at 0x01397134 and 0x01397138 (its y and z), and `CEngineInternalPrimitiveBase::CurrentInterpolationInfo`
(0x0143B8E0) at 0x0143B934 (+0x54). These are offset relocations: the row's own relocation is symbol + offset, and the base address is what
binds. `apply_table` refused them (each would make a multi-target line, 20 -> 22). The base bindings already cover them: 0x0143B8E0 is bound
for CurrentInterpolationInfo (row 0x00BD6810), and vland wrote `?ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM@?A0x6ec37788@@3VC3DVector@@A 01397130
00a18fc0`. That anonymous namespace is not in the exe RTTI, so the hash is the rebuild's, as on the two landed lines for the same base
(rows 0x00A198C0 and 0x00A19430, each with its own build hash); the tracker normalises `?A0x` hashes. The three lines are dropped from
TABLE_CHANGES.tsv and EXPECTED_MOVES.tsv (the agent's copies: TABLE_CHANGES.agent.tsv, EXPECTED_MOVES.agent.tsv).

## Names, flags and the function list
- MANIFEST_RELABEL applied: six manifest lines to the demangled leaf (0x0099F7A0's stand-in was the wrong `CWideString_AppendChar`).
- CATALOG_CHANGES: `/O2 /Oy /W3 /d2inlT114` 0x00A18FC0; `/O2 /Oy /W3 /Gr` 0x0099F600, 0x0099F7A0, 0x00A36A80.
- BOUNDS: 0x00A36D70 (128 B), the code after 0x00A36A80 (function_partition UNREFERENCED_INCOMPLETE_02 lists it MISSING), added to
  boundary-starts.tsv and functions.tsv as a discovered boundary.

## Debt
- 0x0093FCD0: **test model-only**; 0x0099F600 / 0x0099F7A0: tests exercise the header instance. Landed under R-HOSTMODEL
  (`docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).
- 0x00A36A80's test drops Codex's `/alternatename:?NullChar@CCharString@@1DB` pragma (the test object never references `@@1DB`; C32V HELD.tsv).

## Bookkeeping
The ten rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
