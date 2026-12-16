// CGame::CGame() -- the default constructor: base CInitBaseClass() then this class's vtable; returns this
// Leaf: ??0CGame@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00413200, 18 bytes, thiscall: push esi ; mov esi,ecx ; call CInitBaseClass::CInitBaseClass 0x0099A310 ;
//   mov dword ptr [esi],offset CGame::`vftable' 0x0122E59C ; mov eax,esi ; pop esi ; ret.
// Identity: FableWin ??0CGame@@QAE@XZ (one PDB, naming/status/ONE_PDB.tsv); RTTI .?AVCGame@@ for the vtable 0x0122E59C.
// TU: CGame's constructor is inline and initialises no member of its own, so VC7.1 emits ??0CGame@@QAE@XZ as a pick-any COMDAT, beside the
//   vtable and ??_GCGame@@UAEPAXI@Z, in the translation unit that constructs GGame: 0x01219F00 (`dynamic initializer for 'GGame'`). That
//   unit is included below with no code of its own (the Option S thin-row pattern of 0x009F4A30 / 0x009F49E0, NF422 ctor-owned units).
//   Was a row-local model whose stand-in vtable (one virtual v00) failed vtgate2.
#include "../src/compiled/01/21/StaticInitialization_DynamicInitializerGGame_01219f00.cpp"
