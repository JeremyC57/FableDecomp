# b12b13 (NFB11) -- account B's acctB_b12b13 lines: the part done (one binder), the rest held

Row: 0x00B428E0 CEngineWorldMap::SetStaticMapFileForUse (A row, not in UNMATCHED_ROWS). orig/ equals main and $W. Graded with the
main-header overlay (x/mainhdr) because $W is stale; this run changes no header.

## Done
0x00B428E0's four progress calls now go to `NProgressDisplay::DisplayProgress(text, -1.0f, false, false)` from engine/NProgressDisplay.h.
They previously went to the site-local `ReportStaticMapProgress(const CCharString&, bool, float, unsigned)`. The bytes are the same:
under __fastcall the text goes in ecx, the first bool in dl, and the float and the second flag go on the stack in both spellings.
TABLE_CHANGES: delete `?ReportStaticMapProgress@@YIXABVCCharString@@_NMI@Z 009e9f40` (witness 00b428e0). The PDB spelling is already bound
(witness 004350d0) and is the self. Self unchanged.
Grades: non-strict RELOCATION_MATCH PASS (runwork + after sandbox); relsym 0; ppcheck same; vtgate2 OK; purity genuine; HEAD test PASS;
lcrest PASS.
Strict: HEADER_POLICY, unchanged from HEAD. The row's local CEngineWorldMap / CEngineMap / CEngineLandscapeMemoryManager models stay,
because the retail offsets (+0x3C name, +0x228 state) differ from engine/CEngineWorldMap.h (+0x30 / +0x1B0) (FLAGS F-NFB11-6).
Tracker: no move. 0x009E9F40 is still bound by 0x00A25530 (`?DisplayProgress@@YIXABVCCharString@@_NM1@Z`, wrong order) and 0x00991C10
(`?DisplayProgress@@YIXABVCCharString@@M_N1@Z`, no namespace).

## Held (HELD.tsv), not attempted for context
- 0x009E9F40 binders 0x00A25530 C3DMeshInfo::GetMeshStats (439 bytes) and 0x00991C10 CASoundManager::RegisterAtmosSoundBank (338 bytes).
  Each needs a full row port for the same DisplayProgress respell.
- 0x008298F0 -> STLport `??$sort@PAU?$pair@JV?$CCountedPointer@VCRegionConnectionNode@@@@@std@@V?$CKeyPairCompareLess@...`. Its callees
  0x008297F0 / 0x008296F0 have made-up SElement12 selves (introsort loop / final insertion sort) and would need respelling with it. Its
  binder 0x00829950 (`?Sort@CVectorMap_T_12_00829950@`, which binds `?SetGuiBoolValue@@YIXPAXH_N@Z`) is CVectorMap<long,
  CCountedPointer<CRegionConnectionNode>, CKeyPairCompareLess<...>>::Update per B. This is one family unit (4 rows).
- 0x00454886 vector<long>::operator= binders 0x00517200 (made-up `Copy_SNamedArray10_00517200` __copy over a {CCharString,
  vector<long>} element, unnamed) and 0x004EC174 (CObjectAugmentationsDef::operator=, binds CLongVector). Their element / class models
  need identities first.
