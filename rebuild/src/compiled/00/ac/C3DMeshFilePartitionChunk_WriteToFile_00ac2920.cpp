// C3DMeshFilePartitionChunk::WriteToFile(CDataOutputStream&, CChunkedFileSaver&) const: the partition tree writes itself
// Leaf: ?WriteToFile@C3DMeshFilePartitionChunk@@UBEXAAVCDataOutputStream@@AAVCChunkedFileSaver@@@Z
// Name: Ego_r.pdb and FableWin.pdb; slot 8 of the class table 0x0129EF4C.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC2920.
#define FABLE_RETAIL_C3DMESHFILEPARTITIONCHUNK
#include "engine/C3DMeshFilePartitionChunk.h"
class C3DMeshPartitionElement { public: void WriteToFile(CDataOutputStream& out) const; };

void C3DMeshFilePartitionChunk::WriteToFile(CDataOutputStream& out, CChunkedFileSaver&) const
{
    PartitionTree->WriteToFile(out);
}
