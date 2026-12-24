// CEngineTreeFilerBase::DeleteTree(CNodeHeader* node) -- delete every child (the chain from ChildListHead through NextSibling, each recursively), then free the node
// Leaf: ?DeleteTree@CEngineTreeFilerBase@@AAEXPAUCNodeHeader@1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF29E0, length 46 bytes.
// Callees: itself @ 0x00BF29E0 (on `this`, kept in edi), operator delete @ 0x00BFE9BC (the node is a POD: no destructor call). Shape: the next sibling is read before
// the recursive call (`mov esi,[eax+0Ch]`), the loop test is `test esi,esi ; mov eax,esi ; jne`; `ret 4`.
// Name: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_NODEHEADER_STRUCT
#define FABLE_RETAIL_CENGINETREEFILER_UNINITIALISE
#include "engine/CEngineTreeFiler.h"

void CEngineTreeFilerBase::DeleteTree(CNodeHeader* node)
{
 CNodeHeader* child = node->ChildListHead;
 while (child) {
  CNodeHeader* next = child->NextSibling;
  DeleteTree(child);
  child = next;
 }
 delete node;
}
