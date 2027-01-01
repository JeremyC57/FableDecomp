// CArenaWaveDef::GetSizeofClass() -- slot 20: sizeof(CArenaWaveDef) = 0x3c
// Leaf: ?GetSizeofClass@CArenaWaveDef@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F25CA0, 6 bytes: b83c000000c3.
// Identity (naming wave 35, family def): Anniversary wave 2026-11-04 (high): vtable 0x012FB2F0 slot 20; Anniversary RTTI CArenaWaveDef (string-literal match, validated 257/258); PDB name set has the GetSizeofClass member of CArenaWaveDef; slot layout from named TLC siblings; function referenced by this vtable only; body=mov eax,imm;ret.
//   ?GetSizeofClass@CArenaWaveDef@@UAEKXZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/labels_high.tsv); PDB also: ??_ECArenaWaveDef@@UAEPAXI@Z, ??1CArenaWaveDef@@UAE@XZ.
// Was: Constant-return member: returns 0x3c. __fastcall this=ecx. (catalog stand-in _gapscan).
// Class: engine/CArenaWaveDef.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CArenaWaveDef.h"
unsigned long CArenaWaveDef::GetSizeofClass()
{
    return sizeof(CArenaWaveDef);
}
