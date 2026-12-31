// std::vector::resize(unsigned int new_size) -- STLport one-argument resize of the file installer's buffer-chunk vector: resize(n, CBufferChunk()) with the empty chunk destroyed on both exits
// Leaf: ?resize@?$vector@VCBufferChunk@CFileInstaller@@V?$allocator@VCBufferChunk@CFileInstaller@@@std@@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C7850, 103 bytes (+ int3 padding), `__fastcall` (this stays in ecx), `ret 4`.
// Identity: element CFileInstaller::CBufferChunk (Ego_r.pdb { uchar* Mem; bool Used; bool IsInput; }, 8 bytes; the
//   BufferChunks member is CArray<CFileInstaller::CBufferChunk>, whose resize is the inherited vector one); the one caller
//   0x009C532D is the landed CFileInstaller::InitBuffers 0x009C5310, the erase callee the landed
//   vector<CFileInstaller::CBufferChunk>::erase 0x009C7150, the temporary's destructor the landed ~CBufferChunk 0x009C6020.
//   The default constructor zeroes Mem and Used only (`mov [t],eax ; mov byte [t+4],al`). The catalog's
//   "vector<CIntelligentPointer<NParticleEngine::CParticleEmitter>>::resize" is propagated.
// Callees: vector::erase(first, last) 0x009C7150, vector::_M_fill_insert(pos, n, x) 0x009C75A0, ~CBufferChunk 0x009C6020.
// Shape: STLport 4.6 `resize(n) { resize(n, _Tp()); }` over the inline `resize(n, x) { if (n < size()) erase(begin() + n,
//   end()); else insert(end(), n - size(), x); }`: the default element in the 8-byte frame (Mem and Used zeroed between the size loads), its address pushed
//   to the fill-insert, and its destructor on both exits.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#include "stlport/fable_containers.h"
#include "engine/CFileInstaller.h"
inline CFileInstaller::CBufferChunk::CBufferChunk() : Mem(0), Used(false) { }
template void std::vector<CFileInstaller::CBufferChunk>::resize(unsigned int);
