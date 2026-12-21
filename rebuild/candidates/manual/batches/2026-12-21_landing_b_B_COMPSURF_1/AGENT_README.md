# B_COMPSURF_1: CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces 0x00BECBA0 moves onto the shared headers and binds reserve 0x00BEEB80; AddSurface 0x00B2C460 and the CVectorMap<long, CCompositeSurfaceInfo> LowerBound 0x00BED2A0 take their names; the CCompositeSurfaceInfo ctor 0x00BED440 becomes an Option S thin row of the unit

REVIEW: header edits (five guarded default-off opt-ins, two moved size asserts pinned with pin_asserts.py), a binder port of a row-local
class model (0x00BECBA0), an Option S thin row (0x00BED440), a self respell off an ICF-folded PDB public name (0x00BED2A0), and an
explicit-specialization declaration in the binder that keeps vector<CCompositeBlendDesc>::operator= out of line.

Account B link-first kit (B3, group 2: 0x00BEEB80 split_fixable; family rows carried). Built with `respell_batch.py prep / build --headers`
(hand row edits; `logs/B_COMPSURF_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 8a755922e2. Gated at 8a755922e2.

**Problem.** vector<pair<long, CCompositeSurfaceInfo> >::reserve 0x00BEEB80 carries its STLport spelling, but its caller
CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces 0x00BECBA0 was a row-local model (`CCompositeSurfaceMap`, `CSurfacePair`,
`CSurfaceList`, `CDescVector`, a `CResourceBank` global) that bound `?reserve@CCompositeSurfaceMap@@QAEXK@Z` and stand-in spellings for
_M_insert_overflow 0x00BEEF90, sort 0x00BEF5C0, __destroy_aux 0x00BA9FD0, LowerBound 0x00BED2A0, vector<CCompositeBlendDesc>::operator=
0x006CADE0, the global 0x01436EAC and its callee 0x00B2C460 (`?InitialiseCompositeSurface@CResourceBank@@...`). Its own self was spelt
with `const CDescVector&`. 0x00B2C460 was itself a `CEngineSurfaceCompositionManager_Methods` stand-in class.

**Identity evidence.**
- 0x00BECBA0: Ego_r.pdb 0x00AA4D20 / FableWin.pdb 0x02EE4220 `?InitialiseCompositeSurfaces@CEngineInternalPrimitiveMorphInfo@@QAEXABV?$vector@VCEngineTextureMorph@@...@Z`.
  The FableWin /Od body gives the call order: size, the local CVectorMap ctor, reserve, per morph Find / end, CCompositeSurfaceInfo
  operator= or GPSurfaceCompositionManager->AddSurface, CCompositeSurfaceInfo::SetCurrentMorph, Insert; then Update and CVectorMap::swap.
- 0x00B2C460: Ego_r.pdb 0x009CD190 / FableWin.pdb 0x02D88F10 `?AddSurface@CEngineSurfaceCompositionManager@@QAEXAAVCCompositeSurfaceInfo@@@Z`
  (FableWin body: Cache.IsNull, new CCompositeSurfaceCache(*this), Reset, CachedSurfaces.push_back, operator*, AddResource).
- 0x01436EAC: `?GPSurfaceCompositionManager@NEngineInternal@@3PAVCEngineSurfaceCompositionManager@@A` (Ego_d name set; already bound by
  landed 0x00BEBED0). HAND line for the binder's old `g_pResourceBank_01436eac` reference.
- 0x00BED2A0: retail's two callers are 0x00BECBA0 (on CompositeSurfaces) and CEnginePrimitiveManagerMeshBase::GetComposedTexture
  0x00BEBED0, which already binds `?LowerBound@?$CVectorMap@JVCCompositeSurfaceInfo@@...@QAEPAU?$pair@JVCCompositeSurfaceInfo@@@std@@ABJ@Z`.
  /OPT:NOICF keeps one body per instance, so it is the CVectorMap<long, CCompositeSurfaceInfo> member. Ego_r.pdb lists it in
  Engine_Primitive_Manager_Mesh_Base.obj (0x00AA53A0) under the ICF-folded public name of the CSkeletalMorph instance, which the landed
  row had taken; FableWin.pdb 0x02EE60A0 spells the same member with the Dinkumware iterator. Respell off the CSkeletalMorph name: REVIEW.
- 0x00BED440: FableWin.pdb 0x02EE43F0 `??0CCompositeSurfaceInfo@@QAE@XZ`; Ego_d.pdb lists it as a user member.

**Rows (4, all in band).**
- 0x00BECBA0 binder port + self respell: engine/CEngineInternalPrimitiveMorphInfo.h (PASS22 + new COMPOSITE_SURFACES decl),
  CEngineSurfaceCompositionManager.h, CCompositeSurfaceInfo.h, CCompositeSurfaceCache.h, CVectorMap.h and stlport/fable_containers.h
  (existing opt-ins: VECTOR_RESERVE + ALLOCATE_AND_COPY + CONST_SOURCE_PASS33, VECTOR_C, VECTOR_SWAP, UNINIT_COPY_FALSE_FASTCALL_PASS26,
  OUTOFLINE_UNINIT_FILL_N, DESTROY_AUX_FASTCALL_DECL, SORT_FASTCALL, CVECTORMAP_CTOR / INSERT / INSERT_KEYVALUE / INSERT_VALUE_TYPE).
  RELOCATION_MATCH; the only NEQ line is the pre-existing ??_GCBaseClass EQ_AMBIG (vs 0x0099A470). Leaf proved by leafeq under the call map.
  The binder declares `template<> vector<CCompositeBlendDesc>& vector<CCompositeBlendDesc>::operator=(const vector<CCompositeBlendDesc>&);`
  (precedent: landed 0x005BFB96's vector<long> declaration) so VECTOR_C does not emit a differing copy of 0x006CADE0; it must come before
  CCompositeSurfaceInfo.h (C2908 otherwise). The leaf bytes are the same with or without it.
  Its pick-any copies compare comdat_cmp IDENTICAL with the home rows' objects: reserve 0x00BEEB80, _M_insert_overflow 0x00BEEF90,
  __uninitialized_fill_n 0x00BEDBB0, ReleaseData 0x00BED010, 0x00B2E870, 0x00BEDA30, operator new 0x00405C10, 0x004371F0.
- 0x00B2C460 self respell (was `?AddSurface@CEngineSurfaceCompositionManager_Methods@@...`): shared headers plus the ADDSURFACE decl.
  RELOCATION_MATCH, 0 NEQ; its copies of placement new 0x00405C10 and the _List_iterator_base ctor 0x0041C780 (out of band, home only) are
  identical.
- 0x00BED2A0 self respell: explicit instantiation of engine/CVectorMap.h's LowerBound. MATCH; pk_all vs 0x00BEBED0 3 shared / 0 differ.
- 0x00BED440 Option S thin row of the 0x00BECBA0 unit (comments plus the one `#include` of the owner). The binder emits the header-inline
  ctor pick-any; the HEAD row defined it strong over a local model, which gate 6b would stop as a new pick-any copy against a strong home
  (bytes and relocations the same, selection differs). Under the header-inline ctor amendment (S2_PGC / S2_PGC2) the copy belongs to the
  emitting unit: FableWin.pdb puts it in Engine_Primitive_Manager_Mesh_Base.obj directly after InitialiseCompositeSurfaces (index 14 / 15),
  Ego_d.pdb lists it in the same object, Ego_r.pdb has no out-of-line copy, and retail 0x00BED440 sits between that object's template COMDATs
  0x00BED2A0 and 0x00BED640. Leaf leafeq-equal (26 bytes); HAND map line for the old local `??0CCountedPointer@@QAE@XZ`.
- The four rows' behaviour tests are self-contained models and are left unchanged. No landed row includes the four row files.

**Headers.** All add-only and default off (build `--headers`: 16343 includers, 3 differ, all kit rows; HDR_AS_HEAD.txt):
- CVectorMap.h FABLE_RETAIL_CVECTORMAP_SWAP: `swap(CVectorMap&)` = vector::swap then std::swap of Dirty (FableWin 0x02EE5490, five more
  FableWin instances).
- CEngineInternalPrimitiveMorphInfo.h FABLE_RETAIL_CENGINEINTERNALPRIMITIVEMORPHINFO_COMPOSITE_SURFACES: the InitialiseCompositeSurfaces decl.
- CEngineSurfaceCompositionManager.h FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_ADDSURFACE: the AddSurface decl.
- CCompositeSurfaceCache.h FABLE_RETAIL_CCOMPOSITESURFACECACHE_SETCURRENTMORPH: inline SetCurrentMorph (FableWin 0x02D8C5F0).
- CCompositeSurfaceInfo.h FABLE_RETAIL_CCOMPOSITESURFACEINFO_SETCURRENTMORPH: inline SetCurrentMorph (assert + Cache->SetCurrentMorph,
  FableWin 0x02EE4460) and its includes.
- The two size asserts these insertions moved (CCompositeSurfaceCache.h, CEngineInternalPrimitiveMorphInfo.h) are pinned
  `FABLE_STATIC_ASSERT_AT(<old line>, ...)` by lane_merge/pin_asserts.py (GOTCHAS landing fz), so their typedef names are unchanged.
No flags changed.

**Names.** grep -F of the full spellings in the three PDB name sets: InitialiseCompositeSurfaces 7, AddSurface 8, ??0CCompositeSurfaceInfo 4,
GPSurfaceCompositionManager 1 (proven, no line). The LowerBound spelling is in none (PDBs are Dinkumware / ICF): DESCRIPTIVE.tsv adds it
(`one-source:caller-binding`). Old spellings: definer_check 8 deletes, 0 kept.

**Link items cleared.** 0x00BEEB80 (split_fixable); 0x00B2C460, 0x00BED2A0, 0x00BEEF90 (split_unknown). Definers reduced, still split:
0x00BEF5C0 and 0x00BA9FD0 (other stand-in binders 0x00BEF810 / 0x00BEF9A0 / 0x00BAA2B0), 0x006CADE0 (local self + CRetailVector binders),
0x01436EAC (other stand-in globals). 0x00BECBA0 takes its PDB spelling and moves split_unknown -> split_fixable (stand-in binders 0x00B9E570 /
0x00BD2B70 / 0x00BD2D50 remain). 0x00BED440 stays agree_pdb.

**Home changes.** 0x00BED440's ctor goes from a strong row definition to the unit's pick-any copy (Option S, OPTION_S.tsv). The tool also
lists the existing 0x00B2AF50 / 0x00B2B050 pair, unchanged. NOHOME_BOOK.tsv books the thin row's no-home ??_GCCompositeSurfaceInfo
copy (slot 0 of vftable 0x012A8154, reached by the ctor leaf) at 0x00BEDA30, the landed agree_pdb row of that spelling, so gate step 5 grades it
against retail (the addr: shape of P5C_HEAP_2 / CX1_PKLIST).

**In band / out of band.** All rows and targets are in band except 0x006CADE0 and 0x01436EAC (targets only) and copy home 0x0041C780 /
0x00405C10 / 0x004371F0 (homes only, no edit). None is in a pause file at build time.

**Moves.** EXPECTED_MOVES.tsv (5): 0x00B2C460 split_unknown -> agree_pdb; 0x00BECBA0 split_unknown -> split_fixable; 0x00BED2A0
split_unknown -> agree_descriptive; 0x00BEEB80 split_fixable -> agree_pdb; 0x00BEEF90 split_unknown -> agree_std (tracker run with the kit's
TABLE_CHANGES, SELF_SYMBOLS and DESCRIPTIVE lines applied).

**Left.** 0 lines.

## Landing
- Queue subject: `land: CEngineInternalPrimitiveMorphInfo::InitialiseCompositeSurfaces 0x00BECBA0 leaves its local model for the shared headers, binding reserve 0x00BEEB80; AddSurface 0x00B2C460 and CVectorMap<long, CCompositeSurfaceInfo>::LowerBound 0x00BED2A0 take their names, ctor 0x00BED440 joins the unit (Option S), 4 rows, 5 tracker moves`
- Body: `Link-first group 2 (account B, B3): 0x00BECBA0's local CCompositeSurfaceMap model bound stand-in reserve / overflow / sort / destroy / LowerBound / AddSurface spellings, splitting reserve 0x00BEEB80. It now builds on the shared CVectorMap / STLport / composite-surface headers (five default-off opt-ins, two moved asserts pinned) with its PDB self spelling; AddSurface 0x00B2C460 leaves a stand-in class for its PDB name, LowerBound 0x00BED2A0 leaves the ICF-folded CSkeletalMorph name for the CCompositeSurfaceInfo instance both retail callers bind (descriptive one-source:caller-binding), and the header-inline ctor 0x00BED440 becomes an Option S thin row of the unit that emits it. RELOCATION_MATCH / MATCH, shared COMDATs identical.`
