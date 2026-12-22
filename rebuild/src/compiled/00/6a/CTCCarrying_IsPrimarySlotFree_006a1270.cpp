// CTCCarrying::IsPrimarySlotFree() const -- true when the thing has a primary carry slot and every primary slot is empty
// Leaf: ?IsPrimarySlotFree@CTCCarrying@@QBE_NXZ
// Grade: RELOCATION_MATCH (near-miss retry agent901) -- the CVectorMap's size() and operator[] go through begin()/end() (`end() - begin()`, `*(begin() + n)`), which gives retail's ebp loop index and edi entry offset
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A1270, length 190 bytes (+ int3 padding), thiscall, plain `ret`.
// Callees: CGameDefinitionManager::Get @ 0x0044C6B0 (static), CDefinitionManager::GetDef<T>(long, CDefPointer<T>*)
//   @ 0x006A3060 (landed: assigns the out pointer with add-ref / release), CBaseIntelligentPointer::GetPItem
//   @ 0x00A01B50, the definition's virtual slot 1 on the last release.
// Identity: Ego_r.pdb `?IsPrimarySlotFree@CTCCarrying@@QBE_NXZ` (name set only); retail order matches the donor's
//   (GetCarriedThing 0x006A1120 .. IsCarrySlotFree 0x006A1230, IsPrimarySlotFree, IsSlotPrimarySlot 0x006A1330).
//   The catalog's "CThing_Array_GetFirstPhysicalSwitch" is a descriptive auto label.
// Layout: CarrySlots (CVectorMap<long, CIntelligentPointer<CThing>>) at +0xc = the retail sorted vector of
//   12-byte {slot, pointer} pairs (the landed CTCCarrying models); the slot def's IsPrimary flag at +0x30 and its
//   reference count at +4 (the landed IsSlotPrimarySlot 0x006A1330).
// Shape: index loop with size() = (last - first) / 12 recomputed every pass and compared unsigned; a
//   CDefPointer local per pass (null-initialised after the argument pushes), released with `dec [ebx+4] ; jne`
//   (`if (--RefCount == 0)` on a direct member); a full primary slot releases and returns false at once, an
//   empty one sets the frame byte `found`.
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x006A3060 is called under the home row's own name.
// CTCCarrying::IsPrimarySlotFree: true when some primary carry slot exists and every primary slot is empty.
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCCARRYING_MEMBERS
#define FABLE_RETAIL_CTCCARRYING_PLAYERHIT_PASS26
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CVectorMap.h"
#include "engine/CTCCarrying.h"
#include "engine/CCarrySlotDef.h"
#include "engine/CGameDefinitionManager.h"

bool CTCCarrying::IsPrimarySlotFree() const
{
    bool found = false;
    for (unsigned int i = 0; i < CarrySlots.size(); ++i) {
        CDefPointer<const CCarrySlotDef> def;
        CGameDefinitionManager::Get().GetDef(CarrySlots.begin()[i].first, &def);
        if (def->PrimarySlot) {
            if (CarrySlots.begin()[i].second.GetPItem())
                return false;
            found = true;
        }
    }
    return found;
}
