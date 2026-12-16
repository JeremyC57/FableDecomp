// CInkeyBuffer::CInkeyBuffer() -- the default constructor: base CInitBaseClass() then this class's vtable; returns this
// Leaf: ??0CInkeyBuffer@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F49B0, 18 bytes, thiscall: push esi ; mov esi,ecx ; call CInitBaseClass::CInitBaseClass 0x0099A310 ;
//   mov dword ptr [esi],offset CInkeyBuffer::`vftable' 0x0129C784 ; mov eax,esi ; pop esi ; ret.
// Identity: FableWin ??0CInkeyBuffer@@QAE@XZ (one PDB, naming/status/ONE_PDB.tsv); RTTI .?AVCInkeyBuffer@@ for the vtable 0x0129C784.
// TU: CInkeyBuffer's constructor is inline and initialises no member of its own, so VC7.1 emits ??0CInkeyBuffer@@QAE@XZ as a pick-any COMDAT,
//   beside the vtable and ??_GCInkeyBuffer@@UAEPAXI@Z, in the translation unit that constructs GInkeyBuffer: 0x01224250 (`dynamic
//   initializer for 'GInkeyBuffer'`). That unit is included below with no code of its own (the Option S thin-row pattern of 0x009F49E0,
//   NF422 ctor-owned units). Was a row-local model whose stand-in vtable (one virtual v00) failed vtgate2.
#include "../src/compiled/01/22/StaticInitialization_InitializeCUnprovenGlobal013CB2F8_01224250.cpp"
