// CVolume::InitialiseFromVolumeTextureMipmap(IDirect3DVolume9* volume) -- release the current Direct3D volume (ReleaseVolume, inlined), adopt and AddRef the given one, then add the volume's memory footprint (Sizeof: 8 bytes for the object, plus the voxel bytes and one word when a volume is held) to two global memory counters
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A67770, length 96 bytes.
// Callees: IDirect3DVolume9::Release (slot 2) / AddRef (slot 1), CVolume::GetByteLength @ 0x00A674E0; the
// counters 0x013D28DC and 0x013CAAB0 (`add dword ptr [g],eax`).
// Shape: the inlined ReleaseVolume (0x00A67420: null test, Release, one zero store), the AddRef through the
// argument with no null test, then the inline Sizeof evaluated twice (the global store may alias the member):
// `mov ecx,[esi+4] ; test ecx,ecx ; mov eax,8 ; je ; call ; add eax,0Ch` = a size local initialised to
// sizeof(CVolume) with `size += GetByteLength() + 4` under the test (a ternary gives `jmp`/`mov eax,8` arms).
// The manifest's "CSurface" label is propagated; ReleaseVolume / GetByteLength around it are CVolume's.
// Header port (HP5, 2026-11-29; RHP4-4): the local IDirect3DVolume9 / CVolume models (an opaque vptr word, the inline ReleaseVolume and
//   Sizeof) are replaced by engine/CVolume.h (FABLE_RETAIL_CVOLUME, with the same two bodies under _RELEASEVOLUME_BODY / _SIZEOF_BODY).

extern unsigned long g_VolumeMemoryBytes;          // 0x013D28DC
extern unsigned long g_GraphicsMemoryBytes;        // 0x013CAAB0

#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LIFETIME
#define FABLE_RETAIL_CVOLUME_RELEASEVOLUME_BODY
#define FABLE_RETAIL_CVOLUME_SIZEOF_BODY
#include "engine/CVolume.h"

void CVolume::InitialiseFromVolumeTextureMipmap(IDirect3DVolume9* volume)
{
    ReleaseVolume();
    PD3DVolume = volume;
    PD3DVolume->AddRef();
    g_VolumeMemoryBytes += Sizeof();
    g_GraphicsMemoryBytes += Sizeof();
}
// Naming (NF494, 2026-11-29): self ?InitialiseFromPreallocatedSurface@CVolume@@QAEXPAUIDirect3DVolume9@@@Z (no PDB set) -> ?InitialiseFromVolumeTextureMipmap@CVolume@@QAEXPAUIDirect3DVolume9@@@Z (both PDB sets; extent IN lib_volume core, bracket IN GetByteLength .. Lock, both retail callers CVolume(IDirect3DVolume9*) / CVolumeTexture::GetVolumeLevel are donor callers); its inline ReleaseVolume (0x00A67420) takes the PDB access ?ReleaseVolume@CVolume@@IAEXXZ (unit of 0x00A67420).
