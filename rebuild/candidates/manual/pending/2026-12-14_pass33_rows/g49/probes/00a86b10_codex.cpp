// Leaf: ??0CPhysicsFacesSegmentLeaf@@QAE@ABV?$CArray@G@@@Z
// Flags: /O2 /Oy /W3
// Ego_r 00C09D00 and 00C0A1A0. Instantiating the constructor also emits
// the two destructor bodies needed by its five-slot virtual table.
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_FACE_LEAF_MEMBERS_PASS33
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#include "engine/CArray.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"
namespace {
template<class Leaf> struct LeafConstruction {
    static Leaf* Create(const CArray<unsigned short>& indices) { return new Leaf(indices); }
};
template struct LeafConstruction<CPhysicsFacesSegmentLeaf>;
}
