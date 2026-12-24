// std::vector::push_back(const CBodyPartMesh& x) -- (vector<CRandomAppearanceMorph::CBodyPartMesh>) STLport push_back of a 24-byte body-part mesh (mesh index, priority, texture-morph vector map)
// Leaf: ?push_back@?$vector@VCBodyPartMesh@CRandomAppearanceMorph@@V?$allocator@VCBodyPartMesh@CRandomAppearanceMorph@@@std@@@std@@QAEXABVCBodyPartMesh@CRandomAppearanceMorph@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086E880, 87 bytes, thiscall, `ret 4`.
// Identity: the manifest's "PushBack_CEntry_24byte" is descriptive. Ego_r.pdb CRandomAppearanceMorph::CBodyPartMesh is
//   { long MeshIndex; long Priority; CVectorMap<unsigned long, CTextureMorph> TextureMorphs; } (24 bytes in retail:
//   the CVectorMap is its 12-byte vector base, the empty Compare +0xC and Dirty +0xD); CRandomAppearanceMorph::BodyParts
//   is CArray<CArray<CBodyPartMesh> >, and the only caller 0x0086BE16 (landed 0x0086BDE0) pushes
//   CBodyPartMesh(mesh, priority) onto BodyParts[layer].
// Callees: vector<pair<unsigned long, CTextureMorph> >::vector(const vector&) 0x00673E10 (the map's base copy),
//   vector<CBodyPartMesh>::_M_insert_overflow(pos, x, __false_type, 1, true) 0x0086E3B0.
// Shape: STLport 4.6 push_back; the implicit CBodyPartMesh copy constructor copies the two longs, then the CVectorMap's
//   implicit one: the out-of-line vector copy (source/destination +8 kept in esi/edi), nothing for the empty
//   comparator, then the Dirty byte. The overflow's same-TU noinline stand-in homes the tag in x's argument slot.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"

typedef CRandomAppearanceMorph::CBodyPartMesh TElement;
template void std::vector<TElement>::push_back(const TElement&);
