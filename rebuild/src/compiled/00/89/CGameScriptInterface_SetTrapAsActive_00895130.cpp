// CGameScriptInterface::SetTrapAsActive(const CScriptThing& thing, bool active) const -- when the script thing holds a thing (slot 11, no validity check) with the trap interface (type 0x7d), activate (0x00787C07) or deactivate (0x00787BFE) the trap component
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00895130, length 88 bytes.
// Callees: the script thing's virtual slot 11 (+0x2c) GetThing (no validity check), the inlined CThing::GetInterface (the presence bitset at +0x20, CVectorMap::LowerBound @ 0x0040F020 on the map at +0x44, end or a larger key -> the end entry), the trap setters @ 0x00787C07 / 0x00787BFE (labels propagated). Shape: `this` unused, a `push esi` frame slot for the lookup key, the component in ecx, the flag tested after `pop esi`, `ret 8`.
// Leaf: ?SetTrapAsActive@CGameScriptInterface@@UBEXABVCScriptThing@@_N@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCTRAPBASE
#define FABLE_RETAIL_CSCRIPTTHING
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CTCTrapBase.h"

void CGameScriptInterface::SetTrapAsActive(const CScriptThing& thing, bool active) const
{
    CThing* t = thing.GetPThing();
    if (t) {
        CTCTrapBase* trap;
        if (t->GetTC(TCI_TRAP, &trap)) {
            if (active)
                trap->ManualActivate();
            else
                trap->ManualDeactivate();
        }
    }
}
