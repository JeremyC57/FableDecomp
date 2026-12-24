// CLandscapeBackgroundTreeNode::~CLandscapeBackgroundTreeNode() -- this class's vtable (0x012A8240); delete the patch at +0xa0 (virtual slot 0 with 1) and the load task at +0x98 (its inline destructor: the owned request deleted, the file-block request released @ 0x00BE0400 when issued; then freed through the landscape memory manager, engine 0x01436EA8 -> +0x6b0, FreeVirtual @ 0x00BD9B90); then the CMovableResource base's inline destructor stores its vtable (0x0129B860)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF73A0, length 96 bytes.
// Leaf: ??1CLandscapeBackgroundTreeNode@@UAE@XZ
// Shape: `this` in edi, the task in esi, `push 1 ; call [eax]` twice, `ret`.
class CEngineLandscapeMemoryManager { public:
    void FreeVirtual(void* block);                 // 0x00BD9B90
};
// Name-fix pass (2026-11-12, NF29): the engine global 0x01436EA8 is g_pLandscapeRenderer (descriptive, CEngineLandscapeRenderer*, MemoryManager
//   +0x6B0: engine/CEngineLandscapeRenderer.h), the spelling of the landed landscape rows; was SEngine_01436ea8 / g_pEngine_01436ea8.
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)
struct CRequestOwner_00bf8c10 {                   // the owned object: a virtual deleting destructor in slot 0
    virtual ~CRequestOwner_00bf8c10();
};
class CEngineStaticMapFileBlockManager { public:
    void ReleaseRequest(long block);               // 0x00BE0400 (Ego_r.pdb + FableWin.pdb; the header engine/CEngineStaticMapFileBlockManager.h needs STLport)
};
struct CLandscapeBackgroundLoadTask {              // 16 bytes, no vtable: freed through the landscape memory manager
    CRequestOwner_00bf8c10*             m_pOwner;      // +0x00
    CEngineStaticMapFileBlockManager*   m_pManager;    // +0x04
    long                                m_Request;     // +0x08 (the block number that ReleaseRequest takes)
    unsigned char                       _pad0c[2];
    bool                                m_requested;   // +0x0e
    unsigned char                       _pad0f;
    ~CLandscapeBackgroundLoadTask()
    {
        if (m_pOwner)
            delete m_pOwner;
        if (m_requested)
            m_pManager->ReleaseRequest(m_Request);
    }
    static void operator delete(void* block) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }
};
struct CPatch_00bf73a0 {
    virtual ~CPatch_00bf73a0();                    // slot 0: the deleting destructor
};
#define FABLE_RETAIL_CMOVABLERESOURCE
#include "engine/CEngineLandscapeFreeableResource.h"     // : CMovableResource, vtable 0x0129B860 (its destructor is inline: the vtable store)
class CLandscapeBackgroundTreeNode : public CEngineLandscapeFreeableResource { public:   // vtable 0x012A8240
    unsigned char                  _pad04[0x94];
    CLandscapeBackgroundLoadTask*  m_pLoadTask;    // +0x98
    long                           OffsetIntoFileBlock;
    CPatch_00bf73a0*               m_pPatch;       // +0xa0
    virtual ~CLandscapeBackgroundTreeNode();
private:
    virtual void RelocateData(long, void*, void*, long);
    virtual bool CanRelocateData(long) const;
    virtual bool FreeableResourceFreeBlock();
public:
    static void __fastcall operator delete(void* block) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }
};

CLandscapeBackgroundTreeNode::~CLandscapeBackgroundTreeNode()
{
    delete m_pPatch;
    delete m_pLoadTask;
}