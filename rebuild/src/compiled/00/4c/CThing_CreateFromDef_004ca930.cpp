// CThing::CreateFromDef(const CThingBaseDef& def) -- reserves room for the def's component list, adds each listed component by its
// string-table name (its override flag forced on for a physical thing while the world serialises the hero state), then takes the
// kill-lock bit from the def
// Leaf: ?CreateFromDef@CThing@@MAEXABVCThingBaseDef@@@Z
// Identity: CThing vtable 0x01239ABC slot 15 (protected virtual); Ego_r.pdb (0x004CD160) + FableWin.pdb (0x01CF3810)
//   ?CreateFromDef@CThing@@MAEXABVCThingBaseDef@@@Z (T3 nf374 port, agent BEH18: the old self ?CreateFromDef@CThing@@QAEXPBUCThingDef@@@Z
//   and the stand-in CComponentMap / CThingDef / STCDefEntry / m_loadingSavedGame local models are gone).
// Retail: Fable.exe (TLC, VC7.1) @ 0x004CA930, 204 bytes (+4 int3). `ret 4`.
// Callees: std::vector<std::pair<ETCInterfaceType,CTCBase*> >::reserve 0x004CC9B0 on Components (+0x44; CVectorMap derives CArray /
//          std::vector), CDefStringTable::GetString(long) 0x009D49B0 on GDefStringTable (CDefString's inline conversion),
//          CThing::AddTC(const CCharString&, bool, const CTCParamsBase*) 0x004C9D60, ~CCharString 0x0099EAE0.
// Shape: the force flag is a frame byte (0, then 1 when type flag bit 1 is set and CWorld::SerialisingHeroState +0x102 is on); the
//        reserve count is the signed pair distance (`sar 3`) plus the def's signed component count; the loop keeps the index in ebx
//        and the 9-byte entry offset in edi, re-reading the entry pointer and the count after the calls; the override byte goes to
//        the dead argument slot, then 1 under the force flag, pushed as a dword; StartKillLocked (+0x41 bit 2) lands in KillLocked
//        (+0x91 bit 6) through the `shl 4 / and 40h` merge.
// Headers: engine/CThing.h (FABLE_RETAIL_CTHING_LOADSINGLE: slot 15 protected), engine/CThingBaseDef.h _COMPONENTS with
//          engine/CThingComponentSet.h _ENTRIES (DEF12) and the requested _GETCOMPONENT + engine/CSmallVector.h _CONST_ACCESS accessors
//          (FableWin.pdb ?GetNoComponents / ?GetComponent / CSmallVector ?size / ??A, one PDB set), engine/CThingManager.h GetWorld,
//          engine/CWorld.h IsSerialisingHeroState (FableWin.pdb ?IsSerialisingHeroState@CWorld@@QBE_NXZ).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGBASEDEF_COMPONENTS
#define FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES
#define FABLE_RETAIL_CTHINGCOMPONENTSET_GETCOMPONENT
#define FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_GETWORLD
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CClassFactory.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CWorld.h"

void CThing::CreateFromDef(const CThingBaseDef& def)
{
    bool force_override = false;
    if ((GetTypeFlags() & 2) && GetPCurrentThingManager()->GetWorld().IsSerialisingHeroState())
        force_override = true;
    Components.reserve(Components.size() + def.Components.GetNoComponents());
    for (long i = 0; i < def.Components.GetNoComponents(); ++i) {
        CCharString name = def.Components.GetComponent(i).Name.GetString();
        bool override_tc = def.Components.GetComponent(i).Override;
        if (force_override)
            override_tc = true;
        AddTC(name, override_tc, 0);
    }
    KillLocked = def.StartKillLocked;
}
