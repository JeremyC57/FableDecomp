// CVertexBufferWin32::~CVertexBufferWin32() -- the out-of-line copy of the inline destructor: this class's vftable, Uninitialise(), then the base chain
//   (CVertexBufferBase's implicit destructor stores nothing) down to ~CBaseClassNonCopyable as the tail jump
// Leaf: ??1CVertexBufferWin32@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B564C0, 22 bytes, thiscall.
// Identity: the vftable stored is 0x0129BA20, RTTI .?AVCVertexBufferWin32@@ : CVertexBufferBase : CBaseClassNonCopyable : CBaseClass
//   (Ego_d ??_7CVertexBufferWin32@@6B@); Ego_r.pdb / FableWin.pdb ??1CVertexBufferWin32@@UAE@XZ, the spelling row 0x00BB6520 already binds here.
//   The catalog's "CEngineDynamic3DResource<CVertexBufferWin32,3>" label and the landed "DtorIPM_G" stand-in were made up.
// Callees: CVertexBufferWin32::Uninitialise 0x00A63200, CBaseClassNonCopyable::~CBaseClassNonCopyable 0x0099A300 (tail jump).
// wfb1 (2026-12-01): was a free stand-in typing the vftable address as a number; now the engine header's inline destructor.
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#include "engine/CVertexBufferWin32.h"

// Emission harness (not a retail function): a qualified call makes VC7.1 emit the inline destructor's COMDAT.
void DestroyCVertexBufferWin32(CVertexBufferWin32* buffer)
{
    buffer->CVertexBufferWin32::~CVertexBufferWin32();
}
