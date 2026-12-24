// CEngineTreeFilerBase::Uninitialise() -- free the tree
// Leaf: ?Uninitialise@CEngineTreeFilerBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF3140, 23 bytes, thiscall. Callee: DeleteTree 0x00BF29E0.
// Name: Ego_r.pdb and FableWin.pdb. Nothing in Fable.exe calls this function, so the name rests on its body and its place: the body frees BaseNode through
//   DeleteTree and clears it, and it stands before the destructor 0x00BF3160 (same body) and Initialise 0x00BF3180, the order that Ego_r.pdb has:
//   Uninitialise, ~CEngineTreeFilerBase, Initialise.
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_NODEHEADER_STRUCT
#define FABLE_RETAIL_CENGINETREEFILER_UNINITIALISE
#include "engine/CEngineTreeFiler.h"

void CEngineTreeFilerBase::Uninitialise()
{
 if (BaseNode) {
  DeleteTree(BaseNode);
  BaseNode = 0;
 }
}
