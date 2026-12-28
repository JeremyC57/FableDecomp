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