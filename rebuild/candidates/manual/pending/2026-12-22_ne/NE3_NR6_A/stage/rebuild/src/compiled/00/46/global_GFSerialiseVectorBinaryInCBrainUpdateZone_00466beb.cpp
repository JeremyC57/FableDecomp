// GFSerialiseVectorBinaryIn<CBrainUpdateZone>(CMemoryDataInputStream& stream, vector<CBrainUpdateZone>& vec) -- read the element count, resize the vector, then read every entry through its traits
// Leaf: ??$GFSerialiseVectorBinaryIn@VCBrainUpdateZone@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCBrainUpdateZone@@V?$allocator@VCBrainUpdateZone@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00466BEB, 155 bytes, `ret` (__fastcall).
// Identity: Ego_r.pdb / FableWin.pdb name this instance; called by CPersistContext::TransferVector<CBrainUpdateZone> 0x00466B65.
// Callees: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, vector<T>::resize 0x00466D9C (two arguments, out of line), CPersistTraits<T>::TransferBinaryIn 0x00466C8E.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYIN
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_PALETTE_BUILD_PASS30             // resize(n) expanded here
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
class CBrainUpdateZone {                                   // 12 bytes (Ego_r.pdb); the constructor is the one resize(n) and the traits run here
public:
    long Distance;                                          // +0x00
    long UpdateFrequency;                                   // +0x04
    long InterruptionFrequency;                             // +0x08
    CBrainUpdateZone() : Distance(0), UpdateFrequency(0), InterruptionFrequency(0) {}
};
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

template void FABLE_FASTCALL GFSerialiseVectorBinaryIn(CMemoryDataInputStream&,std::vector<CBrainUpdateZone>&);
