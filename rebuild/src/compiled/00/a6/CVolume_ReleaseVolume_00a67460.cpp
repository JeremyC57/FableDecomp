// CVolume::Uninitialise(bool)  0x00a67460
// void CVolume::Uninitialise(bool) (thiscall, one unused 4-byte stack argument)
//
// Disasm:
//   push esi; mov esi,ecx                     ; this -> esi
//   mov eax,[esi+4]; test eax,eax; je done
//   mov ecx,[eax]                             ; ecx = obj->vptr (table at obj+0)
//   push eax; call [ecx+8]                    ; table[2](obj), callee pops arg (__stdcall)
//   mov [esi+4],0
// done: pop esi; ret 4                         ; pops one 4-byte stack param
//
// Header port (HP5, 2026-11-29; RHP4-4): the local IVTable / IRefObject / CVolume models are replaced by engine/CVolume.h
//   (FABLE_RETAIL_CVOLUME: PD3DVolume +4, IDirect3DVolume9 : IUnknown, Release = slot 2).

#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LIFETIME
#include "engine/CVolume.h"

void CVolume::Uninitialise(bool)
{
    IDirect3DVolume9* p = PD3DVolume;
    if (p != 0)
    {
        p->Release();
        PD3DVolume = 0;
    }
}
// Naming (NF493, 2026-11-29): self ?ReleaseVolume@CVolume@@QAEXH@Z -> ?Uninitialise@CVolume@@QAEX_N@Z (both PDB sets; NF492: trusted callers CVolumeTexture::CalcByteLength / CopyFromVolumeTexture are its donor callers; the unused stack argument is the PDB bool, R489-3 integer -> bool).
