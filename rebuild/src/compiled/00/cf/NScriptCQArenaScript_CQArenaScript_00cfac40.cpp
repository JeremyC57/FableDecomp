// NScript::CQ_ArenaScript::~CQ_ArenaScript() -- implicit quest-script destructor: destroy Whisper, deregister GlobalCrowdTimer, destroy CellsVillage, the Rounds vector of CArenaRoundDef and CrowdLoopTags[4][5] in reverse order, then ~CScriptBase
// Leaf: ??1CQ_ArenaScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CFAC40, 232 bytes, thiscall, tail jump to ~CScriptBase 0x00CBD510.
// Identity (proven): the sole caller 0x00CFAC23 is the scalar deleting destructor 0x00CFAC20, slot 0 of the RTTI-less vtable
//   0x012C7798; that vtable is stored only by the ctor 0x00CFA660, whose only caller is the Alloc 0x00CFABF0 (`push 11Ch ;
//   call new ; ... call 0x00CFA660`), stored at 0x00CD58D1 by the script-registration routine right after the quest name
//   "Q_Arena" (0x012C50A4) and the save tag "S_QA" (0x012F79BC): NScript::CQ_ArenaScript (Ego_r.pdb / FableWin.pdb
//   ??1CQ_ArenaScript@NScript@@UAE@XZ, ??_GCQ_ArenaScript@NScript@@UAEPAXI@Z). The body stores no vtable of its own: the
//   destructor is compiler-generated. Catalog label right.
// Layout: Ego_r.pdb CQ_ArenaScript members at retail offsets (CScriptBase 0x14 smaller, Rounds 12 vs 16 bytes, so members after
//   it sit 0x18 lower): CrowdLoopTags[4][5] +0x48, Rounds +0x98 (std::vector<CArenaRoundDef>), ArenaState +0xA4 .. NeedBertForSpeech
//   +0xBD, CellsVillage +0xC0, ..., GlobalCrowdTimer +0x100, FinalBattleCS +0x104, Whisper +0x108, ..., StopTimeIndex +0x118;
//   retail size 0x11C (Alloc). CArenaRoundDef / CArenaWaveDef / CArenaCreatureDef are the landed CDefClassBase models
//   (0x00F34D70, 0x00F1A8F0: no-RTTI def vtables, implicit inline dtors); the element dtor is the virtual `push 0 ; call [vt]`
//   that STLport's `__pointer->~_Tp()` gives on a polymorphic element (stride 0x38).
// Callees: ~CScriptThing inline (vtable 0x01238C8C store, engine/CCountedPointer.h PImp release: DeleteFunc, operator delete
//   0x00BFE9BC), CBaseClass::~CBaseClass 0x0099A2E0, CTimer::~CTimer inline (engine/CTimer.h: pDSTGame 0x0143E8F8
//   slot 88 DeregisterTimer), free 0x00BFEA14 (STLport allocator<T>::deallocate), ~CCharString 0x0099EAE0, ~CScriptBase 0x00CBD510.
// Option S thin row: the compiler writes this destructor in the unit of the constructor 0x00CFA660, included below; no code of its own.
#include "../src/compiled/00/cf/NScriptCQArenaScript_CQArenaScript_00cfa660.cpp"
