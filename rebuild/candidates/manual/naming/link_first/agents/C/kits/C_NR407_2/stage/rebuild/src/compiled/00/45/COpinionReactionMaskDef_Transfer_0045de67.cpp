// COpinionReactionMaskDef::Transfer(CPersistContext& context) -- persist the default flag and the per-reaction enable map, then drop every map entry whose reaction type is below 18
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045DE67, length 83 bytes (`ret 4`; a virtual slot: referenced from the
// vtable at 0x01233DCC). Callees: CPersistContext::Transfer @ 0x0043314A (the bool) and @ 0x0045DEE9 (the map), the
// STLport tree increment @ 0x004292C0 (__cdecl, `pop ecx`; manifest "CMemoryAllocatorVariableSize::GetNoAllocatedAreas"
// is propagated), the map's erase(iterator) @ 0x0045DEBA (manifest "Map_EraseNode").
// Layout: the PDB places ReactionEnabledDefault at +0x3D and ReactionEnabled (map<EOpinionReactionType, bool>) at +0x40;
// retail is 4 bytes lower (0x3C-byte def base: +0x39 / +0x3C). STLport nodes: colour, parent, left, right,
// key at +0x10; the header's left link is begin().
// Shape: a size-optimised module (#pragma optimize("s", on)); the context is re-read from its argument slot for the
// second call; end() is a named iterator cached in ebx, `next` a copy of `it` advanced first in each pass (ebp), the
// key test `< 18` signed (`jge`), and erase takes the iterator BY VALUE -- a 4-byte class with a user copy
// constructor built in its argument slot (`push ecx ; mov eax,esp ; mov [eax],esi`).
// Leaf: ?Transfer@COpinionReactionMaskDef@@UAEXAAVCPersistContext@@@Z
// Callee (DEF56): 0x004292C0 is std::_Rb_global<bool>::_M_increment (STLport _tree.c; the table and its self bind that spelling, witness
//   0x00595222); called through stlport/fable_map.h (FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29) instead of the made-up ?Increment@SRbGlobal@@SAPAUSReactionNode@@PAU2@@Z.
// The erase is std::_Rb_tree<EOpinionReactionType, ..>::erase(iterator) 0x0045DEBA, declared only (FABLE_RETAIL_STLP_TREE_ERASE).
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29
#define FABLE_RETAIL_COPINIONREACTIONMASKDEF_DEF_OVERRIDES
#define FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29   // DEF56: std::_Rb_global<bool>::_M_increment declared only (0x004292C0's COMDAT)
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#include "engine/CParentDefClassBase.h"
#include "engine/EOpinionReactionType.h"
#include "stlport/fable_map.h"
#pragma optimize("s", on)
#include "engine/CPersistContext.h"
#include "engine/COpinionReactionMaskDef.h"

void COpinionReactionMaskDef::Transfer(CPersistContext& context)
{
    context.Transfer(ReactionEnabledDefault);
    context.TransferMap(ReactionEnabled);
    std::map<EOpinionReactionType, bool>::iterator end = ReactionEnabled.end();
    std::map<EOpinionReactionType, bool>::iterator it = ReactionEnabled.begin();
    std::map<EOpinionReactionType, bool>::iterator next = it;
    while (it != end) {
        ++next;
        if (it->first < 18)
            ReactionEnabled.erase(it);
        it = next;
    }
}
