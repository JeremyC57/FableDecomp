// NScript::CQ_HangingTreeGoodScript::~CQ_HangingTreeGoodScript() -- implicit quest-script destructor: free GuardsHealthVector, destroy AreasSpawnedIn / RegionsWhereSpawned (strings), CurrentGuardVector / CurrentEnemyVector (script things), ReasonForFailing, CurrentLevel and the four CScriptThing handles in reverse order, then ~CScriptBase
// Leaf: ??1CQ_HangingTreeGoodScript@NScript@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D782E0, 491 bytes, thiscall, tail jump to ~CScriptBase 0x00CBD510.
// Identity (proven): the sole caller 0x00D782C3 is the scalar deleting destructor 0x00D782C0, slot 0 of the RTTI-less vtable
//   0x012D260C; that vtable is stored only by the ctor 0x00D6EF20 (landed), whose only caller is the Alloc 0x00D78290
//   (`push 0DCh ; call new ; ... call 0x00D6EF20`), stored at 0x00CD65F7 by the script-registration routine beside the save
//   tag "S_QHTG" (0x012F790C); refs/script_recovery/conversion_queue.tsv maps S_QHTG -> Q_HangingTreeGood -> Alloc 0x00D78290:
//   NScript::CQ_HangingTreeGoodScript (Ego_r.pdb / FableWin.pdb ??1CQ_HangingTreeGoodScript@NScript@@UAE@XZ). The body
//   stores no vtable of its own: compiler-generated. The catalog label "CParticleEmitter_Dtor_5" is wrong.
// Layout: Ego_r.pdb CQ_HangingTreeGoodScript at retail offsets (CScriptBase 0x14 smaller, each Dinkumware vector 4 bytes
//   larger than STLport's): Leader +0x68 .. ActiveWayPoint +0x8C, CurrentLevel +0x98, ReasonForFailing +0x9C,
//   CurrentEnemyVector +0xA0, CurrentGuardVector +0xAC, RegionsWhereSpawned +0xB8, AreasSpawnedIn +0xC4, GuardsHealthVector
//   +0xD0; retail size 0xDC (Alloc), as the landed ctor 0x00D6EF20 lays it out. Master data CQ_SunnyvaleMasterData (the
//   landed CHTG_* entity rows cast their data to it; HangingTreeBanditKilled / HangingTreeGuardKilled are its members).
// Callees: ~CScriptThing inline (vtable 0x01238C8C store, engine/CCountedPointer.h PImp release: DeleteFunc, operator delete
//   0x00BFE9BC), CBaseClass::~CBaseClass 0x0099A2E0, free 0x00BFEA14 (STLport allocator<T>::deallocate), ~CCharString
//   0x0099EAE0, ~CScriptBase 0x00CBD510; vector<CScriptThing> elements through the virtual `push 0 ; call [vt]`.
// Option S thin row: the compiler writes this destructor in the unit of the constructor 0x00D6EF20, included below; no code of its own.
#include "../src/compiled/00/d6/NScriptCQHangingTreeGoodScript_CQHangingTreeGoodScript_00d6ef20.cpp"
