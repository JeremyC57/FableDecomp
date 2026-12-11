# C32W run c1: ten new rows from Codex pass 32 bucket A, cleared of LNK2005 by the R-LNK2005-HEADER owner units

Rows: 0x00698170 CGameCameraManager::IsVolumeInViewingFrustrum, 0x006AF7D0 CTCPhysicsBase::ImpulseRespondToCollision, 0x0093FCD0
CAIStateGroup_VillageTaskSecuritySweep::Update, 0x00941900 CAIStateGroup_KidPlayHopscotch::IsRunnable, 0x0099F600 `operator+(const CCharString&,
const char*)`, 0x0099F7A0 `operator+(const CCharString&, char)`, 0x009A01C0 CBasicString<char>::ExtendData, 0x00A18FC0
CNavigatorFlyer::MoveToPosProximity, 0x00A36A80 C3DMeshObject::GetDummyObjectPositionAnimated, 0x00BCEE20
CEngineInternalPrimitiveAnimatedMesh::GetBoundingBoxWorldSpace. All new rows (no build_candidates.ps1 entry): C32V run form (R56-2):
rows.tsv, payload.json, SELF_SYMBOLS.tsv, TABLE_CHANGES.tsv, EXPECTED_MOVES.tsv, MANIFEST_RELABEL.tsv, CATALOG_CHANGES.tsv, BOUNDS.tsv (0x00A36D70, 128 B: the code after 0x00A36A80, C32V's ready line),
DESCRIPTIVE_NAMES (none), T3_PULL (none), evidence/.

## Landing order
**Land after (or with) the in-place owner units** `runs/h1_c3dvector`, `h2_fabs`, `h4_gfrandom`, `h5_gfgettopbit`, `h7_crighthandedset`,
`h8_ccharstring`: each row's pick-any header bodies collide (LNK2005) with the HEAD strong owners those units port. evidence/OWNER_DEPENDS.tsv
lists row -> owner -> unit. Without them the link gate fails exactly as in C32V's triage.

## What changed against Codex's return
Sources: Codex's selected ones, unchanged. Tests: Codex's, unchanged except **0x00A36A80**: its one `#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=?NullChar@CCharString@@2DB")` line is removed (C32V's override `ovr/00a36a80_test.cpp`, used as C32V's r2 removed 0x0062D190's: the test object never references `@@1DB`, C32V HELD.tsv). The test still includes the row and prints its PASS line. MANIFEST_RELABEL.tsv: six manifest lines to the demangled leaf (incl. 0x0099F7A0's wrong
stand-in `CWideString_AppendChar`). CATALOG_CHANGES.tsv: the row flag strings (`/d2inlT114`, `/Gr`).

## Gates (evidence/GATES.txt per row)
- Grade: RELOCATION_MATCH strict (LANDVERIFY_STRICT_HEADERS + _LEAF) and non-strict, on the rows' own flags; test PASS (eight include the
  row; 0x0093FCD0 is a model test and 0x0099F600 / 0x0099F7A0 test the header instance: ruling R-HOSTMODEL).
- Purity genuine (source and test); no banned text.
- pk_all (--merge-anon --fold-eg): 0 NEQ, 0 NEQ_AMBIG; every EQ address has a landed definer.
- Full-definer /FORCE link (definers = self / Leaf definers + landed rows at pk EQ / NEQ addresses; the ported owners' NEW objects):
  0 duplicates, every definer compiled (evidence/LINK_*.txt).
- vtgate2 OK (0x0093FCD0, 0x00941900); objcheck9: 1 row with U: data symbols (0x00A18FC0's two constants), bound by TABLE_CHANGES.
- Tracker (respell sim with the owner units applied): 9 moves, all `-` -> agree_pdb / agree_unverified (new bindings), 0 new splits.
