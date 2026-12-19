// CShaderDataBank::GetVertexShader(unsigned long index) const -- the bank's entry `index`: `return Shaders[index];` (CArray<CShaderBankEntry*> at +0x110)
// Leaf: ?GetVertexShader@CShaderDataBank@@QBEPAVCShaderBankEntry@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A61FA0, 14 bytes: mov eax,[ecx+110h] ; mov ecx,[esp+4] ; mov eax,[eax+ecx*4] ; ret 4
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?GetVertexShader@CShaderDataBank@@QBEPAVCShaderBankEntry@@K@Z (public const). Both PDBs place GetVertexShader directly before GetPixelShader (Ego_r 0x00BDE7E0 / 0x00BDE7F0), as retail 0x00A61FA0 / 0x00A61FB0; MAP P1; the landed caller 0x00A5D510 binds this spelling here.
//   Was the shared stand-in ?GetAbilityLevel@S@@QAEJH@Z (six byte-identical bank getters 0x00A5F090..0x00A635E0, a strong duplicate).
#define FABLE_RETAIL_CSHADERDATABANK_SHADERS
#include "engine/CShaderDataBank.h"

CShaderBankEntry* CShaderDataBank::GetVertexShader(unsigned long index) const
{
    return (*reinterpret_cast<CShaderBankEntry* const* const*>(Shaders))[index];
}
