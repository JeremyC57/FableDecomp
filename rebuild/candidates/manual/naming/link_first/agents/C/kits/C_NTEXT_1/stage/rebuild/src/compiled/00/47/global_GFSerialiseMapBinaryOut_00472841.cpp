// GFSerialiseMapBinaryOut<CCharString, long>(CDataOutputStream& os, const std::map<long, CCharString>& m) -- the count, then every key and string
// Leaf: ??$GFSerialiseMapBinaryOut@VCCharString@@JU?$less@J@std@@@@YIXAAVCDataOutputStream@@ABV?$map@JVCCharString@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCCharString@@@std@@@3@@std@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00472841, 85 bytes.
// Used for CGlobalDef::ConversationCameras. The traits object of the strings holds a default string: its constructor 0x0099E4B0 and destructor 0x0099EAE0
// run here. Callees else: WriteSLONG 0x00993EB0, WriteNullTerminatedString 0x00995AE0, std::_Rb_global<bool>::_M_increment 0x004292C0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29
#define FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYOUT
#define FABLE_RETAIL_GFSERIALISEMAPBINARYOUT
#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

template void FABLE_FASTCALL GFSerialiseMapBinaryOut<CCharString, long, std::less<long> >(
    CDataOutputStream&, const std::map<long, CCharString>&);
