// CRenderStateManager::`scalar deleting destructor'(unsigned int flags) -- this class's vtable (0x0129C978), the global instance pointer (0x013CB508) and the word at +4 cleared, then CBaseClassNonCopyable::~ (0x0099A300) and free for flag bit 0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A07980, length 48 bytes.
// Leaf: ??_GCRenderStateManager@@UAEPAXI@Z
// The chunk label is propagated; the vtable (0x0129C978) names the class. Shape: the vtable store, the members, `test byte ptr [esp+8],1`, `ret 4`.
#include "fable_compiler.h"
void __cdecl operator delete(void* block);         // 0x00BFE9BC
class CRenderStateManager;
// Naming (NF481 gen): 0x013CB508 ?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A (was ?g_pRenderStateManager_013cb508@@3PAVCRenderStateManager@@A, DATA)
class CRenderStateManager;  // NF481: forward declaration
class CRenderStateCaptureBlock { friend class ::CRenderStateManager; private: static CRenderStateManager * StateManager; };  /* NF481: PDB declaration (bodiless, r3) */   // 0x013CB508
// Copies (GEN5, 2026-12-22): CBaseClassNonCopyable is the shared header class now. Its constructor is out of line (0x0099A2F0), as in retail, so this unit no longer emits a vftable
//   of that base with a copy of its deleting destructor (0x0099A470) that calls the destructor where retail expands it.
#include "engine/CBaseClassNonCopyable.h"
class CRenderStateManager : public CBaseClassNonCopyable { public:              // vtable 0x0129C978
    void* m_4;                                     // +0x04
    FABLE_FORCEINLINE virtual ~CRenderStateManager()
    {
        CRenderStateCaptureBlock::StateManager = 0;
        m_4 = 0;
    }
};

void* MakeOne_00a07980()                                 // forces the vtable (and so the scalar deleting destructor) into the object; not part of the retail body
{
    return new CRenderStateManager;
}