// Forwarder to a member of the sub-object pointer at this+0x20. VC7.1 tail-calls
// Leaf: ?CreateLineList@CNavigatorAStar@@UAEXAAV?$vector@VC3DVector@@V?$allocator@VC3DVector@@@std@@@std@@@Z
// a void member->void member forward, so retail is `mov ecx,[ecx+d]; jmp rel32`.
// Classes: engine/CNavigatorAStar.h (account C, 2026-12-27; before, a stand-in class with the real name); evidence for the name: RTTI vtable slot + PDB name set.
#define FABLE_RETAIL_VT_CNAVIGATORASTAR
#define FABLE_RETAIL_CSTEERINGAGENT_CREATELINELIST
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#include "engine/C3DVector.h"
#include "engine/CNavigatorAStar.h"

void CNavigatorAStar::CreateLineList(std::vector<C3DVector, std::allocator<C3DVector> >& lines)
{
    SteeringAgent->CreateLineList(lines);
}
