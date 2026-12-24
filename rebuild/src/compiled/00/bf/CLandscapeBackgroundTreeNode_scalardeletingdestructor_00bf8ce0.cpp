// CLandscapeBackgroundTreeNode::`scalar deleting destructor'(unsigned int flags) -- the virtual destructor, then (bit 0) the class operator delete: the block goes back to the landscape memory manager
// Leaf: ??_GCLandscapeBackgroundTreeNode@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF8CE0, 38 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): slot 0 of vtable 0x012A8240 (rtti-vtables: CLandscapeBackgroundTreeNode; RTTI bases CEngineLandscapeFreeableResource : CMovableResource); the destructor it calls,
//   0x00BF73A0, is the landed ~CLandscapeBackgroundTreeNode; FableWin.pdb ??1CLandscapeBackgroundTreeNode@@UAE@XZ (virtual) and the class's own
//   ??3CLandscapeBackgroundTreeNode@@SIXPAX@Z (static __fastcall operator delete).
// Callees: CLandscapeBackgroundTreeNode::~CLandscapeBackgroundTreeNode() 0x00BF73A0, CEngineLandscapeMemoryManager::FreeVirtual(void*) 0x00BD9B90 on the manager at +0x6B0
//   of NEngineInternal::GPLandscapeRenderer 0x01436EA8.
// Option S thin row: the landed unit 0x00BF6E20 constructs the class of engine/CLandscapeBackgroundTreeNode.h, stores its vftable and emits this
//   function as a pick-any COMDAT with retail's bytes; it is included below with no code of its own.
#include "../src/compiled/00/bf/CLandscapeBackgroundTreeNode_CLandscapeBackgroundTreeNode_00bf6e20.cpp"
