// CEngineLandscapePatch::`scalar deleting destructor'(unsigned int flags) -- the inlined destructor (Clear, release of the counted resource pointer at +0x40/+0x44, CMovableResource vtable) then, for flag bit 0, frees the patch through the landscape memory manager
// Leaf: ??_GCEngineLandscapePatch@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF5D30, length 100 bytes; the manifest's "~CEngineLandscapePatch" label is the
// plain destructor's name propagated onto this deleting twin.
// Callees: CEngineLandscapePatch::Clear @ 0x00BF38F0 (right after the CEngineLandscapePatch vtable store 0x012A8200), the
// count block's `__fastcall` destroy function at +4 (object at +8) when the count reaches zero, operator delete @ 0x00BFE9BC
// for the block, CEngineLandscapeMemoryManager::FreeVirtual @ 0x00BD9B90 (engine 0x01436EA8 -> +0x6B0) for the patch.
// Shape: the body of the landed plain destructor @ 0x00BF3A40 inlined (the release re-reads the block pointer after the
// decrement), then VC's `test byte ptr [esp+8],1` is hoisted above the zero stores and the CMovableResource vtable store
// (0x0129B860); the class's own inline `operator delete` frees through the landscape manager. This TU's class has no
// operator delete[] (the vtable's own slot 0 is the `??_E` @ 0x00BDD3E0 from a TU that has one), so VC emits `??_G`.
// Both destructors must be `__forceinline` (GOTCHAS 24i): a plain inline counted-pointer destructor stays out of line, and a
// plain inline virtual destructor makes `??_G` collapse to `call ??1 ; FreeVirtual`.

#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "fable_compiler.h"
class CEngineLandscapeMemoryManager { public:
    void FreeVirtual(void* block);                 // 0x00BD9B90
};
// Name-fix pass (2026-11-12, NF29): the engine global 0x01436EA8 is g_pLandscapeRenderer (descriptive, CEngineLandscapeRenderer*, MemoryManager
//   +0x6B0: engine/CEngineLandscapeRenderer.h), the spelling of the landed landscape rows; was SEngine_01436ea8 / g_pEngine_01436ea8.
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)

struct SCountBlock {                               // the counted pointer's shared block
    long         m_count;                          // +0x00
    void (__fastcall* m_pfnDestroy)(void*);        // +0x04
    void*        m_pObject;                        // +0x08
};

struct CCountedResourcePointer {
    void*        m_pObject;                        // +0x00
    SCountBlock* m_pBlock;                         // +0x04
    FABLE_FORCEINLINE ~CCountedResourcePointer()
    {
        if (m_pBlock) {
            --m_pBlock->m_count;
            if (m_pBlock->m_count == 0) {
                m_pBlock->m_pfnDestroy(m_pBlock->m_pObject);
                operator delete(m_pBlock);
            }
        }
        m_pObject = 0;
        m_pBlock = 0;
    }
};

class CMovableResource { public:                          // vtable 0x0129B860
    virtual ~CMovableResource() { }
};

class CEngineLandscapePatch : public CMovableResource { public:  // vtable 0x012A8200
    unsigned char           _pad04[0x3c];          // +0x04 .. +0x40
    CCountedResourcePointer m_resource;            // +0x40
    void Clear();                                  // 0x00BF38F0
    FABLE_FORCEINLINE virtual ~CEngineLandscapePatch() { Clear(); }
    static void operator delete(void* block) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }
};

// VC7.1 emits the class's vtable and scalar deleting destructor in a TU that constructs it; this helper is that construction.
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new CEngineLandscapePatch;
}
}