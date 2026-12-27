// NScript::CV_TourGuideScript::~CV_TourGuideScript() -- implicit quest-script destructor: destroy NextTourWaypoint, the three CCharString[5] response arrays and WaypointInfo[18] in reverse order, then ~CScriptBase
// Leaf: ??1CV_TourGuideScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EE6C50, 215 bytes, thiscall, tail jump to ~CScriptBase 0x00CBD510.
// Identity (proven): the sole caller 0x00EE6C33 is the scalar deleting destructor 0x00EE6C30, slot 0 of the RTTI-less vtable
//   0x012F46B8; that vtable is stored only by the ctor 0x00EE41F0, whose only caller is the Alloc 0x00EE6C00 (`push 178h ;
//   call new ; ... call 0x00EE41F0`), stored at 0x00CD97BC by the script-registration routine right after the level name
//   "V_TourGuide" (0x012C57FC) and the save tag "S_VTG" (0x012F762C): NScript::CV_TourGuideScript (Ego_r.pdb / FableWin.pdb
//   ??1CV_TourGuideScript@NScript@@UAE@XZ; Ego_r.pdb ??_GCV_TourGuideScript@NScript@@UAEPAXI@Z). The body stores no vtable of its own:
//   the destructor is compiler-generated. The catalog label "CActionTalkedTo::~CActionTalkedTo" is propagated and wrong
//   (CActionTalkedTo is NTCScriptedControl::CActionTalkedTo, an RTTI class; this vtable has no COL).
// Layout: Ego_r.pdb CV_TourGuideScript members, 0x14 lower in retail (CScriptBase 0x40 vs Ego_r's Dinkumware 0x54):
//   WaypointInfo[18] +0x48 (WaypointData {CCharString locMarker, locTextOverheard, locTextRequested}, 12 bytes), seven bools
//   +0x120..+0x126, RandomGuideResponse[5] +0x128, RandomFollowerResponseM[5] +0x13C, RandomFollowerResponseF[5] +0x150,
//   WaypointCounter +0x164, NextTourWaypoint +0x168 (CScriptThing), two bools +0x174/+0x175; retail size 0x178 (Alloc).
// Callees: ~CScriptThing inline (vtable 0x01238C8C store, engine/CCountedPointer.h PImp release: DeleteFunc, operator delete
//   0x00BFE9BC), CBaseClass::~CBaseClass 0x0099A2E0, ~CCharString 0x0099EAE0, ~CScriptBase 0x00CBD510.
// Layout: engine/CLevelScriptBase.h declares `virtual ~CLevelScriptBase();` out of line; retail's is implicit (chunks 664/665),
//   so CLevelScriptBase<T> is a local copy of the header without the dtor declaration (NOTES.md "Header debt"). No
//   engine/CCharString.h exists: CCharString is the one-pointer local model the landed quest rows use.
// TU: the compiler writes this function in the file of 0x00EE41F0, which is included with no code of its own.
#include "../src/compiled/00/ee/NScriptCVTourGuideScript_CVTourGuideScript_00ee41f0.cpp"
