# 0x00ACCBF0 COptimisedPrimitive::PerformSubContraction -- B12A run 6 (2026-12-08): assessment + port plan (1 grade)
- d0 = the closest draft (codex_released) regraded on today's headers: DIFFER(1282v1264) 62 hunks (compiles).
- The draft is NOT landable as written: local models of CQuadric / CIndexList / COptimisedFace / COptimisedVertex /
  CVertexPairContraction / CContractionReference that the shared engine/QuadricOptimiserTypes.h already has (partly behind opt-ins),
  reinterpret_cast of COptimisedPrimitiveFields' Vertices / Faces / VertexPairContractions, and noinline DEFINITIONS of landed
  functions (CQuadric::operator+= / *=, COptimisedFace::RemapIndex / IsDegenerate, COptimisedVertex::HasPairContraction: R3 strong
  duplicate definitions). Port first, then work the residue.
- FableWin evidence (fw.txt / fw_named.txt here, FableWin 0x034C9C80): statement order = draft's; Vertices.At(i) / Faces.At(i) (CArray::At);
  CIndexList Begin/End/Clear/GetUnion/AddIndex; RemovePairContraction x2; map loop `begin(); != end();` with a copied iterator,
  ++, then `pair<const unsigned long, CContractionReference>` copy-constructed from *it; map operator[]; CCountedPointer IsNull /
  operator->; CContractionReference::operator= (0x00AD1FC0 landed); multimap erase(ListIterator); UpdatePairContractions;
  `vertex1.TextureCoord * w1 + vertex2.TextureCoord * w2` (C3DVector operator* / operator+); `if (Normal.IsNonZero()) Normal.Normalise();`
  (the draft's hand-inlined normalise is not FableWin's form); CQuadric operator+= then operator*=(0.5); InterpolateGroups;
  `if (Unsplit) ComputeVertexCost(vertex1); else Cost = max`; Kill().
- Port plan (overlay hdr/, add-only opt-ins): QuadricOptimiserTypes.h -- COptimisedVertex PairContractions typed map + HasPairContraction
  decl (landed 0x00AC7FC0) / RemovePairContraction / Kill / InterpolateGroups / UpdatePairContractions decls; CIndexList Clear /
  GetUnion; COptimisedFace RemapIndex / IsDegenerate decls; CVertexPairContraction RemapIndex; CQuadric operator*=; COptimisedPrimitive.h
  -- typed Vertices / Faces / VertexPairContractions + ComputeVertexCost / PerformSubContraction decls. Check each landed sibling for
  the opt-in names it already uses before adding new ones.
- Residue on record (old draft): vertex1 / vertex2 register swap (retail ebx = vertex1, edi = vertex2), map-loop key in ebp, normalise.
