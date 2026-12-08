# 00accbf0 header opt-ins (B12A run 7, 2026-12-08; run 8 update)

One new opt-in family, `FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION`, added to copies of the current repo headers (additive; default
branches token-identical; pin_asserts: pinned 0 for both).

`engine/QuadricOptimiserTypes.h`
- forward declarations `CContractionReference`, `COptimisedPrimitive` before COptimisedVertex;
- CIndexList (inside FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX): `GetUnion` declaration (Ego_r / FableWin ?GetUnion@CIndexList@...@QBE?AV12@ABV12@@Z,
  out of line 0x00ACA2B0, landed), inline `Clear()` (FableWin ?Clear@CIndexList@...@QAEXXZ called at 0x034C9EBB), `Begin` / `End` when
  FACE_FOLD_PASS27 is not taken (FableWin ?Begin / ?End@CIndexList@...);
- COptimisedVertex (inside ..._COPTIMISEDVERTEX_GROUPS): `PairContractions` typed `std::map<unsigned long, CContractionReference>` (Ego_r.pdb
  member type; same 12-byte slot +0xA8, the #else keeps `unsigned char PairContractions[12]`), declarations HasPairContraction (QBE_NK,
  0x00AC7FC0), Kill (0x00AD71B0), InterpolateGroups (0x00AC8720), UpdatePairContractions (0x00ACA450), inline RemovePairContraction
  (find 0x00AD2580 + erase 0x00AD4CA0 expanded at 0x00ACCD57 / 0x00ACCD82); all FableWin 0x034C9C80 callees;
- CVertexPairContraction: `RemapIndex(unsigned long, unsigned long)` declaration (0x00AC7940, called at 0x00ACCE3D);
- (run 8) no CContractionReference `operator=` declaration: the class keeps its implicit copy assignment, which VC7.1 emits out of line
  as ??4CContractionReference@...@QAEAAV01@ABV01@@Z (pick-any copy = retail 0x00AD1FC0, 80 bytes, EQ) and whose visible body tells c2
  the call does not keep the address of the row's contr_pair (a declaration-only operator= cost 130 masked instructions);
- COptimisedFace: `RemapIndex` / `IsDegenerate` declarations (0x00AC6F50 / 0x00AC7030, called at 0x00ACCCAB / 0x00ACCCB0).

`engine/COptimisedPrimitive.h`
- `class CSubContraction;` forward declaration and, in the private part, `PerformSubContraction(const CSubContraction&, const
  CVertexPairContraction&)` (Ego_r ?PerformSubContraction@...@AAEXABVCSubContraction@2@ABVCVertexPairContraction@2@@Z) plus
  `ComputeVertexCost(COptimisedVertex&)` when ..._COPTIMISEDPRIMITIVE_INITIALISE (which already declares it) is not taken (0x00AC8C80,
  called at 0x00ACD098). Declarations only.
