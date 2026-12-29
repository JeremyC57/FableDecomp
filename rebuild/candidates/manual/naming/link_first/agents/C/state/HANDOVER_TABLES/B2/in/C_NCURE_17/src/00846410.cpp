// CCreatureAction_Undress::PerformAction() -- take every type-2 appearance modifier the creature wears whose object def's appearance-modifier sub def is removable, then for each (last first) take it off and drop the item as a thing at the head position, offset by a random +-0.2 in X/Y, and give it that offset (with 0.15 up) as its velocity
// Leaf: ?PerformAction@CCreatureAction_Undress@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00846410, length 580 bytes, plain `ret` (virtual).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CVectorMap::LowerBound @ 0x0040F020, malloc (CRT
//          import thunk) @ 0x00BFEA0E, CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierList(list<long>&,
//          EHeroAttachableAppearanceModifierType) const @ 0x00706800 / RemoveAppearanceModifier(long) @ 0x00706370, CCreatureActionBase::GetPDefinitionManager
//          @ 0x00692910 / GetPWorld @ 0x00692940 / GetPlayer @ 0x00692930, CDefinitionManager::GetDef(long,
//          CDefPointer*) @ 0x0042B040, CDefClassBase::GetSubDef(CDefPointer*) @ 0x0057FF92, CWorld random seed
//          @ 0x0049D810, GFFloatRandom @ 0x004978A0 (__fastcall), free @ 0x00BFEA14, CCharString @ 0x0099EBF0 / ~
//          @ 0x0099EAE0, CThingCreatureBase::GetHeadPos(bool) @ 0x00661B40, CThingObject::Create @ 0x00703210
//          (__fastcall), thing velocity setter @ 0x006A4DC0, ~list<long> @ 0x0042AB73.
// Name fix (agentNF 2026-11-10): the worn list is the shared STLport 4.6 list<long>; ~_List_base 0x0042AB73, GetAppearanceModifierList
//   0x00706800 and RemoveAppearanceModifier 0x00706370 bound under their PDB spellings (were ??1CLongList@@, GetModifiers(CLongList&),
//   AddAppearanceModifier_00706370; names: Ego_r/FableWin name sets, landed 0x005B4EBA / 0x007066A0 bindings).
// Shape: GetDef/GetSubDef have their real bodies visible (below, size mode as their homes; the out pointer does not escape), so the def pointers stay
//   in ebp/ebx across loop 1 (ebx is pushed around that loop only). The STLport list<long> ctor zero-inits its node
//   member, then links a fresh 12-byte sentinel through a local before storing it. The item offset is a
//   C3DVector with Z = 0 (its three words stand in the frame, the addition of zero is folded); the name, player, offset and position live in a block of
//   their own so the "" CCharString dies right after Create.
// agentNF164 (q5102): CCreatureActionBase::GetWorld 0x00692940 takes its PDB spelling ?GetWorld@CCreatureActionBase@@IAEAAVCWorld@@XZ (Ego_r.pdb +
//   FableWin.pdb protected, CWorld& return) (engine/CCreatureActionBase.h; was
//   ?GetPWorld@CCreatureActionBase@@QBEPAUCRandomSource@@XZ, cast to CWorld* at each use; the casts are gone).
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY   // 0x00485033, 0x0048550C
#define FABLE_RETAIL_CDEFPOINTER_CAPPEARANCEMODIFIERDEF_SETDYNAMICCAST_SIZE_BODY   // 0x00592E9E
#define FABLE_RETAIL_CAPPEARANCEMODIFIERDEF_STATGETTYPENAME
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_POPBACK
#include "stlport/fable_containers.h"   // malloc 0x00BFEA0E / free 0x00BFEA14 (MSVCR71 import thunks) through allocator<_List_node<long> >
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#define FABLE_RETAIL_STLP_THING_BITSET_SPEED_OWNER_PASS26   // bitset<274>::test 0x00410DE0 likewise
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33   // GetTC tests UsingComponents itself, as its copies in Fable.exe do
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PBASEDEF
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_APPLYACCELERATION
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_HEADPOS
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS
#define FABLE_RETAIL_CCREATUREACTIONBASE_GETPLAYER
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_APPLYACCELERATION
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_GETNUMBER
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_COVERS
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_EDIT
#include "fable_string.h"
#include "stlport/fable_thing_bitset.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CThingObjectDef.h"
#include "engine/CAppearanceModifierDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/GFDebugPDynamicCast.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CThingObject.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CPlayer.h"
#include "engine/GFFloatRandom.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
// The definition lookups 0x0042B040 and 0x0057FF92 with the text and the settings of their own rows; strong definitions there, as at HEAD here.
// GetDef is noinline: Fable.exe calls it in the loop; without that VC7.1 expands it there (616 bytes instead of 580).
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template<> __declspec(noinline) bool CDefinitionManager::GetDef<CThingObjectDef>(long index, CDefPointer<const CThingObjectDef>* out) const
{
    if (index > 0) {
        CDefPointer<const CDefClassBase> def = GetPDefFromGlobalIndex(index);
        if (def.Get()) {
            out->SetDynamicCast(def);
            return true;
        }
    }
    return false;
}
template<> bool CDefClassBase::GetSubDef<CAppearanceModifierDef>(CDefPointer<const CAppearanceModifierDef>* out) const
{
    const CSubDefInfo* info = GetPSubDefInfo(CAppearanceModifierDef::StatGetTypeName());
    if (info) {
        CDefPointer<const CDefClassBase> def = PDefManager->GetPDefFromGlobalIndex(info->DefIndex);
        out->SetDynamicCast(def);
        return true;
    }
    return false;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif


// STLport 4.6 list<long> (stlport/fable_containers.h): the constructor is expanded here, the _List_base destructor is called out of
// line (??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ 0x0042AB73): declared as an explicit specialisation, no body.
template<> std::_List_base<long, std::allocator<long> >::~_List_base();

class CCreatureAction_Undress : public CCreatureActionBase {   // Ego_r.pdb, FableWin.pdb; no engine header
public:
    virtual void PerformAction();
};

void CCreatureAction_Undress::PerformAction()
{
    CTCHeroAttachableAppearanceModifiers* modifiers;
    if (!PCreature->GetTC(&modifiers))
        return;
    std::list<long> worn;
    modifiers->GetAppearanceModifierList(worn, APPEARANCE_CLOTHING);
    for (std::list<long>::iterator it = worn.begin(); it != worn.end(); ) {
        CDefPointer<const CThingObjectDef> def;
        CDefPointer<const CAppearanceModifierDef> modifier;
        if (PeekDefinitionManager().GetDef(*it, &def) && def->GetSubDef(&modifier) && !modifier->IsRemoveable)
            it = worn.erase(it);
        else
            ++it;
    }
    while (!worn.empty()) {
        long item = worn.back();
        modifiers->RemoveAppearanceModifier(item);
        C3DVector velocity;
        velocity.X = 0.2f - GFFloatRandom(0.4f, GetWorld().GetWorldSeed());
        velocity.Y = 0.2f - GFFloatRandom(0.4f, GetWorld().GetWorldSeed());
        velocity.Z = 0.15f;
        CThingObject* thing;
        {
            CCharString name("");
            long player = GetPlayer().GetNumber();
            C3DVector position = PCreature->GetHeadPos(true) + C3DVector(velocity.X, velocity.Y, 0.0f);
            thing = CThingObject::Create(item, position, player, 0, 0, name);
        }
        if (thing)
            thing->ApplyAcceleration(velocity);
        worn.pop_back();
    }
}

// The mode at the end of the file is the mode of the template copies: size, as the homes of GetTC<CTCHeroAttachableAppearanceModifiers>
// 0x005B2DF4 and of the members of list<long> 0x00429B02, 0x0042AB58 and 0x005791B5.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
