// CCreatureAction_DragonLandFireball::PerformAction() -- fetch the dragon's weapon sub-def and its shot def, create the fireball shot thing at the dragon's DRAGON_MOUTH_DUMMY dummy, keep it in PShot, add its named shot TC and Init it (shooter = dragon, target = PTarget, the dragon's shot accuracy)
// Leaf: ?PerformAction@CCreatureAction_DragonLandFireball@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F3100, length 513 bytes (+ int3 padding), plain `ret`. No call site or vtable
//   reference survives in retail (xref: none), so the class comes from the Ego_r.pdb symbol order: PerformAction of
//   CCreatureAction_DragonFlight (retail 0x008F3020), CCreatureAction_DragonLandFireball, CCreatureAction_DragonFireBlastBase
//   (retail 0x008F3310); the catalog label "CCreatureAction_BriarRoseShotFarOutof::PerformAction" is propagated from the
//   byte-identical twin 0x008C0900 (only the dummy-name literal differs: "DRAGON_MOUTH_DUMMY" @ 0x01285B4C).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CDefClassBase::GetSubDef<CWeaponDef> @ 0x0042B1A6, CCreatureActionBase::GetWorld @ 0x00692940,
//   CDefinitionManager::GetDef<CThingShotDef> @ 0x0078B230, CThing::GetPos @ 0x004C73D0, CCharString::CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString
//   @ 0x0099EAE0, NGraphicAppearance::CTCGraphicAppearance::GetDummyObject @ 0x004C08C0, CThingObject::Create @ 0x00703210, CBaseIntelligentPointer ctor @ 0x00A01B10 /
//   SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10, CThingCreatureBase::GetShotAccuracyPercentage @ 0x00663B10, CDefStringTable::GetString @ 0x009D49B0 on GDefStringTable
//   0x013CA828, CThing::AddTC @ 0x004C9D60, NThingShot::CTCShotDefinitionBase::Init @ 0x007C0690.
// Shape: the source as the headers of the unit give it: GetSubDef and GetDef are member templates whose bodies this unit sees (both copies equal retail's
//   functions), so VC7.1 knows that the addresses of the two def pointers do not escape. `acc` is read before the TC name is built; the name is a named local in its own block. The shot def goes by
//   value to Init (inline copy: store and ++RefCount in the argument slot); the ability pointer is a null temporary.
// Layout: PShot at +0x114, because retail CCombatActionBase is 0x114 bytes (the twin's evidence); the PDB has +0x12c.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHINGSHOTDEF_DEFSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_GETSHOTACCURACYPERCENTAGE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_GFFASTONEOVERSQRT_NEWTON_PAREN
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_INIT
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD   // NF346: GetDef<T> copies = retail (the re-reading SetDynamicCast, owner 0x0066C340; as 0x0066B370)
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "rebuild_abi.h"
#include "fable_string.h"
#include "fable_definition_table.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/ThingAlive.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingObject.h"
#include "engine/CRightHandedSet.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CThingBaseDef.h"
#include "engine/CWeaponDef.h"
#include "engine/CThingShotDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
// The unit emits its own copy of the callee: retail's compiler saw this body (declared only, the row does not match). The text is the header's size body
// (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CWEAPONDEF_SIZE_BODY) without `inline`: like at HEAD the definition is strong, because the home 0x0042B1A6 and five more
// landed rows define the name strongly; a pick-any copy would clash with them in the link. The opt-in replaces it when those rows are cured.
#pragma optimize("y", off)
#pragma optimize("s", on)
template <> __declspec(noinline) bool CDefClassBase::GetSubDef<CWeaponDef>(CDefPointer<const CWeaponDef>* def) const   // 0x0042B1A6
{
    const CSubDefInfo* psub_def_info = GetPSubDefInfo(CWeaponDef::StatGetTypeName());
    if (psub_def_info) {
        CDefPointer<const CDefClassBase> pbase(PDefManager->GetPDefFromGlobalIndex(psub_def_info->DefIndex));
        def->SetDynamicCast(pbase);
        return true;
    }
    return false;
}
#pragma optimize("", on)
#include "engine/CGameDefinitionManager.h"
#include "engine/CWorld.h"
#include "engine/NThingShot_CTCShotDefinitionBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_DragonLandFireball.h"

void CCreatureAction_DragonLandFireball::PerformAction()
{
    CDefPointer<const CWeaponDef> pweapon_def;
    PCreature->PeekBaseDef().GetSubDef(&pweapon_def);
    CDefPointer<const CThingShotDef> pshot_def;
    GetWorld().PeekDefinitionManager().GetDef(pweapon_def->Shot, &pshot_def);
    C3DVector start_pos = PCreature->GetPos();
    CRightHandedSet orientation;
    PCreature->GetTCGraphicAppearance()->GetDummyObject("DRAGON_MOUTH_DUMMY", 0, 0, start_pos, orientation, 1.0f);
    CThing* pobject = CThingObject::Create(pshot_def->ObjectDef, start_pos, PCreature->GetPlayerNumber(), 0, 0, "");
    if (pobject) {
        PShot = CIntelligentPointer<CThing>(pobject);
        long acc = PCreature->GetShotAccuracyPercentage();
        NThingShot::CTCShotDefinitionBase* ptc_shot;
        {
            CCharString name = pshot_def->ShotDefinitionClassName.GetString();
            ptc_shot = static_cast<NThingShot::CTCShotDefinitionBase*>(PShot->AddTC(name, true, 0));
        }
        ptc_shot->Init(pshot_def, PCreature.Get(), 0, PTarget.Get(), (float)acc, 1.0f, 0.0f, CDefPointer<const CMeleeCombatAbilityDef>());
    }
}
