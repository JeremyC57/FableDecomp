// CCreatureAction_WearGameObject::PerformAction() -- put on the thing the creature carries in its primary slot: fetch
//   its object def; when the creature has attachable appearance modifiers and the def has an appearance-modifier sub
//   def, take off every worn modifier that conflicts with its slot (dropping each as a thing at the head position, a
//   random +-0.2 X/Y offset, pushed by that offset and 0.15 up); then kill the carried thing and wear its def
// Leaf: ?PerformAction@CCreatureAction_WearGameObject@@UAEXXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00846100, length 687 bytes, plain `ret` (virtual).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, LowerBound @ 0x004365B0 (const) / 0x0040F020,
//   CTCCarrying::GetThingInPrimarySlot @ 0x006A1440, GetPDefinitionManager @ 0x00692910 / GetPWorld @ 0x00692940 /
//   GetPlayer @ 0x00692930, CDefinitionManager::GetDef @ 0x0042B040, GetSubDef @ 0x0057FF92, modifiers: conflicting
//   list @ 0x00706B50, RemoveAppearanceModifier @ 0x00706370, AddAppearanceModifier @ 0x00706880, list::remove
//   @ 0x0084ACE0, ~list @ 0x0042AB73, CThing::Kill(bool) @ 0x004C9B80, CTCPhysicsBase::ApplyAcceleration @ 0x006B0210,
//   CWorld random seed @ 0x0049D810, GFFloatRandom @ 0x004978A0, CCharString @ 0x0099EBF0 / ~ @ 0x0099EAE0,
//   GetHeadPos @ 0x00661B40, CThingObject::Create @ 0x00703210 (__fastcall).
// Name fix (agentNF 2026-11-10): `worn` is the shared STLport 4.6 list<long>; ~_List_base 0x0042AB73, list<long>::remove 0x0084ACE0
//   (header opt-in FABLE_RETAIL_STLP_LIST_REMOVE_DECL, real _list.c body as a same-TU explicit specialisation) and
//   GetAppearanceModifierListWithCoversBodyAreaFlags 0x00706B50 (Ego_r name set, catalog) bound under their real spellings (were
//   ??1CLongList@@, ?remove@CLongList@@, ?GetConflictingModifiers@..).
// Layout: the shared classes, as CCreatureAction_Undress::PerformAction (0x00846410); thing +0x60 physics TC, +0x8c def index (word).
// Shape: the item offset is a C3DVector with Z = 0, added to the head position.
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
#define FABLE_RETAIL_STLP_LIST_REMOVE_DECL
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27   // 0x004365B0 likewise
#define FABLE_RETAIL_STLP_THING_BITSET_SPEED_OWNER_PASS26   // bitset<274>::test 0x00410DE0 likewise
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33   // GetTC tests UsingComponents itself, as its copies in Fable.exe do
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27   // PeekTC likewise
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
#define FABLE_RETAIL_CTCCARRYING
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
#include "engine/CTCCarrying.h"
// The definition lookups 0x0042B040 and 0x0057FF92 with the text and the settings of their own rows; strong definitions there, as at HEAD here.
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template<> bool CDefinitionManager::GetDef<CThingObjectDef>(long index, CDefPointer<const CThingObjectDef>* out) const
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

// STLport 4.6 list<long> (stlport/fable_containers.h): returned by value into `worn`; the _List_base destructor is called out of
// line (??1?$_List_base@JV?$allocator@J@std@@@std@@QAE@XZ 0x0042AB73), declared here as an explicit specialisation, no body.
template<> std::_List_base<long, std::allocator<long> >::~_List_base();

#pragma auto_inline(off)
// STLport 4.6 _list.c list::remove, the same-TU instance retail calls out of line (0x0084ACE0, ?remove@?$list@JV?$allocator@J@std@@@std@@QAEXABJ@Z).
template<> void std::list<long>::remove(const long& __val)
{
    iterator __first = begin();
    iterator __last = end();
    while (__first != __last) {
        iterator __next = __first;
        ++__next;
        if (__val == *__first) erase(__first);
        __first = __next;
    }
}
#pragma auto_inline(on)

class CCreatureAction_WearGameObject : public CCreatureActionBase {   // Ego_r.pdb, FableWin.pdb; no engine header
public:
    virtual void PerformAction();
};

void CCreatureAction_WearGameObject::PerformAction()
{
    const CTCCarrying* carrying;
    PCreature->PeekTC(&carrying);
    CThing* item = carrying->GetThingInPrimarySlot();
    if (item == 0 || item->GetDefGlobalIndex() == 0)
        return;
    CDefPointer<const CThingObjectDef> def;
    PeekDefinitionManager().GetDef(item->GetDefGlobalIndex(), &def);
    CTCHeroAttachableAppearanceModifiers* modifiers;
    if (PCreature->GetTC(&modifiers)) {
        CDefPointer<const CAppearanceModifierDef> modifier;
        if (def->GetSubDef(&modifier)) {
            std::list<long> worn = modifiers->GetAppearanceModifierListWithCoversBodyAreaFlags(modifier->CoversBodyAreaFlags, APPEARANCE_CLOTHING);
            while (!worn.empty()) {
                long id = worn.back();
                modifiers->RemoveAppearanceModifier(id);
                worn.remove(id);
                C3DVector velocity;
                velocity.X = 0.2f - GFFloatRandom(0.4f, GetWorld().GetWorldSeed());
                velocity.Y = 0.2f - GFFloatRandom(0.4f, GetWorld().GetWorldSeed());
                velocity.Z = 0.15f;
                CThingObject* thing;
                {
                    CCharString name("");
                    long player = GetPlayer().GetNumber();
                    C3DVector position = PCreature->GetHeadPos(true) + C3DVector(velocity.X, velocity.Y, 0.0f);
                    thing = CThingObject::Create(id, position, player, 0, 0, name);
                }
                if (thing)
                    thing->GetPhysicsTC()->ApplyAcceleration(velocity);
            }
        }
    }
    item->Kill(true);
    if (PCreature->GetTC(&modifiers))
        modifiers->AddAppearanceModifier(item->GetDefGlobalIndex());
}

// The mode at the end of the file is the mode of the template copies: size, as the homes of PeekTC<const CTCCarrying> 0x0059422B,
// GetTC<CTCHeroAttachableAppearanceModifiers> 0x005B2DF4 and list<long>::erase 0x00429B02.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
