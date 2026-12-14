#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_STLP_VECTOR_C
#include <stdio.h>
#include <new>
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#define FABLE_RETAIL_FACE_LEAF_CTOR_PASS33
#include "engine/CArray.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"

static unsigned long stamp[65536];
unsigned long g_PhysicsFacesQueryStamp;
unsigned long* g_PhysicsFacesTriangleStamps=stamp;
#ifndef FABLE_TEST_WITH_FACE_METHODS

inline bool CPhysicsFacesSegmentLeaf::HasChildren() const { return false; }
inline long CPhysicsFacesSegmentLeaf::GetNoFaces() const { return TriangleListIndex.size(); }
inline void CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet(float, const C3DVector&,
        const C3DVector&, std::vector<long>& faces) const
{
    for (long i=0; i<GetNoFaces(); ++i) {
        unsigned short index = TriangleListIndex[i];
        if (stamp[index]!=g_PhysicsFacesQueryStamp) {
            stamp[index]=g_PhysicsFacesQueryStamp;
            faces.push_back(index);
        }
    }
}

#endif
#include "engine/C3DVector.h"
struct CheckedLeaf : CPhysicsFacesSegmentLeaf {
    CheckedLeaf(const CArray<unsigned short>& input) : CPhysicsFacesSegmentLeaf(input) {}
    void gather(std::vector<long>& hits) const {C3DVector point;GetPossibleCollisionSet(0,point,point,hits);}
    bool check() const {
        if (CPhysicsFacesSegmentLeaf::HasChildren()) return false;
        if (CPhysicsFacesSegmentLeaf::GetNoFaces() != 3) return false;
        if (CPhysicsFacesSegmentLeaf::Sizeof() != 18) return false;
        C3DVector point;
        std::vector<long> faces;
        ++g_PhysicsFacesQueryStamp;
        CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet(0,point,point,faces);
        return faces.size()==2 && faces[0]==41 && faces[1]==85;
    }
};
int main()
{
    CArray<unsigned short> triangle;
    triangle.push_back(41);triangle.push_back(85);triangle.push_back(41);
    CheckedLeaf first(triangle);
    if (!first.check()) return 5;
    for (unsigned trial=0;trial<2048;++trial) {
        CArray<unsigned short> input;
        unsigned count = trial%129;
        for (unsigned i=0;i<count;++i)
            input.push_back(static_cast<unsigned short>(trial*537 + i*11));
        CPhysicsFacesSegmentLeaf* p = new CPhysicsFacesSegmentLeaf(input);
        CIPhysicsFacesSegmentBase* base = p;
        if (base->HasChildren() || base->GetNoFaces() != long(count)) return 1;
        if (base->Sizeof()!=long(12+count*2)) return 2;
        ++g_PhysicsFacesQueryStamp;
        std::vector<long> hits;
        CheckedLeaf probe(input);
        probe.gather(hits);
        probe.gather(hits);
        if(hits.size()!=count)return 6;
        for(unsigned k=0;k<count;++k)if(hits[k]!=input[k])return 7;
        if (count && input.begin()==p->TriangleListIndex.begin()) return 3;
        for (unsigned j=0;j<count;++j) {
            unsigned short before=input[j];
            input[j]^=0xffff;
            if (p->TriangleListIndex[j]!=before) return 4;
        }
        delete base;
    }
    puts("00a86b10_TEST PASS");
    return 0;
}
