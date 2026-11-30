// CRenderManagerCore::DrawCurrentBuffersAsTriFan(unsigned long vertexCount, unsigned long triangleCount) -- realise the pending render states, then draw the bound vertex buffer from vertex 0 as a triangle fan
// Leaf: ?DrawCurrentBuffersAsTriFan@CRenderManagerCore@@QAEXJJ@Z
// NF547 (2026-11-30; NF545 screen item 1, port_onto_header R522-7, the landed NF150 form of 0x00A0AD40): was ?DrawCurrentBuffersAsTriFan@CRenderManagerCore_Methods@@QAEJKK@Z (a
//   row-local `CRenderManagerCore_Methods` carrier and a row-local IDirect3DDevice9 vtable); now defined on the retail branch of
//   engine/CRenderManagerCore.h (FABLE_RETAIL_CRENDERMANAGERCORE + FABLE_RETAIL_CRENDERMANAGERCORE_DRAWASTRIFAN) with engine/IDirect3DDevice9.h. Ego_r.pdb / FableWin.pdb spelling.
//   void (long, long), as the PDB; the first argument is not read (retail `ret 8`).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0AE40, length 36 bytes (+12 int3 padding).
// Retail bytes:  push esi ; mov esi,ecx ; call RealiseRenderState ; mov ecx,[esp+0Ch] ; mov esi,[esi+3CF0h] ; mov eax,[esi] ;
//                push ecx ; push 0 ; push 6 ; push esi ; call [eax+144h] ; pop esi ; ret 8
// Manifest label "DrawCurrentBuffersAsPointList" is propagated from its twin at 0x00A0AE70 (which draws D3DPT_POINTLIST, 1);
// this body draws D3DPT_TRIANGLEFAN (6), so it is named for what it does. The first argument is not read (ret 8 keeps it).
// Callees: CRenderStateManager::RealiseRenderState @ 0x00A058C0; IDirect3DDevice9::DrawPrimitive (COM slot 81, +0x144)
// on PD3DDevice (+0x3CF0), start vertex 0, primitive count = the second argument.
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_DRAWASTRIFAN
#include "engine/CRenderManagerCore.h"

void CRenderManagerCore::DrawCurrentBuffersAsTriFan(long startVertex, long triangleCount)
{
    RealiseRenderState();
    PD3DDevice->DrawPrimitive(6 /* D3DPT_TRIANGLEFAN */, 0, triangleCount);
}
