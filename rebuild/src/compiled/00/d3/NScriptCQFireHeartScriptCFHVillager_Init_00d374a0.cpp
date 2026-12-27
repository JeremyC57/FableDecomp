// NScript::CQ_FireHeartScript::CFH_Villager::Init() -- take the villager's id from its data string, register Me in the parent's Villagers slot, clear its ShouldVillagerSpeak flag and make it unpushable
// Leaf: ?Init@CFH_Villager@CQ_FireHeartScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D374A0, 135 bytes, thiscall, plain `ret`.
// Identity (proven): slot 2 (Init) of the RTTI-less vtable 0x012CD01C, which the entity Alloc 0x00D373D0 (`NScript::CQ_FireHeartScript::CFH_Villager::Alloc`) stores; ?Init@CFH_Villager@CQ_FireHeartScript@NScript@@EAEXXZ is in Ego_r.pdb and FableWin.pdb.
// Label: the manifest's "sub_00d374a0" is a gap-scan placeholder.
// Callees: CScriptThing::GetDataString (slot 3), GFCharStringToInt 0x0099E7F0 (Ego_r.pdb ?GFCharStringToInt@@YIJABVCCharString@@@Z), ~CCharString 0x0099EAE0, CCountedPointer<CScriptThing>::operator= 0x00704580 (the inline CScriptThing::operator=); interface slot 844 SetIsPushableByHero (by value).
// Layout: Ego_r.pdb CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}; the entity's own members keep their Ego_r offsets; parent members sit 0x14 below Ego_r (retail CScriptBase is 0x40). CFH_Villager: MyID +0x1c. Parent: STLport containers are smaller than Ego_r's Dinkumware ones (map 0x0C, vector 0x0C, vector<bool> a plain 0x0C byte vector), so ShouldVillagerSpeak is +0xec (Ego_r +0x128) and Villagers +0x110 (Ego_r +0x160).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_FIREHEART_VILLAGER_PASS33
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CQ_FireHeartScript.h"
long __fastcall GFCharStringToInt(const CCharString& text);   // 0x0099E7F0

void NScript::CQ_FireHeartScript::CFH_Villager::Init()
{
    MyID = GFCharStringToInt(Me.GetDataString());
    ParentClass.Villagers[MyID] = Me;
    ParentClass.ShouldVillagerSpeak[MyID] = false;
    Game->SetIsPushableByHero(Me, false);
}
