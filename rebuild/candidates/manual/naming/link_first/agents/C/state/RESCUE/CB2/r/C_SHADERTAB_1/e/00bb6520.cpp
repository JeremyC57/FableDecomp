// CEngineParticleSimulationRenderData::`scalar deleting destructor'(unsigned int) -- the implicit destructor (the two Win32 vertex buffers destroyed through the vector destructor iterator, then ~CBaseClassNonCopyable), then free the object on flag bit 0
// Leaf: ??_GCEngineParticleSimulationRenderData@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BB6520, 50 bytes, thiscall, `ret 4`.
// Identity (proven): slot 0 of vtable 0x012A56BC (RTTI .?AVCEngineParticleSimulationRenderData@@ :
//   CParticleSimulationRenderData : CBaseClassNonCopyable : CBaseClass); Ego_r.pdb ??_GCEngineParticleSimulationRenderData@@UAEPAXI@Z.
//   The catalog label "vfunc_0" is a placeholder.
// Callees: `vector destructor iterator' 0x00401400 (??_I, __stdcall: array, 0x34, 2, dtor), CVertexBufferWin32::~CVertexBufferWin32
//   0x00B564C0 (stores vtable 0x0129BA20 .?AVCVertexBufferWin32@@ first; its other caller is the CEngineDynamic3DResource
//   ??_G 0x00BF3490 -- the catalog's "CEngineDynamic3DResource<...>::~" label is propagated), CBaseClassNonCopyable::~CBaseClassNonCopyable
//   0x0099A300 (protected virtual, Ego_r.pdb MAE), operator delete 0x00BFE9BC.
// Layout (Ego_r.pdb): VertexBuffers CVertexBufferWin32[2] at +4 (0x34 each), CurrentVB +0x6C (0x70 bytes).
// Shape: no user destructor (no vptr store); the vtable and this ??_G are emitted by the class's constructor, written as
//   the landed byte-exact 0x00BB63A0 (inline CVertexBufferWin32 default constructor, CurrentVB = 0).
void __cdecl operator delete(void* p);                       // 0x00BFE9BC

#define FABLE_RETAIL_CVERTEXBUFFERBASE_CTOR_FULL
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CPARTICLESIMULATIONRENDERDATA_VIRTUAL_MODEL
#define FABLE_RETAIL_CENGINEPARTICLESIMULATIONRENDERDATA_IMPLICIT_DTOR
#include "engine/CEngineParticleSimulationRenderData.h"

CEngineParticleSimulationRenderData::CEngineParticleSimulationRenderData()
    : CurrentVB(0)
{
}
