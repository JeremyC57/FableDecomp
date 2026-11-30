// CTexture::GetDimensions(unsigned long)
// Leaf: ?GetDimensions@CTexture@@QBE?AVC2DExtentsI@@K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F9DB0, oracle length 43 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov eax,[ecx] ; mov ecx,[eax] ; sub esp,20h ; lea edx,[esp] ; push edx ; mov edx,[esp+2Ch] ; push edx ; push eax ; call [ecx+44h] ; mov eax,[esp+24h] ; mov ecx,[esp+18h] ; mov edx,[esp+1Ch] ; mov [eax],ecx ; mov [eax+4],edx ; add esp,20h ; ret 8
// engine/CTexture.h (PDB): +0x00 IDirect3DTexture9* PD3DTexture. COM slot 17 (+0x44) is
// IDirect3DTexture9::GetLevelDesc(level, desc); Width/Height of the requested mip level are
// returned as extents through the hidden result pointer (first stack slot; `level` is the second).
// NF549 (2026-11-30; item 3, class move R522-7): was ?GetDimensions@CTexture_Methods@@QAE?AVC2DExtentsI@@K@Z (a row-local non-const
//   `_Methods` carrier with row-local IDirect3DTexture9 / D3DSURFACE_DESC / C2DExtentsI models); now the const member engine/CTexture.h
//   declares in its retail branch (FABLE_RETAIL_CTEXTURE), on engine/Direct3DTexture9.h (FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES, as
//   the landed 0x009F9F70) and engine/C2DExtentsI.h. Ego_r.pdb ?GetDimensions@CTexture@@QBE?AVC2DExtentsI@@K@Z.
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#include "fable_compiler.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/Direct3DTexture9.h"
#include "engine/CTexture.h"

C2DExtentsI CTexture::GetDimensions(unsigned long mipmapLevel) const
{
    _D3DSURFACE_DESC desc;
    PD3DTexture->GetLevelDesc(mipmapLevel, &desc);
    return C2DExtentsI(desc.Width, desc.Height);
}
