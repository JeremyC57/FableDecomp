// CPersistTraits<long>::TransferBinaryIn(CMemoryDataInputStream& is, long& val) -- read one 4-byte value through the inline CDataInputStream::Read into a local, then copy it to the output
// Leaf: ?TransferBinaryIn@?$CPersistTraits@J@@QAEXAAVCMemoryDataInputStream@@AAJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040FE60, 129 bytes, thiscall `ret 8` (`this` is not read); speed TU, no frame pointer.
// Identity: ?TransferBinaryIn@?$CPersistTraits@J@@QAEXAAVCMemoryDataInputStream@@AAJ@Z (FableWin.pdb 0x018981E0); 0x0045C95A and other landed readers bind this name here.
// Callee: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (when the current chunk runs out).
// Shape: Read widens position + size to __int64 and rejects it outside [0, 0x7FFFFFFF]; the local is homed in the dead stream-argument slot, and the copy to the output is
//   duplicated at each exit of the range check.
// Form: explicit instantiation of the shared engine/CPersistTraits.h body.
#define FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_BOOL_CLASS
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYIN_BODY
#include "engine/CMemoryDataInputStream.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistTraits.h"
template void CPersistTraits<long>::TransferBinaryIn(CMemoryDataInputStream&, long&);
