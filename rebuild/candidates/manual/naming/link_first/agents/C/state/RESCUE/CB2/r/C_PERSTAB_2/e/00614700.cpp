// _global::GFSerialiseVectorBinaryOut<CUIRegionInfo>(CDataOutputStream& stream, vector<CTCInventoryMap::CUIRegionInfo>& value) -- write the element count, then every region-info record through its persist traits
// Leaf: ??$GFSerialiseVectorBinaryOut@VCUIRegionInfo@CTCInventoryMap@@@@YIXAAVCDataOutputStream@@AAV?$vector@VCUIRegionInfo@CTCInventoryMap@@V?$allocator@VCUIRegionInfo@CTCInventoryMap@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00614700, 78 bytes (+2 int3), `ret` (__fastcall: the stream in ecx, the
//   vector in edx). Caller: the CPersistContext transfer 0x006197D0 (CTCInventoryMap::UIRegionsInfo), whose binary-in
//   arm is GFSerialiseVectorBinaryIn<CUIRegionInfo> 0x00619560 (this chunk).
// Callees: CDataOutputStream::WriteSLONG 0x00993EB0 (the count), CPersistTraits<CTCInventoryMap::CUIRegionInfo>::
//   TransferBinaryOut 0x005FA610 (landed; `ret 8`, the stream and the record pointer).
// Label correction: the catalog `GFSerialiseVectorBinaryOut<CHeroMarriageInfo>` is propagated; the element is the
//   0x28-byte CTCInventoryMap::CUIRegionInfo (`imul 66666667h ; sar edx,4` = divide by 40) and the traits callee names it.
// Shape: the generic template of the landed 0x005C12A1 / 0x0046AFF4: the traits local is 0x28 bytes and never written,
//   i.e. CPersistTraits<T> holds an uninitialised `T DefaultVal` (CUIRegionInfo is a POD); the loop is strength-reduced
//   (byte offset in ebx, opened inside the count guard; count down in esi). Speed TU, no pragma.
// Class (account C, 2026-12-26): on the shared headers (engine/CTCInventoryMap.h, CPersistTraits.h, CDataOutputStream.h), without a local writer; name as in FableWin.pdb.
// Naming (WN1C wfn1, 2026-12-01): the traits callee 0x005FA610 binds its Ego_r.pdb self
//   ?TransferBinaryOut@?$CPersistTraits@VCUIRegionInfo@CTCInventoryMap@@@@QAEXAAVCDataOutputStream@@ABVCUIRegionInfo@CTCInventoryMap@@@Z
//   (non-const member, the stream as CDataOutputStream&, the record by const reference: engine/CPersistTraits.h
//   FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF's form); was ...@@QBEXAAUCDataOutputStreamWriter@@PBV... Pointer -> reference (R489-3).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPersistContext.h"
#include "engine/CDataOutputStream.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CTCInventoryMap.h"

template <class T>
void __fastcall GFSerialiseVectorBinaryOut(CDataOutputStream& stream, std::vector<T>& value)
{
    CPersistTraits<T> traits;
    long count = value.size();
    stream.WriteSLONG(count);
    for (long i = 0; i < count; ++i)
        traits.TransferBinaryOut(stream, value[i]);
}
template void __fastcall GFSerialiseVectorBinaryOut<CTCInventoryMap::CUIRegionInfo>(CDataOutputStream& stream, std::vector<CTCInventoryMap::CUIRegionInfo>& value);
