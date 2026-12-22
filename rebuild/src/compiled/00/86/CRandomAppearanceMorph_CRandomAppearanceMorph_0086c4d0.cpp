// CRandomAppearanceMorph::CRandomAppearanceMorph() -- empty morph tables, then three body-part slots in both per-body-part arrays
// Grade: RELOCATION_MATCH (RTM 3077), on engine/CRandomAppearanceMorph.h: STLport's end-of-storage proxy puts the `lea edi,[esi+0Ch]` between the +0x1c and +0x20 zero stores as in retail
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0086C4D0, length 106 bytes.
// Callees: std::vector<CArray<CBodyPartMesh> >::resize(size_type, const T&) @ 0x0086EDE0, std::vector<CBodyPartMesh>::~vector @ 0x006755A0 (the default-value
// temporary: ~CArray is inline and adds nothing), std::vector<CVectorMap<unsigned long, CTextureMorph> >::resize(size_type) @ 0x0086EA80; each by its landed name.
// Pick-any: ??1?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@QAE@XZ (the wrapper level over ~vector, inlined at every call here; VC7.1 still emits a copy, nothing refers to it. The landed 0x00675B10 emits the same).
// Layout (Ego_r.pdb names, retail offsets: retail CArray<T> is 12 bytes {first, last, end} where the PDB's is 16):
// BodyParts +0x00, BodyPartTextureMorphs +0x0c, CVectorMap SkeletalMorphs +0x18 {vector +0x18, Compare +0x24,
// bool Dirty +0x25}, CVectorMap GeneralTextureMorphs +0x28 {vector, Compare +0x34, Dirty +0x35},
// MaxTextureGroupID +0x38.
// Shape: every member is zero-initialised in declaration order with one zero register (the empty comparator has a
// user constructor, so +0x24/+0x34 are not stored); the first resize takes an explicit default-constructed
// temporary (built in the frame, destroyed out of line), the second is the one-argument resize.
// Leaf: ??0CRandomAppearanceMorph@@QAE@XZ
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTTRAITS_CREATURE_FULL_TYPES_PASS22   // declares the constructor
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE          // 0x006755A0
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY  // 0x0086EDE0
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL         // 0x0086EA80
#define FABLE_RETAIL_CVECTORMAP_CTOR                      // clears Dirty
#include "stlport/fable_map.h"
#include "engine/CRandomAppearanceMorph.h"

CRandomAppearanceMorph::CRandomAppearanceMorph()
    : MaxTextureGroupID(0)
{
    BodyParts.resize(3, CArray<CBodyPartMesh>());
    BodyPartTextureMorphs.resize(3);
}