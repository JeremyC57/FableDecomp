// CEnginePrimitiveManagerParticleSpriteGroup::~CEnginePrimitiveManagerParticleSpriteGroup() -- compiler-generated destructor: the index buffer and vertex buffer released, the three pixel and three vertex displacement shaders released, the three CArray<CVertexShader> point-light shader tables destroyed and freed, then the CBaseClassNonCopyable base
// Leaf: ??1CEnginePrimitiveManagerParticleSpriteGroup@@UAE@XZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Naming (naming wave 24): ~CBaseClassNonCopyable 0x0099A300 is protected virtual (Ego_r.pdb / FableWin.pdb ??1CBaseClassNonCopyable@@MAE@XZ, engine/CBaseClassNonCopyable.h).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC2280, length 361 bytes (tail `jmp` to the base destructor).
// Callees: CIndexBuffer::Uninitialise @ 0x00AC1EE0 (manifest "CVolume::ReleaseVolume", propagated), CVertexBufferWin32::
//   Uninitialise @ 0x00A63200, ~CBaseClassNonCopyable @ 0x0099A300 (vertex buffer base and the class's own root),
//   free @ 0x00BFEA14 (MSVCR71 import). Vtables: 0x0129EF2C CIndexBuffer, 0x0129B860 CMovableResource, 0x0129BA20
//   CVertexBufferWin32, 0x0129A054 CPixelShader, 0x0129B3D0 CVertexShader, 0x0129A030 CShaderBase (rtti-vtables.tsv).
// Layout: engine/CEnginePrimitiveManagerParticleSpriteGroup.h has the PDB offsets with 16-byte CArrays; retail CArrays are
//   12 bytes, so VertexShadersBillboard/Crossed/3DFaceMeSpritePointLights sit at +0x0c/+0x18/+0x24, the displacement
//   vertex shaders at +0x30/+0x38/+0x40, PixelShader/Stipple/Displacement at +0x48/+0x50/+0x58, VertexBuffer +0x60,
//   IndexBuffer +0x94 (all 4 bytes per preceding array lower). The manager is modelled locally with the member classes of the shared headers.
// Shape: the class declares no destructor (no own vtable store); members are destroyed in reverse order with their inline
//   destructors (CIndexBuffer own vtable + release + CMovableResource vtable; the vertex buffer's uninitialise + out-of-line
//   base; each shader's null-tested `dec ; jne ; call [vt]` release; each CArray's virtual element destructor loop with
//   `last` in ebx, then `free(start)` behind a null test), and the root destructor is tail-jumped.
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE
#define FABLE_RETAIL_CPIXELSHADER_DTOR_LOCAL_DATA
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXSHADER_DTOR_LOCAL_DATA
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CINDEXBUFFER
#include "fable_compiler.h"
extern "C" void __cdecl free(void* block);              // 0x00BFEA14

#include "engine/CBaseClassNonCopyable.h"
#include "engine/CShaderBase.h"
#include "engine/CPixelShader.h"
#include "engine/CVertexShader.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CMovableResource.h"
#include "engine/CIndexBuffer.h"

template <class T> FABLE_FORCEINLINE void DestroyRange(T* first, T* last)
{
    for (; first != last; ++first)
        first->~T();
}

#include "engine/CArray.h"

struct IDirect3DIndexBuffer9;

class CEnginePrimitiveManagerParticleSpriteGroup : public CBaseClassNonCopyable { public:
    unsigned char         _pad_0x04[0x8];                            // +0x04 primitive manager base words
    CArray<CVertexShader> VertexShadersBillboardSpritePointLights;   // +0x0c
    CArray<CVertexShader> VertexShadersCrossedSpritePointLights;     // +0x18
    CArray<CVertexShader> VertexShaders3DFaceMeSpritePointLights;    // +0x24
    CVertexShader         VertexShadersBillboardSpriteDisplacement;  // +0x30
    CVertexShader         VertexShadersCrossedSpriteDisplacement;    // +0x38
    CVertexShader         VertexShaders3DFaceMeSpriteDisplacement;   // +0x40
    CPixelShader          PixelShader;                               // +0x48
    CPixelShader          PixelShaderStipple;                        // +0x50
    CPixelShader          PixelShaderDisplacement;                   // +0x58
    CVertexBufferWin32    VertexBuffer;                              // +0x60
    CIndexBuffer          IndexBuffer;                               // +0x94
    unsigned char         ConstantBlock[0x280];                      // +0xa8 CEngineParticleConstantBlock[40]
};

void DestroySpriteGroup_00bc2280(CEnginePrimitiveManagerParticleSpriteGroup* group)   // emits the implicit destructor; not part of the retail body
{
    group->CEnginePrimitiveManagerParticleSpriteGroup::~CEnginePrimitiveManagerParticleSpriteGroup();
}
