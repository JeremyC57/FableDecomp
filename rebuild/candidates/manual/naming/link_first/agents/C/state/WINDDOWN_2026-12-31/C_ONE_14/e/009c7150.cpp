// std::vector<CFileInstaller::CBufferChunk>::erase(first, last) -- the Dinkumware range erase over 8-byte chunks: copy [last, end) down to `first` (two words per element), destroy the tail (0x009C6D60), shrink, return `first`
// Leaf: ?erase@?$vector@VCBufferChunk@CFileInstaller@@V?$allocator@VCBufferChunk@CFileInstaller@@@std@@@std@@QAEPAVCBufferChunk@CFileInstaller@@PAV34@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C7150, length 80 bytes.
// Callees: `_Destroy_range<std::allocator<CFileInstaller::CBufferChunk>>` @ 0x009C6D60 (`__fastcall`: the new end in ecx, the old end in edx, a default-constructed
// allocator temporary bound to the `const&` parameter by address -- the temporary lives in the dead `first` argument slot). Shape: the element count `(end - last) >> 3`, the copy loop addressing the
// source as `[dest + (last - first)]`, `ret 8`. The manifest label "CFileInstaller::CFileInstaller::RemoveRange" is the enclosing class's.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CFileInstaller.h"
template CFileInstaller::CBufferChunk* std::vector<CFileInstaller::CBufferChunk>::erase(CFileInstaller::CBufferChunk*, CFileInstaller::CBufferChunk*);
