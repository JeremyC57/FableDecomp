// NUISystem::CKeyRedefiner::CKeyRedefiner(long def) -- CClickable(def), no action or key text, an empty action list, sub type 0 and a cleared input definition
// Leaf: ??0CKeyRedefiner@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00558540, length 130 bytes (`ret 4`).
// Identity: Ego_r.pdb / FableWin.pdb ??0CKeyRedefiner@NUISystem@@QAE@J@Z; it stores the three vtables 0x0124ADBC (+0x00), 0x0124AD98 (+0x04) and
//   0x0124AD90 (+0x18) of .?AVCKeyRedefiner@NUISystem@@. The manifest's CTCTavernGameCardBase was propagated.
// Bases (type information of Fable.exe): CClickable, CHoverable, CChangingStateComponent, CComponent and CUIInterface at +0x00, CObserver at +0x04,
//   CActionParam at +0x18.
// Callees: NUISystem::CClickable::CClickable(long) @ 0x0055B460, malloc @ 0x00BFEA0E (the action list's 12-byte sentinel node).
// Shape: init list in declaration order with one zero register (edi); the list constructor nulls its head, allocates and self-links the node,
//   then stores it; the input definition's inline constructor clears all seven words.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY   // ~_List_base 0x00558AA0 is a row of its own
#define FABLE_RETAIL_CACTIONINPUTCONTROL_DEFAULT_CTOR
#define FABLE_RETAIL_CKEYREDEFINER_CTOR
#define FABLE_RETAIL_CKEYREDEFINER_OVERRIDES
#include "engine/NUISystem_CKeyRedefiner.h"
namespace NUISystem {
CKeyRedefiner::CKeyRedefiner(long def)
    : CClickable(def)
    , PActionText(0)
    , PKeyText(0)
    , SubType(static_cast<EGameActionSubType>(0))
{
}

// 0x00558660, a thin row of this file: the deleting destructor expands it, so every unit that writes the class's tables needs the body.
CKeyRedefiner::~CKeyRedefiner()
{
    if (g_pSelectedKeyRedefiner == this)
        g_pSelectedKeyRedefiner = 0;
}
}
