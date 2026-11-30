// CRenderManagerCore::SetVertexFormat(unsigned long)
// Leaf: ?SetVertexFormat@CRenderManagerCore@@QAEXK@Z
// NF547 (2026-11-30; NF545 screen item 1, port_onto_header R522-7, the landed NF150 form of 0x00A0AD40): was ?SetVertexFormat@CRenderManagerCore_Methods@@QAEXK@Z (a
//   row-local `CRenderManagerCore_Methods` carrier and a row-local IDirect3DDevice9 vtable); now defined on the retail branch of
//   engine/CRenderManagerCore.h (FABLE_RETAIL_CRENDERMANAGERCORE) with engine/IDirect3DDevice9.h. Ego_r.pdb / FableWin.pdb spelling.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0AA30, oracle length 23 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov edx,[esp+4] ; mov eax,[ecx+3CF0h] ; mov ecx,[eax] ; push edx ; push eax ; call [ecx+164h] ; ret 4
// engine/CRenderManagerCore.h (PDB): +0x3CF0 IDirect3DDevice9* PD3DDevice. COM vtable slot 89
// (+0x164) of IDirect3DDevice9 is SetFVF(DWORD); the interface is __stdcall so `this` is pushed.
// d3d9.h is not on the verifier include path, so the interface shape is declared locally.
#define FABLE_RETAIL_CRENDERMANAGERCORE
#include "engine/CRenderManagerCore.h"

void CRenderManagerCore::SetVertexFormat(unsigned long fvf)
{
    PD3DDevice->SetFVF(fvf);
}
