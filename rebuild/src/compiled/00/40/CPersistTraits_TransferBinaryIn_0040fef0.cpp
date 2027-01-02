// CPersistTraits<ETutorialCategory>::TransferBinaryIn(CMemoryDataInputStream& is, ETutorialCategory& val) -- read one 4-byte value through the inline CDataInputStream::Read into a local, then copy it to the output
// Leaf: ?TransferBinaryIn@?$CPersistTraits@W4ETutorialCategory@@@@QAEXAAVCMemoryDataInputStream@@AAW4ETutorialCategory@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0040FEF0, 129 bytes, thiscall `ret 8` (`this` is not read); speed TU, no frame pointer.
// Identity: the landed caller 0x00452045 calls this address as this symbol (rebuild/oracles/reloc_bindings.tsv); Ego_r.pdb and FableWin.pdb have the symbol.
// Callee: CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (when the current chunk runs out).
// Form: explicit instantiation of the shared engine/CPersistTraits.h body, as CPersistTraits<long> 0x0040FE60. Pick-any like that one.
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
enum ETutorialCategory { };   // the Ego_r enumeration (only its 4-byte size matters here)
template void CPersistTraits<ETutorialCategory>::TransferBinaryIn(CMemoryDataInputStream&, ETutorialCategory&);
