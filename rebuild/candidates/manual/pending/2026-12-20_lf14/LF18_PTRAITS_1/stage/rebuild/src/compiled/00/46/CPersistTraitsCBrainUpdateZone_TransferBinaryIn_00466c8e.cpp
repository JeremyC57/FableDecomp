// CPersistTraits<CBrainUpdateZone>::TransferBinaryIn(CMemoryDataInputStream& stream, CBrainUpdateZone& value) -- binary read of one brain update zone: Distance, UpdateFrequency, InterruptionFrequency through the inlined 4-byte stream read
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCBrainUpdateZone@@@@QAEXAAVCMemoryDataInputStream@@AAVCBrainUpdateZone@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00466C8E, 270 bytes, `ret 8` (traits `this` unused).
// Identity: Ego_r.pdb and FableWin.pdb ?TransferBinaryIn@?$CPersistTraits@VCBrainUpdateZone@@@@QAEXAAVCMemoryDataInputStream@@AAVCBrainUpdateZone@@@Z
//   (the PDBs pass both by reference; the HEAD spelling had the pointer form, respelled in kit LF18_PTRAITS_1). Its only caller is
//   GFSerialiseVectorBinaryIn<CBrainUpdateZone> 0x00466BEB (call at 0x00466C7E), reached from CBrainDef::Transfer 0x00466B37 (CBrainDef vtable
//   0x0123520C) through 0x00466B65 on this+0x54 = CBrainDef::UpdateZones (Ego_r vector<CBrainUpdateZone>); vector<CBrainUpdateZone>::erase
//   0x00466DE5 follows. Byte-identical to CPersistTraits<CMusicSetEntry>::TransferBinaryIn 0x0046BA4B (both element types are three longs).
// Callee: 0x00993CA0 CDataInputStream::ReadWithSrcChunkOverflow(unsigned char*, long) when the chunk runs out.
// Shape: CMemoryDataInputStream::Read inlined three times through ReadSLONG (each long read into the dead stream-argument slot [ebp+8]).
//   EBP frame + size TU (`#pragma optimize("y", off)` + `("s", on)`), as the HEAD row.
// Linkage: Ego_r's line records put the body in brain_def.hpp (lines 126-130), a header body (pick-any in retail); this row keeps the landed
//   family form of 0x0067F430 (a strong explicit specialisation of the shared CPersistTraits<T> member), family-wide follow-up.
#include "fable_compiler.h"
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_FLIGHT_PASS29                  // CBrainUpdateZone (Ego_r layout: Distance +0, UpdateFrequency +4, InterruptionFrequency +8)
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#include "engine/CBrainUpdateZone.h"

template<> void CPersistTraits<CBrainUpdateZone>::TransferBinaryIn(CMemoryDataInputStream& stream, CBrainUpdateZone& value)
{
    value.Distance = stream.ReadSLONG();
    value.UpdateFrequency = stream.ReadSLONG();
    value.InterruptionFrequency = stream.ReadSLONG();
}
