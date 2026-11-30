// CRenderManagerCore::DrawCurrentBuffersAsPointList(unsigned long vertexCount, unsigned long pointCount) -- realise the pending render states, then draw the bound vertex buffer from vertex 0 as a point list
// Leaf: ?DrawCurrentBuffersAsPointList@CRenderManagerCore@@QAEXJJ@Z
// NF547 (2026-11-30; NF545 screen item 1, port_onto_header R522-7, the landed NF150 form of 0x00A0AD40): was ?DrawCurrentBuffersAsPointList@CRenderManagerCore_Methods@@QAEJKK@Z (a
//   row-local `CRenderManagerCore_Methods` carrier and a row-local IDirect3DDevice9 vtable); now defined on the retail branch of
//   engine/CRenderManagerCore.h (FABLE_RETAIL_CRENDERMANAGERCORE + FABLE_RETAIL_CRENDERMANAGERCORE_DRAWCURRENTBUFFERSASPOINTLIST) with engine/IDirect3DDevice9.h. Ego_r.pdb / FableWin.pdb spelling.
//   void (long, long), as the PDB; the first argument is not read (retail `ret 8`).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0AE70, length 36 bytes (+12 int3 padding).
// Retail bytes:  push esi ; mov esi,ecx ; call RealiseRenderState ; mov ecx,[esp+0Ch] ; mov esi,[esi+3CF0h] ; mov eax,[esi] ;
//                push ecx ; push 0 ; push 1 ; push esi ; call [eax+144h] ; pop esi ; ret 8
// D3DPT_POINTLIST (1), start vertex 0, primitive count = the second argument; the first argument is not read (ret 8 keeps it).
// Callees: CRenderStateManager::RealiseRenderState @ 0x00A058C0; IDirect3DDevice9::DrawPrimitive (COM slot 81, +0x144)
// on PD3DDevice (+0x3CF0).
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_DRAWCURRENTBUFFERSASPOINTLIST
#include "engine/CRenderManagerCore.h"

void CRenderManagerCore::DrawCurrentBuffersAsPointList(long startVertex, long pointCount)
{
    RealiseRenderState();
    PD3DDevice->DrawPrimitive(1 /* D3DPT_POINTLIST */, 0, pointCount);
}
