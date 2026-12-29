// CTCRegionFollower::IsCreatureAllowedInRegionAt(const CThing* creature, const C3DVector& position) -- a creature with a def may follow into the region at a position unless its def says it is not allowed in protected towns and the region's def is a protected town
// Leaf: ?IsCreatureAllowedInRegionAt@CTCRegionFollower@@QBE_NABVCThingAICreature@@ABVC3DVector@@@Z
// Name fix (agentNF36 2026-11-16): Ego_r.pdb spells the creature parameter const CThingAICreature& (was const CThing*); the
// classes are engine/CThingAICreature.h, CRegion.h, CWorldMap.h and CTCRegionFollower.h; the definition is creature.GetPBaseDef().
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AEBF0, 248 bytes, `ret 8`.
// Callees: CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>*) @ 0x00485815, CTCBase::PeekWorldMap() const
//   @ 0x00686D20 (three times), CWorldMap::GetMapNumberAt(const C3DVector&) const (virtual slot 16, +0x40),
//   CWorldMap::GetRegionNumberMapIsIn(long) const @ 0x004FC190, CWorldMap::GetRegion(long) const @ 0x004FC180; the defs'
//   virtual slot 1 on the last release.
// Layout: the creature's def pointer at +0x70; retail CCreatureDef AllowedInProtectedTowns +0xCC (PDB 0xDC); CRegion PDef +0x24
//   (PDB 0x2C, 8 lower behind the two 12-byte vectors); CRegionDef PreventHeroWeaponUse +0x70 (engine/CRegionDef.h).
// Shape: the creature def is read twice through an inline by-value getter (copy +1, temporary release -1): once for the
//   null test (bool kept in bl), once as the GetSubDef `this`; the CCreatureDef and CRegionDef pointers are CDefPointer
//   locals (copy-construct +1, release on every exit; the dereferenced region def's null test folds). GetSubDef is the
//   shared body of engine/CDefClassBase_GetSubDef.h; the handles are engine/CDefPointer.h's.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY
#include "engine/CDefClassBase_GetSubDef.h"
#include "fable_compiler.h"
#include "engine/CRegionDef.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PBASEDEF
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_PREGIONDEF
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTCREGIONFOLLOWER
#define FABLE_RETAIL_CTCREGIONFOLLOWER_REGIONLOAD
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCRegionFollower.h"

bool CTCRegionFollower::IsCreatureAllowedInRegionAt(const CThingAICreature& creature, const C3DVector& position) const
{
    bool hasDef = !creature.GetPBaseDef().IsNull();
    if (hasDef) {
        CDefPointer<const CCreatureDef> creatureDef;
        bool ok = creature.GetPBaseDef()->GetSubDef(&creatureDef);
        if (ok && !creatureDef->AllowedInProtectedTowns) {
            const CRegion& region = PeekWorldMap().GetRegion(PeekWorldMap().GetRegionNumberMapIsIn(PeekWorldMap().GetMapNumberAt(position)));
            CDefPointer<const CRegionDef> regionDef = region.GetPRegionDef();
            if (!regionDef.IsNull() && regionDef->PreventHeroWeaponUse)
                return false;
        }
    }
    return true;
}
