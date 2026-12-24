// C3DMeshFilePartitionChunk::CreateNewInstance() const -- hands `new C3DMeshFilePartitionChunk` (inline ctor: CChunkedFileChunk("MPRT") + null counted pointer, 0x18 bytes) to InitNewInstance (slot 10)
// Leaf: ?CreateNewInstance@C3DMeshFilePartitionChunk@@UBEPAVCChunkedFileChunk@@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pData->Data, m_pInfo->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AC29C0, length 76 bytes.
// Callees: 0x00BFEA1A operator new, 0x00AA7590 CChunkedFileChunk ctor, vslot +0x28
//
#define FABLE_RETAIL_C3DMESHFILEPARTITIONCHUNK
#include "engine/C3DMeshFilePartitionChunk.h"

CChunkedFileChunk* C3DMeshFilePartitionChunk::CreateNewInstance() const
{
    return InitNewInstance(new C3DMeshFilePartitionChunk);
}
