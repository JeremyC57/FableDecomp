// CGameScriptThing::~CGameScriptThing() -- implicit script-thing handle destructor: destroy DataString, Name and PThing, store the CScriptThing vtable (inline ~CScriptThing: release PImp), then ~CBaseClass
// Leaf: ??1CGameScriptThing@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D4740, int3 padding before and after, thiscall, tail `jmp ~CBaseClass` 0x0099A2E0.
// Identity (proven, two sources): (1) its sole caller is the scalar deleting destructor 0x008D4720, slot 0 of vtable 0x012852CC
//   (RTTI .?AVCGameScriptThing@@ : CScriptThing : CBaseClass), and it stores the CScriptThing vtable 0x01238C8C before the tail;
//   (2) Ego_r.pdb 0x0090B420 / FableWin.pdb 0x02AFE830 ??1CGameScriptThing@@UAE@XZ. No 0x012852CC store: compiler-generated.
// Callees: ??1CCharString@@QAE@XZ 0x0099EAE0 (DataString +0x24, Name +0x20), ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10 (PThing
//   +0x0C), operator delete 0x00BFE9BC (PImp), ??1CBaseClass@@UAE@XZ 0x0099A2E0 (tail).
// Shape: members in reverse order (Pos / HomePos / AngleXY / World trivial), then CScriptThing's empty inline destructor and its
//   by-value CCountedPointer PImp (engine/CCountedPointer.h: DeleteFunc, operator delete 0x00BFE9BC).
// Unit (account C, 2026-12-26): the file of the constructor 0x008CFF60 holds both constructors and emits this function (no code of its own here).
#include "../src/compiled/00/8c/CGameScriptThing_CGameScriptThing_008cff60.cpp"
