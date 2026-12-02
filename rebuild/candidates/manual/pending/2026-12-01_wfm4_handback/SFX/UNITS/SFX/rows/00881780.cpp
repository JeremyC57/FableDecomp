// NScreenEffect::CScreenEffectPriorityStack::InsertDisplacementEntry(float time, const CRGBFloatColour& colour, ScreenEffectPriority priority) -- append a timed displacement colour entry to the stack of its priority, register it in the key set and return it as the effect handle
// Leaf: ?InsertDisplacementEntry@CScreenEffectPriorityStack@NScreenEffect@@QAEPAXMABVCRGBFloatColour@@W4ScreenEffectPriority@2@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00881780, length 157 bytes (+3 int3 padding), thiscall.
// PDB: Ego_r.pdb 0x008C26F0 + FableWin.pdb 0x02A58B20 (the self); FableWin.pdb ??0CDisplacementMonochromeEffectColourEntry@..@QAE@ABVCRGBFloatColour@@J@Z
//   (the entry constructor, inline here).
// Callees: __ftol2 @ 0x00BFEA70 (frames = (long)(time * CMainGameComponent::ConstantFPS 0x01375550)), STLport list::_M_create_node
//   @ 0x00883F10 (kept out of line, FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE: malloc a 0x28-byte node, copy-construct the entry), then
//   the inline insert(end(), x) links it; set<CStackEntry*>::insert -> _Rb_tree::insert_unique @ 0x00883FD0 (pair through a hidden pointer).
// Port (wfm4 SFX, 2026-12-01): the HEAD row-local model (CKeySet / list<T>::_Buynode stand-ins, the CStackEntry field names) is replaced by
//   the shared header's FULL branch, the same form as InsertRadialBlurEntry 0x00881690. FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY (as
//   0x00881C90): the TU's pick-any _Rb_global<bool>::_M_decrement copy is then the owner 0x004294E2's 57-byte body (pk_all EQ; the plain
//   /O2 copy is 64 bytes, NEQ). It does not touch the leaf.
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_DISPLACEMENT_ENTRY_CTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CMainGameComponent.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"

void* NScreenEffect::CScreenEffectPriorityStack::InsertDisplacementEntry(float dur_secs,const CRGBFloatColour& c,ScreenEffectPriority pri)
{
 long d=(long)(dur_secs*CMainGameComponent::GetConstantFPS());
 DisplacementParamStack[pri].push_back(CDisplacementMonochromeEffectColourEntry(c,d));
 CStackEntry* e=&DisplacementParamStack[pri].back();
 DisplacementKeys.insert(e);
 void* k=e;
 return k;
}
