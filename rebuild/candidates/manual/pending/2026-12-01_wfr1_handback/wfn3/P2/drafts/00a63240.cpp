// CVertexBufferWin32::DoLock(unsigned long flags, unsigned long offset, unsigned long size) -- lock `size` bytes (the whole buffer when 0) of the D3D vertex buffer after waiting for the render manager; returns the mapped pointer
// Leaf: ?DoLock@CVertexBufferWin32@@EAEPAEKKK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A63240, length 82 bytes.
// Identity: slot 1 of ??_7CVertexBufferWin32@@6B@ 0x0129BA20; Ego_r.pdb / FableWin.pdb ?DoLock@CVertexBufferWin32@@EAEPAEKKK@Z (private
//   virtual; CVertexBufferBase::Lock 0x00AC20A0 dispatches it).
// Callees: GFGetSystemManager @ 0x009A4EC0, CRenderManagerCore::WaitWhileResourceIsBusy @ 0x00A0AA70
// ((buffer, 1.0f), a `ret 8` stub), IDirect3DVertexBuffer9::Lock (slot 11, +0x2c: (offset, size, &data, flags)).
// Shape: `size` in edi replaced by Length (+8) when zero; the chain fetch and the 1.0f push as in
// Uninitialise; the Lock pushes right to left (flags = arg 1, size, the out pointer, offset = arg 2, `this`),
// with the out pointer `data` homed in the dead `size` argument slot (`lea edx,[esp+18h]`, the
// `mov [esp+24h],0` initialiser scheduled after the pushes) and returned from that slot; `ret 0Ch`.
// wfn3 (2026-12-01): the row-local CVertexBufferWin32 / CSystemManager / CDisplayManager / CRenderManagerCore models (self
//   ?DoLock@CVertexBufferWin32@@QAEPAXKKK@Z) replaced by the engine headers, with the opt-ins of the landed sibling CIndexBuffer::Lock
//   0x00AC1FB0. No header defines IDirect3DVertexBuffer9 (engine/CVertexBufferBase.h forward-declares it): d3d9.h's interface is
//   declared here on the shared IDirect3DResource9, as 0x00AC1FB0 declares IDirect3DIndexBuffer9.
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGER2D
#define FABLE_RETAIL_PASS22_CORE_COMPLETE_ORIGINAL_DECLARATION
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CTEXTURE
#include "engine/Direct3D9Types.h"
#include "engine/Direct3DSurface9.h"
struct _D3DVERTEXBUFFER_DESC;                                           // d3d9types.h (not needed complete here)
struct IDirect3DVertexBuffer9 : public IDirect3DResource9 {
    virtual long FABLE_STDCALL Lock(unsigned int OffsetToLock, unsigned int SizeToLock, void** ppbData, unsigned long Flags) = 0;   // slot 11
    virtual long FABLE_STDCALL Unlock() = 0;                                                                                      // slot 12
    virtual long FABLE_STDCALL GetDesc(_D3DVERTEXBUFFER_DESC* pDesc) = 0;                                                         // slot 13
};
#include "engine/CVertexBufferWin32.h"
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"

unsigned char* CVertexBufferWin32::DoLock(unsigned long flags, unsigned long offset, unsigned long size)
{
    if (size == 0)
        size = Length;
    CSystemManager* system = GFGetSystemManager();   // the call result in a local: evaluated before the pushes
    system->GetDisplayManager()->GetRenderManager().WaitWhileResourceIsBusy(PVertexBuffer, 1.0f);
    void* data = 0;
    PVertexBuffer->Lock(offset, size, &data, flags);
    return (unsigned char*)data;
}
