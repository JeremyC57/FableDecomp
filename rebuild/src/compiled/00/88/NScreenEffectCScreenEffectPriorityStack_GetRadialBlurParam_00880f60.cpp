// NScreenEffect::CScreenEffectPriorityStack::GetRadialBlurParam(CRadialBlurEntry* entry) -- returns the entry's CRadialBlurParams when the entry is still in RadialBlurKeys (else an uninitialised record)
// Leaf: ?GetRadialBlurParam@CScreenEffectPriorityStack@NScreenEffect@@QBE?AUCRadialBlurParams@CEnvironmentSpellEffectInterface@@PAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00880F60, length 73 bytes.
// Retail bytes: push ecx ; mov eax,[esp+0Ch] ; push esi ; lea esi,[ecx+10h] ; lea ecx,[esp+10h] ; push ecx ; lea edx,[esp+8] ; push edx ; mov ecx,esi ; mov [esp+18h],eax ; call find ;
//               mov eax,[esp+4] ; cmp eax,[esi] ; je E ; mov eax,[eax+10h] ; push edi ; lea esi,[eax+10h] ; mov eax,[esp+10h] ; mov ecx,0Ch ; mov edi,eax ; rep movsd ; ... ret 8 ; E: mov eax,[esp+0Ch] ; ... ret 8
// Callees: the RadialBlurKeys/DisplacementKeys set's find @ 0x008839E0 (iterator through the hidden result) and erase(key) @ 0x00884710.
// Caller: CEnvironmentSpellEffectInterpolator (its priority stack at +0x90, 0x006B82E0..0x006B83A0).
// The found path copies the 48-byte record with `rep movsd` (an implicit trivial copy); the not-found path returns
// the hidden result untouched: CRadialBlurParams has an empty user default constructor, so `return CRadialBlurParams();`
// costs nothing.
// Retail model (STLport containers): CScreenEffectPriorityStack (vtable 0x01278058) is
//   +0x00 vptr, +0x04 RadialParamStack[3] (4-byte STLport lists), +0x10 RadialBlurKeys (set<CStackEntry*>:
//   header node, node count, comparator = 12 bytes), +0x1c CurrentRadialBlurParams (48), +0x4c
//   CurrentRadialBlurPosParams (32), +0x6c DisplacementParamStack[3], +0x78 DisplacementKeys, +0x84
//   CurrentDisplacementParam -- the PDB layout with 4-byte lists and 12-byte sets (the PDB build's debug
//   containers are 12/16 bytes). A set node is {color, parent, left, right, value} so the key sits at +0x10.
//   CRadialBlurEntry (vtable 0x01278050, 96 bytes) = CStackEntry {vptr, curdurationcount, durationcount,
//   fadingout} + param (CRadialBlurParams, +0x10) + posparam (CRadialBlurPositionParams, +0x40).
// The entry argument is a derived-entry pointer: binding it to the set's `CStackEntry* const&` key makes a
// conversion temporary, which VC7.1 homes in the argument's own (now dead) slot -- the retail
// `mov [esp+N],eax` that stores the argument back over itself before `lea` passes its address.
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_RADIALBLUR_CTORS
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_RADIALBLURPARAMS_ONE
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_FIND_TEMPLATE
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
namespace NScreenEffect {
CEnvironmentSpellEffectInterface::CRadialBlurParams CScreenEffectPriorityStack::GetRadialBlurParam(void* key) const
{
    CStackEntry* entry = static_cast<CRadialBlurEntry*>(key);
    std::set<CStackEntry*>::iterator it = RadialBlurKeys.find(entry);
    if (it != RadialBlurKeys.end()) {
        const CRadialBlurEntry* found = static_cast<CRadialBlurEntry*>(*it);
        return found->param;
    }
    return CEnvironmentSpellEffectInterface::CRadialBlurParams();
}
}
