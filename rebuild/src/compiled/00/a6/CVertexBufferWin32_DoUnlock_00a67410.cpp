// CVolume::Unlock() const -- unlocks the Direct3D volume (IDirect3DVolume9::UnlockBox, COM slot 10, `this` pushed)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A67410, oracle length 10 bytes.
// Leaf: ?Unlock@CVolume@@QBEXXZ
// Retail bytes:  mov eax, dword ptr [ecx + 4] ; mov ecx, dword ptr [eax] ; push eax ; call dword ptr [ecx + 0x28] ; ret
// Name (NF494 R493-1, PROVEN; header port HP2, 2026-11-29): Ego_r.pdb + FableWin.pdb ?Unlock@CVolume@@QBEXXZ (extent + bracket IN;
//   1 / 1 loose caller; slot 10 is IDirect3DVolume9::UnlockBox). Was the generated stand-in ?DoUnlock@CVertexBufferWin32@@QAEXXZ.
// Model: CVolume has no shared header; this is the same local model as the landed CVolume rows 0x00A67860 / 0x00A67950 / 0x00A67A20
//   (Ego_r.pdb CVolume, 8 bytes: CBaseClass vptr +0, PD3DVolume +4), whose inline `Unlock() const` each of them emits as a pick-any
//   COMDAT. The retail function is the out-of-line copy of that inline body, so this row emits it pick-any too (GOTCHAS nf86 / nf88).
#include "rebuild_abi.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0)
struct _GUID; struct IDirect3DDevice9; struct _D3DVOLUME_DESC; struct _D3DLOCKED_BOX; struct _D3DBOX;
struct IUnknown{virtual long __stdcall QueryInterface(const _GUID&,void**)=0;virtual unsigned long __stdcall AddRef()=0;virtual unsigned long __stdcall Release()=0;};
struct IDirect3DVolume9:public IUnknown{virtual long __stdcall GetDevice(IDirect3DDevice9**)=0;virtual long __stdcall SetPrivateData(const _GUID&,const void*,unsigned long,unsigned long)=0;virtual long __stdcall GetPrivateData(const _GUID&,void*,unsigned long*)=0;virtual long __stdcall FreePrivateData(const _GUID&)=0;virtual long __stdcall GetContainer(const _GUID&,void**)=0;virtual long __stdcall GetDesc(_D3DVOLUME_DESC*)=0;virtual long __stdcall LockBox(_D3DLOCKED_BOX*,const _D3DBOX*,unsigned long)=0;virtual long __stdcall UnlockBox()=0;};
class CVolume:public CBaseClass{public:IDirect3DVolume9*PD3DVolume;virtual~CVolume();void Unlock()const{PD3DVolume->UnlockBox();}};
FABLE_STATIC_ASSERT(sizeof(CVolume)==8);
namespace {
// Fidelity: scaffolding, not retail: takes the address of the inline CVolume::Unlock so this object emits it out of line as a pick-any
// COMDAT (retail 0x00A67410 is that out-of-line copy). Internal to this TU; never called.
void (CVolume::* ReferenceUnlock())() const
{
    return &CVolume::Unlock;
}
}
