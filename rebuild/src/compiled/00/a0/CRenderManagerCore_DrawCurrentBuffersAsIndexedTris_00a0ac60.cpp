// CRenderManagerCore::DrawCurrentBuffersAsIndexedTris(unsigned long minVertexIndex, unsigned long vertexCount, unsigned long startIndex, unsigned long triangleCount) -- realise the pending render states, then draw the bound vertex/index buffers as an indexed triangle list
// Leaf: ?DrawCurrentBuffersAsIndexedTris@CRenderManagerCore@@QAEXKKKK@Z
// NF547 (2026-11-30; NF545 screen item 1, port_onto_header R522-7, the landed NF150 form of 0x00A0AD40): was ?DrawCurrentBuffersAsIndexedTris@CRenderManagerCore_Methods@@QAEJKKKK@Z (a
//   row-local `CRenderManagerCore_Methods` carrier and a row-local IDirect3DDevice9 vtable); now defined on the retail branch of
//   engine/CRenderManagerCore.h (FABLE_RETAIL_CRENDERMANAGERCORE) with engine/IDirect3DDevice9.h. Ego_r.pdb / FableWin.pdb spelling.
//   void, as the PDB (retail sets no return value after the call).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0AC60, length 51 bytes (+13 int3 padding).
// Retail bytes:  push esi ; mov esi,ecx ; call RealiseRenderState ; mov ecx,[esp+14h] ; mov edx,[esp+10h] ; mov esi,[esi+3CF0h] ;
//                mov eax,[esi] ; push ecx ; mov ecx,[esp+10h] ; push edx ; mov edx,[esp+10h] ; push ecx ; push edx ; push 0 ; push 4 ;
//                push esi ; call [eax+148h] ; pop esi ; ret 10h
// Callees: CRenderStateManager::RealiseRenderState @ 0x00A058C0; IDirect3DDevice9::DrawIndexedPrimitive (COM slot 82,
// +0x148) on PD3DDevice (+0x3CF0): D3DPT_TRIANGLELIST (4), base vertex index 0, then the four arguments in order.
#define FABLE_RETAIL_CRENDERMANAGERCORE
#include "engine/CRenderManagerCore.h"

void CRenderManagerCore::DrawCurrentBuffersAsIndexedTris(unsigned long minVertexIndex, unsigned long vertexCount,
                                                         unsigned long startIndex, unsigned long triangleCount)
{
    RealiseRenderState();
    PD3DDevice->DrawIndexedPrimitive(4 /* D3DPT_TRIANGLELIST */, 0, minVertexIndex, vertexCount, startIndex, triangleCount);
}
