// GFSerialiseVectorBinaryOut<CBrainUpdateZone>(CDataOutputStream&, std::vector<CBrainUpdateZone>&) -- the count, then every element
// Leaf: ??$GFSerialiseVectorBinaryOut@VCBrainUpdateZone@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCBrainUpdateZone@@V?$allocator@VCBrainUpdateZone@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00466B93, size-optimised unit.
// Identity: called by CPersistContext::TransferVector 0x00466B65 for vector<CBrainUpdateZone>; its reader is 0x00466BEB.
// The template body is that of engine/CPersistTraits.h. Was a local copy with the made-up stream class CDataOutputStreamWriter.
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
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#define FABLE_RETAIL_GFSERIALISEVECTORBINARYOUT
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
template <> FABLE_FORCEINLINE void CPersistTraits<CBrainUpdateZone>::TransferBinaryOut(CDataOutputStream& os, const CBrainUpdateZone& value)
{
    os.WriteSLONG(value.Distance);
    os.WriteSLONG(value.UpdateFrequency);
    os.WriteSLONG(value.InterruptionFrequency);
}
#pragma optimize("s", on)                         // after the includes (GOTCHAS F519-3)

template void FABLE_FASTCALL GFSerialiseVectorBinaryOut(CDataOutputStream&, std::vector<CBrainUpdateZone>&);
