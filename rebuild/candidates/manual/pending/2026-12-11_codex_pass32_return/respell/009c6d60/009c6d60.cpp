// Leaf: ??$__destroy_aux@PAVCBufferChunk@CFileInstaller@@@std@@YIXPAVCBufferChunk@CFileInstaller@@0ABU__false_type@0@@Z
// Flags: /d2inlT114
// Inline-budget: native 009C6020 requires the NF145 threshold for the separately emitted chunk destructor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#define FABLE_RETAIL_CRITICAL_SECTION_LOCK_METHODS_PASS32
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#define FABLE_RETAIL_FILE_INSTALLER_SHUTDOWN_PASS32
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CMEMORYALLOCATOR_DEALLOCATE
#include "engine/CMemoryAllocator.h"
#include "engine/CFileInstaller.h"

inline CFileInstaller::CBufferChunk::~CBufferChunk()
{
    if (Mem)
        CMemoryAllocator::Deallocate(Mem);
}

template void FABLE_FASTCALL std::__destroy_aux(CFileInstaller::CBufferChunk*,
    CFileInstaller::CBufferChunk*, const std::__false_type&);
