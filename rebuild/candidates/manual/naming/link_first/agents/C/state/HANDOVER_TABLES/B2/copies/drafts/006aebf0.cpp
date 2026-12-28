// CTCRegionFollower::IsCreatureAllowedInRegionAt(const CThing* creature, const C3DVector& position) -- a creature with a def may follow into the region at a position unless its def says it is not allowed in protected towns and the region's def is a protected town
// Leaf: ?IsCreatureAllowedInRegionAt@CTCRegionFollower@@QBE_NABVCThingAICreature@@ABVC3DVector@@@Z
// Name fix (agentNF36 2026-11-16): Ego_r.pdb spells the creature parameter const CThingAICreature& (was const CThing*); the body
// reads it through its CThing base at +0 (forward declaration only: no local CThingAICreature model).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AEBF0, 248 bytes, `ret 8`.
// Callees (CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, GetSubDefIndex slot 14 and
//   CDefinitionManagerBase::GetPDefFromGlobalIndex 0x009ADA10 only inside the shared GetSubDef body): CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>*) @ 0x00485815, CTCBase::PeekWorldMap() const
//   @ 0x00686D20 (three times), CWorldMap::GetMapNumberAt(const C3DVector&) const (virtual slot 16, +0x40),
//   CWorldMap::GetRegionNumberMapIsIn(long) const @ 0x004FC190, CWorldMap::GetRegion(long) const @ 0x004FC180; the defs'
//   virtual slot 1 on the last release.
// Layout: the creature's def pointer at +0x70; retail CCreatureDef AllowedInProtectedTowns +0xCC (PDB 0xDC); CRegion PDef +0x24
//   (PDB 0x2C, 8 lower behind the two 12-byte vectors); CRegionDef PreventHeroWeaponUse +0x70 (engine/CRegionDef.h).
// Shape: the creature def is read twice through an inline by-value getter (copy +1, temporary release -1): once for the
//   null test (bool kept in bl), once as the GetSubDef `this`; the CCreatureDef and CRegionDef pointers are CDefPointer
//   locals (copy-construct +1, release on every exit; the dereferenced region def's null test folds). The shared
//   GetSubDef body is in sight, so VC7.1 keeps the filled def in esi. The copy constructor is the one of engine/CDefPointer.h.
#include "fable_compiler.h"
// GetSubDef<CCreatureDef> is the shared template of engine/CDefinitionManager.h in its size body (0x00485815), not a stand-in.
// Inline-budget: the noinline in those shared GetSubDef bodies -- retail calls 0x00485815 out of line; the body in sight tells VC7.1 that the out pointer does not escape.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY      // homes 0x00485033 / 0x0048550C
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY   // 0x00485815
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CRegionDef.h"
#include "engine/C3DVector.h"
class CRegion { public:
    unsigned char _pad00[0x24];
    CDefPointer<const CRegionDef> PDef;                       // +0x24
};
class CWorldMap { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual long GetMapNumberAt(const C3DVector& position) const;   // slot 16 (+0x40)
    long GetRegionNumberMapIsIn(long mapNumber) const;  // 0x004FC190
    const CRegion& GetRegion(long region) const;        // 0x004FC180
};
class CThingAICreature;
class CThing {
public:
    unsigned char _pad00[0x70];
    CDefPointer<CDefClassBase> PDef;                    // +0x70
    CDefPointer<CDefClassBase> GetPDef() const { return PDef; }
};
class CTCBase
{
protected:
    const CWorldMap& PeekWorldMap() const;   // 0x00686D20
};

class CTCRegionFollower : public CTCBase { public:
    void*   __vftable;                                  // +0x00 (CTCBase)
    CThing* ParentThing;                                // +0x04
    unsigned char _pad08[0x4];
    bool IsCreatureAllowedInRegionAt(const CThingAICreature& creature, const C3DVector& position) const;
};

bool CTCRegionFollower::IsCreatureAllowedInRegionAt(const CThingAICreature& creatureRef, const C3DVector& position) const
{
    const CThing* creature = (const CThing*)&creatureRef;
    bool hasDef = !creature->GetPDef().IsNull();
    if (hasDef) {
        CDefPointer<const CCreatureDef> creatureDef;
        bool ok = creature->GetPDef()->GetSubDef(&creatureDef);
        if (ok && !creatureDef->AllowedInProtectedTowns) {
            const CRegion& region = PeekWorldMap().GetRegion(PeekWorldMap().GetRegionNumberMapIsIn(PeekWorldMap().GetMapNumberAt(position)));
            CDefPointer<const CRegionDef> regionDef = region.PDef;
            if (!regionDef.IsNull() && regionDef->PreventHeroWeaponUse)
                return false;
        }
    }
    return true;
}