#ifndef FABLE_ENGINE_COPINIONTRANSIENTOFFSET_H
#define FABLE_ENGINE_COPINIONTRANSIENTOFFSET_H
// COpinionTransientOffset: one temporary change of a creature's opinion of the hero. Ego_r.pdb member names and offsets (24 bytes, no base, no virtuals);
// retail has the same 0x18 bytes: the constructor 0x006815F0 clears six dwords and TransferBinaryIn 0x004793F8 reads 0x18 bytes in one go.
#include "rebuild_abi.h"
#include "engine/EOpinion.h"
class CMemoryDataInputStream;
class COpinionTransientOffset {
public:
    COpinionTransientOffset();                                 // 0x006815F0
    COpinionTransientOffset(const COpinionTransientOffset&);   // 0x00471C9A (Ego_r.pdb + FableWin.pdb ??0COpinionTransientOffset@@QAE@ABV0@@Z)
    void TransferBinaryIn(CMemoryDataInputStream& stream);     // 0x004793F8
    EOpinion Opinion;                                          // +0x00
    float    OffsetPerFrameRunIn;                              // +0x04
    long     FramesToRunIn;                                    // +0x08
    long     FramesOfCappedPeak;                               // +0x0C
    float    OffsetPerFrameRunOut;                             // +0x10
    long     FramesToRunOut;                                   // +0x14
};
FABLE_STATIC_ASSERT(sizeof(COpinionTransientOffset) == 0x18);
#endif
