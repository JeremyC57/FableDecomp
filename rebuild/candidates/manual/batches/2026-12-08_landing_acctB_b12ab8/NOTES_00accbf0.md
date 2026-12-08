# Run 8 (B12A, 2026-12-08) -- MATCHED: 00accbf0.cpp RELOCATION_MATCH (first at grade 4 h1; final = v/m2.cpp, grades 7 (/Gr) and 8 (stock flags), both RELOCATION_MATCH; 8 grades total)
What made it match (symptom -> source form):
- vertex1/vertex2/index1 register swap, pair words reloaded after every store (p1 154 masked diffs) -> CContractionReference keeps its
  IMPLICIT copy assignment (the declaration-only operator= opt-in of run 7 removed): VC7.1 emits it out of line (= retail 0x00AD1FC0, EQ)
  and, seeing its body, knows the call keeps no address of contr_pair; the colouring then falls out (134 -> 19).
- FableWin.pdb local records (llvm-pdbutil on the repacked FableWin.4k.pdb, module 1084) and the FableWin 0x034C9C80 listing: index1/index2,
  vertex1/vertex2 via CArray::At (FABLE_RETAIL_CARRAY_AT, as same-TU DetectFoldOver), `if (!(a && b)) return;` (the /Od bool temps at
  -0x140 / -0x144), const CIndexList& affected_faces, face_itr / itr at function scope, `if (false) {} else for` loops (VC6 for-scope idiom:
  `xor ecx,ecx ; je ; jmp`), next_itr copy + ++, contr_pair copy, local_contraction / merged_contraction references, weights before Position.
- `mov ecx,esi` after RemapIndex, `lea ebp`/`mov ecx,ebp` around CQuadric += / *=, loop-pad shift -> same-TU strong definitions of
  0x00AC6E80 / 0x00AC6EF0 / 0x00AC6F50 (GOTCHAS nf96a): retail calls IsDegenerate / operator*= with ecx left from the previous call,
  which VC7.1 does only for an already-compiled same-TU non-COMDAT callee (in-class __declspec(noinline) bodies measured: no effect).
  No inline control needed (the copies are not inlined without auto_inline(off)).
- Normalise loads Z,Y,X instead of X,Y,Z (every sum order in the Normalise body gave the same code) -> FableWin's own Normalise
  (0x01ACDFD0: GFSqr(X)+GFSqr(Y)+GFSqr(Z)) = FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER, with IsNonZero FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
  (FableWin 0x01B4F100) -- the same pair the landed same-TU DetectFoldOver 0x00ACD0E0 defines. (UNPAREN IsNonZero also matches.)
- Pick-any: map operator[] copy NEQ (value_type temp reloads) -> FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY + FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY;
  _Rb_global _M_increment/_M_decrement NEQ -> the RB_GLOBAL size-body scaffolding opt-ins (9 / 15 landed users). Now pk1 12 EQ 0 NEQ (repo
  checker), pk2 18 EQ (binds2.py: every copy reachable from the leaf, bound by retail call targets).
- vland strict: RELOCATION_MATCH PASS, 2 WARN RELOC_NAME (0x00AC7FC0, 0x00AD4A00: landed placeholders; NAME_FIXES.tsv, PDB names).
  vt PASS (00accbf0_test.cpp, model test; fails on a min/max swap).
- Final (m2): only TWO strong copies are needed (operator+= 0x00AC6E80, RemapIndex 0x00AC6F50); probes: without += 8 masked diffs,
  without RemapIndex 4, without an operator*= copy 0 (dropped). `if (false) {} else for` is byte-required (plain for: 349).
  /Gr is neutral for this leaf (stock flags also RELOCATION_MATCH, grade 8); kept /Gr = the same-TU Initialise flag (DetectFoldOver has none).
- implicit operator= is evidenced: FableWin.pdb TPI field list 0x72BAE, operator= `public compiler-generated` (fw_ccontractionref_types.txt).
- Final pick-any: pk1 12 EQ 0 NEQ, pk2 17 EQ. NAME_FIXES.tsv: 0x00AC7FC0, 0x00AD4A00, 0x00AD3900, 0x00AD1FC0, 0x00AD64C0, 0x00AC6F50.
  0x00AD2580 is a folded alias (set-tree const find = landed leaf; this row binds the map-tree find, byte-identical copy EQ): split for the coordinator.
- Coordinator decision: the strong copies are R3 strong duplicates of landed rows (nf96a allows them; R3 item 3 says changed-leaf
  cases go to an Option S unit with the owner or are booked as debt). Probe without them: DIFFER(1268v1264) 8 hunks (g1).
- Header overlay: QuadricOptimiserTypes.h / COptimisedPrimitive.h, one family FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION (hdr/README.md).
- (hx/ was a scratch probe overlay; deleted.) Tools here: pr.sh (fas probe + score), dd.py / ol.py (masked diff / listing), cmpcopy.py (one COMDAT copy v retail), binds2.py (pick-any walk).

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
