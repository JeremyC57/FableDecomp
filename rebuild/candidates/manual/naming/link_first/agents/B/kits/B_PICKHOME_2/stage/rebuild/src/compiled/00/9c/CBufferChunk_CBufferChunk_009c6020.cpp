// 009c6020 CFileInstaller::CBufferChunk::~CBufferChunk
// Leaf: ??1CBufferChunk@CFileInstaller@@QAE@XZ
// Flags: /d2inlT114
// Inline-budget: /d2inlT114 (kept from the landed row; EXTRA_RULES 2026-11-08 preference 2): retail expands the header inlines
//   CMemoryAllocator::Deallocate and Destroy here; at the default threshold both stay calls (DIFFER 69v98).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C6020; Ego_r.pdb ??1CBufferChunk@CFileInstaller@@QAE@XZ (CFileInstaller::CBufferChunk,
// 8 bytes: Mem +0, Used +4, IsInput +5; engine/CFileInstaller.h). Callee: CMemoryAllocator::Deallocate (inline: the allocator's
// synchronised free) when Mem is set.
// Row 0x009C6D60 (std::__destroy_aux) expands the same inline destructor and emits it as a pick-any copy; this row emits retail's
// out-of-line copy (rule-3 home change form (a): inline here, emitted through the scaffolding below; a destructor has no address, so the
// helper's array delete passes it by address).
#include "fable_compiler.h"
#define FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE
#include "engine/CMemoryAllocator.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#include <string.h>
#include "engine/CFileInstaller.h"
inline CFileInstaller::CBufferChunk::~CBufferChunk()
{
    if (Mem)
        CMemoryAllocator::Deallocate(Mem);
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline destructor as this row's COMDAT: array delete takes its address)
template<int N> struct CEmitBufferChunkDtor { static void Destroy(CFileInstaller::CBufferChunk* p) { delete[] p; } };
template struct CEmitBufferChunkDtor<0>;
}
