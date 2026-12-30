// CTCEnemy::CTCEnemy(CThing&) -- initialize enemy and ally lists and resolve the owner's faction.
// Leaf: ??0CTCEnemy@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0076C8A0, 254 bytes, `ret 4`.
// Unit: tc_enemy.cpp. The file also defines SetFaction 0x0076C810, which retail expands here (FableWin.pdb: the constructor lines 38-46, SetFaction 50-52);
//   the row 0x0076C810 includes it. With a declaration of SetFaction alone this function has 241 bytes.
#define FABLE_RETAIL_CTCENEMY_IMPLICIT_DTOR   // the deleting destructor in the class table equals 0x0076D900
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CENEMYDEF_TYPENAME_INLINE   // PLAN3 N2 S2_SIZE2: inline StatGetTypeName, so the GetSubDef<CEnemyDef> pick-any copy equals the home 0x006C7720 (was a call)
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_FACTIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CENEMYDEF
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCEnemy.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEnemyDef.h"
#include "engine/CDefString.h"
#include "engine/CFactionManager.h"
#include "engine/CWorld.h"
// The list base constructor's copy in the size form of its home 0x00655AD8; the constructor below expands it as before.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template <> inline _List_base<CIntelligentPointer<const CThing>, allocator<CIntelligentPointer<const CThing> > >::_List_base(const allocator<CIntelligentPointer<const CThing> >&)
    : _M_node(allocator<_List_node<CIntelligentPointer<const CThing> > >(), 0)
{
    _List_node<CIntelligentPointer<const CThing> >* n=_M_node.allocate(1);n->_M_next=n;n->_M_prev=n;_M_node._M_data=n;
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
#include "engine/CDefClassBase_GetSubDef.h"
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
void CTCEnemy::SetFaction(const CCharString& faction)
{
    PFaction=PeekWorld().GetFactionManager().GetPFaction(faction);
}
CTCEnemy::CTCEnemy(CThing& thing)
    : CTCBase(thing),FriendsWithEverythingFlag(false),EnableFollowersEnemyProxy(true),PFaction(0)
{
    CDefPointer<const CThingBaseDef> pthing_def;
    GetDefinitionManager().GetDef(ParentThing->GetDefGlobalIndex(),&pthing_def);
    CDefPointer<const CEnemyDef> penemy_def;
    if(pthing_def->GetSubDef(&penemy_def))
        SetFaction(GetDefinitionManager().GetDefNameFromGlobalIndex(penemy_def->Faction));
}