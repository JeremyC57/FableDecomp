// C3DMeshFilePartitionChunk::ReadFromFile(CDataInputStream&, unsigned long, CChunkedFileLoader&): read a new partition element and keep it
// Leaf: ?ReadFromFile@C3DMeshFilePartitionChunk@@UAEXAAVCDataInputStream@@KAAVCChunkedFileLoader@@@Z
// Name: Ego_r.pdb and FableWin.pdb; slot 7 of the class table 0x0129EF4C.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC2970, 80 bytes.
// Callees: operator new 0x00BFEA1A, C3DMeshPartitionElement::ReadFromFile 0x00AC21E0, CCountedPointer<C3DMeshPartitionElement>::Reset 0x00AC38A0.
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_C3DMESHFILEPARTITIONCHUNK
#include "engine/C3DMeshFilePartitionChunk.h"
#include "engine/C3DBoundingBox.h"
#include "engine/C3DBoundingSphere.h"

class C3DMeshPartitionElement { public:                 // as in its own ReadFromFile 0x00AC21E0
    C3DBoundingBox           BoundingBox;      // +0x00
    long                     StartTriangle;    // +0x18
    long                     TriangleCount;    // +0x1C
    C3DMeshPartitionElement* SubElements[2];   // +0x20
    C3DBoundingSphere        BoundingSphere;   // +0x28
    C3DMeshPartitionElement() { SubElements[0] = 0; SubElements[1] = 0; StartTriangle = 0; TriangleCount = 0; }
    void ReadFromFile(CDataInputStream& in);           // 0x00AC21E0
};

void C3DMeshFilePartitionChunk::ReadFromFile(CDataInputStream& in, unsigned long, CChunkedFileLoader&)
{
    C3DMeshPartitionElement* element = new C3DMeshPartitionElement;
    element->ReadFromFile(in);
    PartitionTree.Reset(element);
}
