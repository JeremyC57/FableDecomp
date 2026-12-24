// CLandscapeBackgroundTreeNode::`scalar deleting destructor'(unsigned int flags) -- the virtual destructor, then (bit 0) the class operator delete: the block goes back to the landscape memory manager
// Leaf: ??_GCLandscapeBackgroundTreeNode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF8CE0, 38 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): slot 0 of vtable 0x012A8240 (rtti-vtables: CLandscapeBackgroundTreeNode; RTTI bases CEngineLandscapeFreeableResource : CMovableResource); the destructor it calls,
//   0x00BF73A0, is the landed ~CLandscapeBackgroundTreeNode; FableWin.pdb ??1CLandscapeBackgroundTreeNode@@UAE@XZ (virtual) and the class's own
//   ??3CLandscapeBackgroundTreeNode@@SIXPAX@Z (static __fastcall operator delete).
// Callees: CLandscapeBackgroundTreeNode::~CLandscapeBackgroundTreeNode() 0x00BF73A0, CEngineLandscapeMemoryManager::FreeVirtual(void*) 0x00BD9B90 on the manager at +0x6B0
//   of the engine global 0x01436EA8.
// Shape (family K057, representative 0x00BDF9B0): the landed CLandscapeBackgroundSubNodeSplitBranch ??_G 0x00BF8D10 with the
//   destructor out of line; the class operator delete inlines to `mov eax,[global] ; mov ecx,[eax+6B0h] ; push esi ; call`.
//   The engine global keeps the landed name and stand-in type g_pLandscapeRenderer (was the stand-in g_pEngine_01436ea8 / SEngine_01436ea8) (descriptive).
// Copies (GEN5, 2026-12-22): the destructors of this unit's local class models are inline, as retail's deleting destructors of CEngineLandscapeFreeableResource prove; the pick-any copies this unit emits now equal their homes.
class CEngineLandscapeMemoryManager {
public:
    void FreeVirtual(void* block);                       // 0x00BD9B90
};
// Name-fix pass (2026-11-12, NF29): the engine global 0x01436EA8 is g_pLandscapeRenderer (descriptive, CEngineLandscapeRenderer*, MemoryManager
//   +0x6B0: engine/CEngineLandscapeRenderer.h), the spelling of the landed landscape rows; was SEngine_01436ea8 / g_pEngine_01436ea8.
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)
class CMovableResource {                                 // vtable 0x0129B860
public:
    CMovableResource();
    virtual ~CMovableResource() { }
    virtual void RelocateData(long, void*, void*, long) = 0;
    virtual bool CanRelocateData(long) const;
    virtual unsigned long Verify() const;

};
class CEngineLandscapeFreeableResource : public CMovableResource {
public:
    virtual bool FreeableResourceFreeBlock() = 0;
private:
 };      // RTTI base (members not touched here)
class CLandscapeBackgroundTreeNode : public CEngineLandscapeFreeableResource {
public:
    CLandscapeBackgroundTreeNode() { }                                          // model device: emits the vtable (and ??_G) in this file
    virtual ~CLandscapeBackgroundTreeNode();
private:
    virtual void RelocateData(long, void*, void*, long);
    virtual bool CanRelocateData(long) const;
    virtual bool FreeableResourceFreeBlock();
public:

    static void __fastcall operator delete(void* block) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(block); }
};
inline void* operator new(unsigned int, void* where) { return where; }
CLandscapeBackgroundTreeNode* Construct_00bf8ce0(void* where) { return new (where) CLandscapeBackgroundTreeNode; }   // not part of the retail body