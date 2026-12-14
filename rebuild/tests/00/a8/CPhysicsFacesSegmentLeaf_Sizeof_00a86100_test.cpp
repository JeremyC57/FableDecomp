// Behaviour test for 0x00A86100 CPhysicsFacesSegmentLeaf::Sizeof (linked with the row object, which supplies Sizeof): the other
// virtual members and the destructor are test fixtures; Sizeof is reached by a qualified call from a derived class (it is protected).
#define FABLE_RETAIL_STLP_VECTOR_C
#include <stdio.h>
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#include "engine/CArray.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"
#include "engine/C3DVector.h"

bool CPhysicsFacesSegmentLeaf::HasChildren() const { return false; }
long CPhysicsFacesSegmentLeaf::GetNoFaces() const { return (long)TriangleListIndex.size(); }
void CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet(float, const C3DVector&, const C3DVector&, std::vector<long>&) const { }
CPhysicsFacesSegmentLeaf::~CPhysicsFacesSegmentLeaf() { }

struct CheckedLeaf : CPhysicsFacesSegmentLeaf {
    CheckedLeaf(const CArray<unsigned short>& input) : CPhysicsFacesSegmentLeaf(input) { }
    long Bytes() const { return CPhysicsFacesSegmentLeaf::Sizeof(); }
};

int main()
{
    unsigned spare = 0;
    for (unsigned trial = 0; trial < 300; ++trial) {
        CArray<unsigned short> input;
        unsigned count = trial % 97;
        for (unsigned i = 0; i < count; ++i) input.push_back((unsigned short)(trial * 31 + i));
        CheckedLeaf leaf(input);
        if (trial & 1) leaf.TriangleListIndex.push_back(7);   // the growth leaves capacity above size: Sizeof counts capacity
        if (leaf.TriangleListIndex.capacity() != leaf.TriangleListIndex.size()) ++spare;
        long want = 12 + 2 * (long)(leaf.TriangleListIndex.capacity());
        if (leaf.Bytes() != want) { printf("00a86100_TEST FAIL trial %u got %ld want %ld\n", trial, leaf.Bytes(), want); return 1; }
    }
    if (spare == 0) { printf("00a86100_TEST FAIL no trial had capacity above size\n"); return 1; }
    printf("00a86100_TEST PASS\n");
    return 0;
}
