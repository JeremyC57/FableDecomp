// CPersistTraits<CAtmosBankEntry>::TransferBinaryIn(CMemoryDataInputStream& stream, CAtmosBankEntry& value) -- binary read of one entry
// Leaf: ?TransferBinaryIn@?$CPersistTraits@VCAtmosBankEntry@@@@QAEXAAVCMemoryDataInputStream@@AAVCAtmosBankEntry@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0046B0D6. 110 bytes, `ret 8`
// Identity: descriptive (rebuild/oracles/descriptive_names.tsv): the PDBs keep only the value-returning overload of this instance; the void form is the one all
//   other instances have. Only caller GFSerialiseVectorBinaryIn<CAtmosBankEntry> 0x0046B03A.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRING_TRANSFER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS
#define FABLE_RETAIL_CSOUNDDEF_ENTRY_CTORS            // default constructors of the entry classes
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CSoundDef.h"
#include "engine/CPersistTraits.h"
#pragma optimize("y", off)                       // after the includes (GOTCHAS F519-3)
#pragma optimize("s", on)

template<> void CPersistTraits<CAtmosBankEntry>::TransferBinaryIn(CMemoryDataInputStream& stream, CAtmosBankEntry& value)
{
    value.ID = stream.ReadULONG();
    value.Filename.TransferBinaryIn(stream);
}
