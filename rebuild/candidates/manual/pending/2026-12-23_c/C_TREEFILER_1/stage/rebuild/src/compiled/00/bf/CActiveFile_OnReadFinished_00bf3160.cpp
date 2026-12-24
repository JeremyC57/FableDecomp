// CEngineTreeFilerBase::~CEngineTreeFilerBase() -- free the tree
// Leaf: ??1CEngineTreeFilerBase@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF3160, 23 bytes, thiscall. Callee: DeleteTree 0x00BF29E0.
// Name: Ego_r.pdb and FableWin.pdb; both flag the destructor as user-written.
// Proof: 0x00BCBEA0, the destructor of CEnginePrimitiveManagerSpriteTrails (slot 0 of the class table 0x012A6A10 calls it), calls it on this + 0x24, where Ego_r.pdb has
//   CEngineVertexBufferPool (+0x14) with ResourceMappingTree (+0x10), a CEngineTreeFiler<CListHeader> on this base. 0x00BC9D70 only jumps here and stands beside
//   0x00BC9D60, which only calls the base's constructor 0x00BF2880: destructor and constructor of CEngineTreeFiler<CListHeader>, neighbours in FableWin.pdb too.
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_NODEHEADER_STRUCT
#define FABLE_RETAIL_CENGINETREEFILER_UNINITIALISE
#include "engine/CEngineTreeFiler.h"

CEngineTreeFilerBase::~CEngineTreeFilerBase()
{
 if (BaseNode) {
  DeleteTree(BaseNode);
  BaseNode = 0;
 }
}
