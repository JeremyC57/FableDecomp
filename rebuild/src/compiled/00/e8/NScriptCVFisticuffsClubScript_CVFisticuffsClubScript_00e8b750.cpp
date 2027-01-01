// NScript::CV_FisticuffsClubScript::~CV_FisticuffsClubScript() -- implicit quest-script destructor: destroy RegionNames[5], Village, SFighterTwo, SFighterOne and deregister Fighter2Timer / Fighter1Timer in reverse order, then ~CScriptBase
// Leaf: ??1CV_FisticuffsClubScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00E8B750, 248 bytes, thiscall, tail jump to ~CScriptBase 0x00CBD510.
// Identity (proven): the sole caller 0x00E8B733 is the scalar deleting destructor 0x00E8B730, slot 0 of the RTTI-less vtable
//   0x012EAF14; that vtable is stored only by the ctor 0x00E81F60, whose only caller is the Alloc 0x00E8B700 (`push 0C8h ;
//   call new ; ... call 0x00E81F60`), stored at 0x00CD8964 by the script-registration routine right after the level name
//   "V_FisticuffsClub" (0x012C5BC4) and the save tag "S_VFCC" (0x012F770C): NScript::CV_FisticuffsClubScript (Ego_r.pdb /
//   FableWin.pdb ??1CV_FisticuffsClubScript@NScript@@UAE@XZ). The body stores no vtable of its own: the destructor is
//   compiler-generated. Catalog label right.
// Layout: Ego_r.pdb CV_FisticuffsClubScript members, 0x14 lower in retail: RelevantRegion +0x48 (an unnamed enum in the PDB;
//   its enumerators are not in the type dump), thirteen bools +0x4C..+0x58, Fighter1Timer +0x5C, Fighter2Timer +0x60,
//   SFighterOne +0x64, SFighterTwo +0x70, HitID..FightCount +0x7C..+0x88, three bools +0x8C, AllowedHits +0x90, five
//   Completed*PunchClub bools +0x94, Village +0x9C, PlayerLost +0xA8, CheerNumber/BooNumber +0xAC/+0xB0, RegionNames[5]
//   +0xB4; retail size 0xC8 (Alloc).
// Callees: ~CCharString 0x0099EAE0, ~CScriptThing inline (vtable 0x01238C8C store, engine/CCountedPointer.h PImp release:
//   DeleteFunc, operator delete 0x00BFE9BC), CBaseClass::~CBaseClass 0x0099A2E0, CTimer::~CTimer inline (engine/CTimer.h:
//   pDSTGame 0x0143E8F8 slot 88 DeregisterTimer), ~CScriptBase 0x00CBD510.
// Option S thin row: the compiler writes this destructor in the unit of the constructor 0x00E81F60, included below; no code of its own.
#include "../src/compiled/00/e8/NScriptCVFisticuffsClubScript_CVFisticuffsClubScript_00e81f60.cpp"
