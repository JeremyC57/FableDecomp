// CCodaListener::~CCodaListener() -- the listener's destructor: own vtable, the update mask reset to "everything dirty" (0x80000000), then the CCodaObject base destructor
// Leaf: ??1CCodaListener@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D7B0, 18 bytes (+ int3 padding), thiscall, tail jump:
//   `mov [ecx],offset vtable 0x012B5A80 ; mov [ecx+48h],80000000h ; jmp 0x00C4CF40`.
// Identity: GameCODA SDK 2.10 (CODAApi.lib; no PDB) ??1CCodaListener@@UAE@XZ: the destructor of the 0x4C-byte objects CCodaContext::Create
//   0x00C3DFD0 builds as its listener array (NAME_FIXES_QUEUE land1115gb). engine/CCodaListener.h: m_ffUpdate +0x48.
// wfb1 (2026-12-01): was the free stand-in fn_00c3d7b0 on a row-local model that typed the vtable address as a number.
#include "engine/CCodaListener.h"

CCodaListener::~CCodaListener()
{
    m_ffUpdate = 0x80000000;
}
