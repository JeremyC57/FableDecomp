// CScratchBuffer::CScratchBuffer() -- the default constructor: base CInitBaseClass() then this class's vtable; returns this
// Leaf: ??0CScratchBuffer@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009F4A00, 18 bytes, thiscall: push esi ; mov esi,ecx ; call CInitBaseClass::CInitBaseClass 0x0099A310 ;
//   mov dword ptr [esi],offset CScratchBuffer::`vftable' 0x0129C790 ; mov eax,esi ; pop esi ; ret.
// Identity: FableWin ??0CScratchBuffer@@QAE@XZ (one PDB, naming/status/ONE_PDB.tsv); RTTI .?AVCScratchBuffer@@ for the vtable 0x0129C790.
// TU: CScratchBuffer's constructor is inline and initialises no member of its own, so VC7.1 emits ??0CScratchBuffer@@QAE@XZ as a pick-any
//   COMDAT, beside the vtable and ??_GCScratchBuffer@@UAEPAXI@Z, in the translation unit that constructs GScratchBuffer: 0x01224270
//   (`dynamic initializer for 'GScratchBuffer'`). That unit is included below with no code of its own (the Option S thin-row pattern of
//   0x009F4A30, NF422 ctor-owned units). Was a row-local model whose stand-in vtable (one virtual v00) failed vtgate2.
#include "../src/compiled/01/22/StaticInitialization_InitializeCUnprovenGlobal013CB498_01224270.cpp"
