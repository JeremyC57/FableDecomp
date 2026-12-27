// NScript::CV_TourGuideScript::CV_TourGuideScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- the tour-guide village script's ctor: script base and interface/data pair, vtable 0x012F46B8, the 18 waypoint records (three strings each), the three five-string response tables and the NextTourWaypoint handle
// Leaf: ??0CV_TourGuideScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Naming wave 16 (c673): the PDB parameter pair (CScriptDataBase*, CGameScriptInterfaceBase&) replaces the landed CGameScriptInterface& parameter; the user ~CV_TourGuideScript the landed model declared is dropped
//   (retail's 0x00EE6C50 is the implicit destructor, chunk c673);
//   name-only (both are one pushed pointer: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EE41F0, 176 bytes, `ret 8`. Its only caller is the factory 0x00EE6C00
//   (`push 178h`, CV_TourGuideScript::Alloc) registered at 0x00CD97BC under "S_VTG" / "V_TourGuide". PDB:
//   ??0CV_TourGuideScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z.
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, CCharString::CCharString() @ 0x0099E4B0 (3 x 18 + 3 x 5),
//   CBaseClass::CBaseClass @ 0x0099A2D0 (NextTourWaypoint's base; CScriptThing vtable 0x01238C8C).
// Layout: Ego_r.pdb CV_TourGuideScript (396 bytes) minus 0x14 (the retail script base): WaypointInfo[18] +0x48 (WaypointData
//   = locMarker/locTextOverheard/locTextRequested), seven bools +0x120..+0x126, RandomGuideResponse[5] +0x128,
//   RandomFollowerResponseM[5] +0x13c, RandomFollowerResponseF[5] +0x150, WaypointCounter +0x164, NextTourWaypoint +0x168,
//   two bools +0x174; retail sizeof 0x178 (`push 178h`).
// Shape: the landed quest-script ctors (CQ_HangingTreeEvilScript 0x00D68F00): the argument pair is stored by the inlined
//   `__declspec(novtable)` CLevelScriptBase<T> before the derived vtable store; arrays of classes with an inline constructor
//   and no destructor in the TU become inline counted loops (`mov ebx,12h` ... `dec ebx ; jne`); the scalars stay
//   uninitialised; CScriptThing() is CBaseClass() + its vtable + the two zeroed counted-pointer words.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CV_TourGuideScript.h"
inline CScriptThing::CScriptThing() { }

NScript::CV_TourGuideScript::CV_TourGuideScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
