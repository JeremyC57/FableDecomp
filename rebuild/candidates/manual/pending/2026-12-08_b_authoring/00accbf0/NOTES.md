# Run 7 (B12A, 2026-12-08) -- port done: v/p1.cpp DIFFER(1286v1264) 69 hunks; 2 grades total; left `working`
- p1 = the draft on shared headers only: overlay opt-in FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION (hdr/README.md lists every piece with its
  evidence), the landed same-TU Initialise 0x00ACA830 opt-ins (CUNIQUEVERTEX, COPTIMISEDVERTEX_GROUPS, COPTIMISEDFACE,
  CVERTEXPAIRCONTRACTION, CQUADRIC_MEMBERS, COPTIMISEDPRIMITIVE, C3DVECTOR_NORMALISE_NAMED_SQUARED) and that TU's /Gr. No local class
  models, no reinterpret_casts, no definitions of landed functions (R3 clear). FableWin forms: IsNonZero / Normalise, operator+= / *=.
- Residue (p1): the old one -- vertex1 / vertex2 colour swapped (retail ebx = vertex1, edi = vertex2; ours ebx = vertex2 and the
  vertex1.Exists test reads edi), so most hunks are register renames; plus the map-loop key and the tail. Next: declaration / use
  order that makes vertex1 the ebx web (e.g. vertex2 bound first, or the FableWin `At` order), then the map loop.
- Free probes (score.py, masked instruction diff; not grades): p1 154 with or without /Gr (the flag is neutral); the old draft d0 138,
  so the port itself costs ~16 (shared-header bodies: FableWin IsNonZero / Normalise, the header map / set / CIndexList forms). Normalise
  opt-ins on p1: NORMALISE_UNPAREN 148 (best), NAMED_SQUARED (same-TU Initialise) / ZXY 154, others 156-158. q1-q3 (vertex2 bound
  first / index2 read first) no better. Next run: work the vertex1/vertex2 colouring with the c2prio / packer tools of 00500540/pk.
- Coordinator: this row's callees are bound in reloc_bindings under local-model spellings (e.g. 0x00AD1FC0
  ??4CContractionReference@QuadricOptimiserInternals@X_00aca450@@..., 0x00AD64C0 ??A?$map@IUCContractionReference@...X_00aca450...;
  0x00AC7FC0 / 0x00AD71B0 / 0x00AC6F50 have no binding; manifest labels CResourceIndex_00ac7fc0::Contains, RbTree_Clear_00ad3900,
  CRetailTree_erase004cf810 dtor at 0x00AD4A00). A landing of this row will need the proper PDB spellings bound (FableWin names in
  fw_named.txt); not collected as NAME_FIXES yet (the row is not matched).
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
