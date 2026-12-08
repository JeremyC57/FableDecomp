// CTCCameraPointScriptedSpline::IsCombatSplineValidForAnimAndThing(long anim, const CThing& thing) const -- true for a combat spline whose ValidAnimList contains the animation index (the thing is unused)
// Leaf: ?IsCombatSplineValidForAnimAndThing@CTCCameraPointScriptedSpline@@QBE_NJABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0075D8B0, length 58 bytes, thiscall, `ret 8`.
// Name (NFB15, 2026-12-08): Ego_r.pdb 0x0076CB80 and FableWin.pdb 0x025CB000 both spell it ?IsCombatSplineValidForAnimAndThing@CTCCameraPointScriptedSpline@@QBE_NJABVCThing@@@Z
//   (public const; the thing by const reference). Was ?...@@QAE_NJPAVCThing@@@Z (non-const, pointer), while caller 0x0085AFD0 bound a third
//   spelling (QBE, pointer).
// Callees: CTCCameraPointDefinitionBase::IsCombatSpline() const @ 0x0075C4F0 (Ego_r + FableWin ?IsCombatSpline@CTCCameraPointDefinitionBase@@QBE_NXZ),
//   the STLport set<long> tree's const find<long> @ 0x00616580 (hidden const_iterator result + const long& key).
// Model (Q59-2 port, NFB15): engine/CTCCameraPointScriptedSpline.h with the add-only opt-in FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST
//   (Ego_r `set<long> ValidAnimList`, retail +0xC0; PDB +0xCC) on the shared stlport/fable_map.h set: STLport 4.6.1 _set.h's forwarding
//   find<_KT> (FABLE_RETAIL_STLP_SET_FIND_TEMPLATE) and the tree's declaration-only member-template find (FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE),
//   so the call binds 0x00616580 by its self; end() is the header word (`cmp edx,[esi]`). Replaces the row-local CAnimSet stand-in, whose
//   ?find@CAnimSet@@ table line was a slip (CAnimSet has no tree member and no find in any PDB set; B_ANSWERS NFB12).
// Shape: the iterator is a named local returned into the `push ecx` frame slot and re-read from it (`mov edx,[esp+4]`); the key is the
// argument's own slot; the nested `if` gives the shared `xor al,al` tail.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_FIND_TEMPLATE
#define FABLE_RETAIL_STLP_TREE_FIND_TEMPLATE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_ISCOMBATSPLINE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CTCCameraPointScriptedSpline.h"

bool CTCCameraPointScriptedSpline::IsCombatSplineValidForAnimAndThing(long anim, const CThing& thing) const
{
    if (IsCombatSpline()) {
        std::set<long>::iterator it = ValidAnimList.find(anim);
        if (it != ValidAnimList.end())
            return true;
    }
    return false;
}
