// CTCRegionFollower::IsCreatureAllowedInRegionAt(const CThing* creature, const C3DVector& position) -- a creature with a def may follow into the region at a position unless its def says it is not allowed in protected towns and the region's def is a protected town
// Leaf: ?IsCreatureAllowedInRegionAt@CTCRegionFollower@@QBE_NABVCThingAICreature@@ABVC3DVector@@@Z
// Name fix (agentNF36 2026-11-16): Ego_r.pdb spells the creature parameter const CThingAICreature& (was const CThing*); the body
// reads it through its CThing base at +0 (forward declaration only: no local CThingAICreature model).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x006AEBF0, 248 bytes, `ret 8`.
// Callees: CDefClassBase::GetSubDef<CCreatureDef>(CDefPointer<const CCreatureDef>*) @ 0x00485815, CTCBase::PeekWorldMap() const
//   @ 0x00686D20 (three times), CWorldMap::GetMapNumberAt(const C3DVector&) const (virtual slot 16, +0x40),
//   CWorldMap::GetRegionNumberMapIsIn(long) const @ 0x004FC190, CWorldMap::GetRegion(long) const @ 0x004FC180; the defs'
//   virtual slot 1 on the last release.
// Layout: the creature's def pointer at +0x70; retail CCreatureDef AllowedInProtectedTowns +0xCC (PDB 0xDC); CRegion PDef +0x24
//   (PDB 0x2C, 8 lower behind the two 12-byte vectors); CRegionDef protected-town flag +0x70 (named descriptively).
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
#include "engine/C3DVector.h"
class CRegionDef : public CDefPointeeBase { public:
    unsigned char _pad1c[0x70 - 0x1c];
    bool ProtectedTown;                                 // +0x70
};
class CRegion { public:
    unsigned char _pad00[0x24];
    CDefPointer<CRegionDef> PDef;                       // +0x24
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
            CDefPointer<CRegionDef> regionDef = region.PDef;
            if (!regionDef.IsNull() && regionDef->ProtectedTown)
                return false;
        }
    }
    return true;
}