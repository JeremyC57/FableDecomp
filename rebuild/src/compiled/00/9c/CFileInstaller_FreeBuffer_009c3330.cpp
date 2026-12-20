// 009c3330 CFileInstaller::FreeBuffer
// Leaf: ?FreeBuffer@CFileInstaller@@IAEXPAVCBufferChunk@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C3330; Ego_r.pdb / FableWin.pdb ?FreeBuffer@CFileInstaller@@IAEXPAVCBufferChunk@1@@Z (protected).
// Callees: KERNEL32 SetEvent (IAT 0x0143FDE0, twice).
// Clears the chunk's Used byte (+4), counts it back into AvailableBuffers (+0x30), drops AllocatedInputBuffers (+0x34) when the chunk
// was an input buffer (IsInput +5), then wakes both worker threads (Event +0x84, DecompressionEvent +0x88): engine/CFileInstaller.h.
// Rows 0x009C3FB0 / 0x009C3C20 expand the same inline text; this row emits retail's one out-of-line copy through the scaffolding
// helper (rule-3 home change form (a), protected member: explicit-instantiation address-of form).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_WIN32_OVERLAPPED_FILE_API_PASS27
#include <string.h>
#include "engine/CFileInstaller.h"
inline void CFileInstaller::FreeBuffer(CBufferChunk* pchunk)
{
    if (pchunk->Used)
    {
        pchunk->Used = false;
        ++AvailableBuffers;
        AllocatedInputBuffers -= (pchunk->IsInput ? 1 : 0);
        SetEvent(Event);
        SetEvent(DecompressionEvent);
    }
}
namespace {   // Fidelity: scaffolding, not retail (emits the inline protected member as this row's COMDAT; EXTRA_RULES 2026-11-20 form)
typedef void (CFileInstaller::*FreeBufferPtr)(CFileInstaller::CBufferChunk*);
template<FreeBufferPtr F> struct CAddressOfFreeBuffer { static FreeBufferPtr Get() { return F; } };
template struct CAddressOfFreeBuffer<&CFileInstaller::FreeBuffer>;
}
