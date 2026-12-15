// CGroundNavigatorExternalInterface::GetMaxPathCost() const -- the creature's navigation def (CCreatureNavigationDef sub-def of its thing def) maximum path cost
// Leaf: ?GetMaxPathCost@CGroundNavigatorExternalInterface@@UBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006CDB90, 52 bytes, thiscall, `ret`.
// Identity (proven): vtable 0x0125EC9C (RTTI CGroundNavigatorExternalInterface) slot 19, beside slot 18 GetMinPathCost
//   (0x006CDB50, the +0x28 twin); Ego_r.pdb ?GetMaxPathCost@CGroundNavigatorExternalInterface@@UBEMXZ and
//   CCreatureNavigationDef::MinPathCost +0x28 / MaxPathCost +0x2C (Ego_r.pdb, the same def whose Radius +0x30 the landed
//   ctor 0x006CD890 reads).
// Callees: CDefClassBase::GetSubDef<CCreatureNavigationDef>(CDefPointer<const CCreatureNavigationDef>*) const 0x006CD2F0
//   (landed; Ego_r.pdb template spelling), the def's virtual slot 1 (+4) when its count drops to zero.
// Layout: Creature +0x04 (engine/CGroundNavigatorExternalInterface.h; the class is polymorphic, so it is modelled
//   locally as in the landed ctor 0x006CD890), the creature's thing def (CDefClassBase*) +0x70.
// Shape: the out pointer is a zeroed local released by its destructor with no null test (the visible GetSubDef body shows a hit
//   is non-null), so the float is read before the release and comes back through the frame slot.
// Family (c) (PLAN3 S2_FC8): the def side comes from the shared headers (was a local CDefPointeeBase / CCreatureNavigationDef / CDefPointer /
//   CDefClassBase model and a same-TU stand-in GetSubDef body over the made-up FindDef_CDefClassBase_GetSubDef_0 callee, which defined the
//   PDB-named pick-any COMDAT ??$GetSubDef@VCCreatureNavigationDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureNavigationDef@@@@@Z with
//   25 fake bytes). The visible noinline GETSUBDEF_BODY compiles to the home 0x006CD2F0's 182 B copy. The local CDefHolder shape helper is gone: with the
//   body visible, the shared CDefPointer's destructor compiles to the same release with no null test.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF
#define FABLE_RETAIL_CCREATURENAVIGATIONDEF_SUBDEF_BASE
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CCreatureNavigationDef.h"
#include "engine/CDefinitionManager.h"

class CThingCreatureBase { public:
    unsigned char  _pad00[0x70];
    CDefClassBase* PDef;                           // +0x70
};
class CGroundNavigatorExternalInterface { public:  // vtable 0x0125EC9C
    virtual ~CGroundNavigatorExternalInterface();
    CThingCreatureBase* Creature;                  // +0x04
    float               Radius;                    // +0x08
    virtual float GetMaxPathCost() const;
};

float CGroundNavigatorExternalInterface::GetMaxPathCost() const
{
    CDefPointer<const CCreatureNavigationDef> def;
    Creature->PDef->GetSubDef(&def);
    return def->MaxPathCost;
}