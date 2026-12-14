// CTCHeroAttachableAppearanceModifiers::IsWearingAppearanceModifier(long, EHeroAttachableAppearanceModifierType) const -- true when the modifier list of the given type holds an entry with the given def index
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00706000, length 53 bytes (+ int3 padding).
// Shape: `AppearanceModifiers[type]` is a 12-byte element (`lea eax,[eax+eax*2] ; lea ecx,[ecx+eax*4]`), first/last loaded
// once, a plain pointer loop over 8-byte CModifierEntry records comparing DefIndex (the argument in edx, loaded after the
// empty test), the aligned loop head (`lea ebx,[ebx]` filler), two exits `xor al,al ; ret 8` / `mov al,1 ; ret 8`.
// Model: CTCBase (vptr, ParentThing +4, two bools) then a secondary vptr at +0xc, FrameLastChanged +0x10, the bool:1 bitfield
// group Changed / RecreatePrimitives / AppearanceModifiersLoaded at +0x14, PrimHandles +0x18 (vector), HiddenMaterialNames +0x24
// (set), AppearanceModifiers +0x30 (vector< vector<CModifierEntry{DefIndex, Rendered}> >), Graphics +0x3c -- the Ego_r.pdb member
// order with VC7.1 release containers of 0xc bytes. engine/CTCHeroAttachableAppearanceModifiers.h carries the PDB debug-STL
// layout (0x10-byte containers: AppearanceModifiers at +0x38), which disagrees with the retail offsets, so the class is modelled
// locally; engine/CTCBase.h is a flattened POD (vptr as a data member), so the polymorphic CTCBase is local too.
// CWorld_Calls: engine/CWorld.h holds the PDB data layout of CWorld; only its member call(s) are needed here, so the
// callee is declared on a separate call-only struct.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0059fc17/respell/00706000 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsWearingAppearanceModifier@CTCHeroAttachableAppearanceModifiers@@QBE_NJW4EHeroAttachableAppearanceModifierType@@@Z
// Flags: /O2 /Oy /W3
// FableWin 01E09320, Ego_r 0055B720. The category parameter selects the inner vector.
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_WEARING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "engine/CTCHeroAttachableAppearanceModifiers.h"

bool CTCHeroAttachableAppearanceModifiers::IsWearingAppearanceModifier(long def_index, EHeroAttachableAppearanceModifierType type) const
{
    const std::vector<CModifierEntry>& modifiers = AppearanceModifiers[type];
    for (std::vector<CModifierEntry>::const_iterator it = modifiers.begin(); it != modifiers.end(); ++it) {
        if (it->DefIndex == def_index)
            return true;
    }
    return false;
}
