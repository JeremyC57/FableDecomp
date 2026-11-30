// CRenderManagerCore::BeginRender() -- open a frame: stamp the start time, unbind the vertex format/index buffer/stream 0, roll the per-frame counters into the last-frame statistics and set the rendering flag
// Leaf: ?BeginRender@CRenderManagerCore@@QAE_NXZ
// NF547 (2026-11-30; NF545 screen item 1, port_onto_header R522-7, the landed NF150 form of 0x00A0AD40): was ?BeginRender@CRenderManagerCore_Methods@@QAE_NXZ (a
//   row-local `CRenderManagerCore_Methods` carrier and a row-local IDirect3DDevice9 vtable); now defined on the retail branch of
//   engine/CRenderManagerCore.h (FABLE_RETAIL_CRENDERMANAGERCORE) with engine/IDirect3DDevice9.h. Ego_r.pdb / FableWin.pdb spelling.
//   Was on the flat default class (now the retail branch: the same member names and offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0B480, length 146 bytes (+14 int3 padding).
// PDB: ?BeginRender@CRenderManagerCore@@QAE_NXZ (returns false when a frame is already open).
// Callees: GFGetTime @ 0x009E1BC0 (double, stored as the float LastRenderEndTime +0x3A40);
// IDirect3DDevice9::SetStreamSource (slot 100, +0x190) on PD3DDevice (+0x3CF0) with stream 0 / null / 0 / 0.
// Shape: one shared zero register (ebx) for the early test, the four stream arguments and every counter reset;
// the open-frame body is the fall-through arm, and `Rendering = true` written BEFORE the last-frame copies gives
// retail store schedule (last-frame Z first, the other two after the flag byte).
#define FABLE_RETAIL_CRENDERMANAGERCORE
#include "engine/CRenderManagerCore.h"

double __fastcall GFGetTime();     // 0x009E1BC0

bool CRenderManagerCore::BeginRender()
{
    if (Rendering == false)
    {
        LastRenderEndTime = (float)GFGetTime();
        CurrentVertexFormat = 0;
        PSelectedIndexBuffer = 0;
        PD3DDevice->SetStreamSource(0, 0, 0, 0);
        Rendering = true;
        NoLastFrameZSortedPolys = NoZSortedPolys;
        NoLastFrameNonZSortedPolys = NoNonZSortedPolys;
        NoLastFramePolys = NoPolys;
        NoZSortedPolys = 0;
        NoNonZSortedPolys = 0;
        NoPolys = 0;
        NoTrisDrawn = 0;
        NoVerticesDrawn = 0;
        NoDrawPrimCalls = 0;
        return true;
    }
    return false;
}