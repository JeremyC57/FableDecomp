// GFSerialiseVectorBinaryOut<CObjectFamilyEntry>(CDataOutputStream& stream, std::vector<CObjectFamilyEntry>& entries) -- write the count, then the object index and the probability (as a float) of every entry
// Leaf: ??$GFSerialiseVectorBinaryOut@VCObjectFamilyEntry@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCObjectFamilyEntry@@V?$allocator@VCObjectFamilyEntry@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046C2D2, __fastcall.
// Name: all three PDB name sets. Its only caller is the save branch of CPersistContext::TransferVector<CObjectFamilyEntry> 0x0046C2A4.
#pragma optimize("s", on)
#define FABLE_RETAIL_REWARD_PICKUP_PASS27
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "stlport/fable_containers.h"
#include "engine/CObjectFamilyDef.h"
#include "engine/CDataOutputStream.h"

template <class T> void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T>& entries);
template <> void __fastcall GFSerialiseVectorBinaryOut<CObjectFamilyEntry>(CDataOutputStream& stream, std::vector<CObjectFamilyEntry>& entries)
{
    const long count = entries.size();
    stream.WriteSLONG(count);
    for (long i = 0; i < count; ++i) {
        const CObjectFamilyEntry& entry = entries[i];
        stream.WriteSLONG(entry.Object);
        stream.WriteFloat((float)entry.Probability);
    }
}
