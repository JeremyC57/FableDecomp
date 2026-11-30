// Leaf: ?RemapUIDsForLoading@CTCInventoryMap@@ABEXAAV?$vector@_KV?$allocator@_K@std@@@std@@@Z
// CTCInventoryMap::RemapUIDsForLoading(std::vector<unsigned __int64>&) -- rewrites every saved teleporter UID through the thing manager's serialisation remap
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005FAE90, 79 bytes (+1 int3). Single caller 0x006068C4.
// Callees: CThing::IsLevelLess @ 0x004C7930 (reads [thing+0x70]+0x41 bit 3), the thing-manager accessor @ 0x00686AF0
//          (`mov eax,[0x013B8A1C] ; ret`, a member on `this` that ignores it), CThingManager::RemapUIDForSerialisation
//          @ 0x0051E210 (`ret 14h`: bool, bool, ulong, unsigned __int64 -> unsigned __int64 in edx:eax).
//
// Shape: the vector is a reference (`mov ebx,[esp+8]`, first/last re-read through ebx: `mov eax,[ebx+4]` at the loop
// tail), an 8-byte element (`add esi,8`), the result stored back as edx:eax. Arguments evaluate right to left: the
// UID (hi then lo), the owner's level short (`movsx`), the IsLevelLess call on the owner, the constant `false`, then
// the manager accessor as the object expression. The owner is CTCBase::ParentThing at +4 (engine/CTCBase.h); the
// container is the retail 12-byte vector (first/last/end), modelled locally. CThing has no engine header.
// NF556 (2026-11-30): onto engine/CTCInventoryMap.h (the private const member, line 137) and engine/CThingManager.h (RemapUIDForSerialisation)
//   with the shared STLport vector<unsigned __int64>: self Ego_r + FableWin ?RemapUIDsForLoading@CTCInventoryMap@@ABEXAAV?$vector@_KV?$allocator@_K@std@@@std@@@Z;
//   the thing manager comes from the const CTCBase::GetThingManager 0x00686AF0 (its landed PDB self; was the CTCInventoryMap stand-in).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CTCInventoryMap.h"

void CTCInventoryMap::RemapUIDsForLoading(std::vector<unsigned __int64>& uids) const
{
    for (std::vector<unsigned __int64>::iterator it = uids.begin(); it != uids.end(); ++it)
        *it = GetThingManager().RemapUIDForSerialisation(false, GetParentThing().IsLevelLess(), GetParentThing().GetCurrentMapNumber(), *it);
}
