// Leaf: ??0CLandscapeBackgroundSubNodeSplitBranch@@QAE@PAVCEngineLandscapeMap@@PAVCLandscapeBackgroundTreeNode@@J@Z
// CLandscapeBackgroundSubNodeSplitBranch::CLandscapeBackgroundSubNodeSplitBranch(CEngineLandscapeMap* map, CLandscapeBackgroundTreeNode* parent, long creationFlags) -- this class's vtable (0x012A8258) and the two embedded tree nodes at +4 and +0xec constructed with the same three arguments (0x00BF6E20)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF8C80, length 64 bytes.
// Shape: the arguments in ebp/ebx/edi, the vtable store before the first node constructor, `mov eax,esi`, `ret 0Ch`.
// Types that the virtual functions below name (declarations only)
class CLandscapeBackgroundTreeNode;
enum LANDSCAPE_EDGE_STRIP_SIDE;
class CEngineLandscapeMap;
class CLandscapeBackgroundTreeNode { public:              // 0xe8 bytes
    unsigned char _body[0xe4];                     // +0x04, behind the vptr
    virtual ~CLandscapeBackgroundTreeNode();             // 0x00BF73A0
    CLandscapeBackgroundTreeNode(CEngineLandscapeMap* map, CLandscapeBackgroundTreeNode* parent, long creationFlags);   // 0x00BF6E20 (NF377: Ego_r + FableWin ??0CLandscapeBackgroundTreeNode@@QAE@PAVCEngineLandscapeMap@@PAV0@J@Z, the landed self)
};
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#include "engine/CEngineLandscapeMemoryManager.h"
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0
#define FABLE_RETAIL_VT_CLANDSCAPEBACKGROUNDSUBNODEBASE
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_PASS22_ISPATCH
#define FABLE_RETAIL_LANDSCAPE_BACKGROUND_SUB_NODE_BASE_SLOTS_5_TO_8
#define FABLE_RETAIL_CLANDSCAPEBACKGROUNDSUBNODEBASE_IMPLICIT_DTOR
#include "engine/CLandscapeBackgroundSubNodeBase.h"
class CLandscapeBackgroundSubNodeSplitBranch : public CLandscapeBackgroundSubNodeBase { public:   // vtable 0x012A8258
    CLandscapeBackgroundTreeNode m_nodeA;          // +0x04
    CLandscapeBackgroundTreeNode m_nodeB;          // +0xec
    virtual void RelocateData(long, void*, void*, long);
    virtual bool IsPatch();
    static void operator delete(void* block) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }
    virtual void UpdateTesselation();
    virtual void InvalidateEdge(long, long, long, LANDSCAPE_EDGE_STRIP_SIDE);
    virtual void OnPostRelocation();
    virtual void OnPostParentRelocation(CLandscapeBackgroundTreeNode*);

    CLandscapeBackgroundSubNodeSplitBranch(CEngineLandscapeMap* map, CLandscapeBackgroundTreeNode* parent, long creationFlags);
};

// NF377: the own ctor and the node ctor on their PDB spellings (Ego_r + FableWin
//   ??0CLandscapeBackgroundSubNodeSplitBranch@@QAE@PAVCEngineLandscapeMap@@PAVCLandscapeBackgroundTreeNode@@J@Z, already bound to this row by
//   its caller 0x00BF8030; was (long, long, long)); the three arguments are forwarded to both nodes unchanged.
CLandscapeBackgroundSubNodeSplitBranch::CLandscapeBackgroundSubNodeSplitBranch(CEngineLandscapeMap* map, CLandscapeBackgroundTreeNode* parent, long creationFlags)
    : m_nodeA(map, parent, creationFlags), m_nodeB(map, parent, creationFlags)
{
}