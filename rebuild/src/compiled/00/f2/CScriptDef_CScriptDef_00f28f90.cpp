// CScriptDef::CScriptDef() -- default constructor of the quest/script tuning definition: CResource, the inlined CDefClassBase / CParentDefClassBase defaults (no def manager, flags clear, no instantiation name, empty sub-def map), own vtable, then every class-typed member's default: CDefString -1, CCharString empty, STLport vectors empty (the hundreds of long/float tunables are left for the def loader)
// Leaf: ??0CScriptDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F28F90, 1388 bytes (int3 padded to 1392), `ret`.
// Callees: CResource::CResource 0x009FBEC0, CCharString::CCharString() 0x0099E4B0 (x15). Vtable 0x012FB5C8.
// Layout: Ego_r.pdb CScriptDef minus 4 (def bases byte packed as the landed CUIStateDef ctor 0x00630350; each STLport
//   vector is 12 bytes in retail, so later members drift a further 4 bytes per vector).
// TU: the compiler writes this function in the file of 0x00F2A250, which is included with no code of its own.
#include "../src/compiled/00/f2/CScriptDef_operator_00f2a250.cpp"
