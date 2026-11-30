// CTexture::GetPixelFormat()
// Leaf: ?GetPixelFormat@CTexture@@QBE?AVCPixelFormat@@XZ
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009F9D80, oracle length 44 bytes.
// Grade: landed -- byte-exact (MATCH/RELOCATION_MATCH) and behaviour PASS under the Linux lane
//        (Wine + DDK 13.10.4035 cl.exe, 2026-10-13); the lander's winning pragma, if any, heads the file.
//
// Retail bytes:  mov eax,[ecx] ; mov ecx,[eax] ; sub esp,20h ; push esi ; lea edx,[esp+4] ; push edx ; push 0 ; push eax ; call [ecx+44h] ; mov eax,[esp+4] ; mov esi,[esp+28h] ; push eax ; mov ecx,esi ; call CPixelFormat::CPixelFormat(D3DFORMAT) ; mov eax,esi ; pop esi ; add esp,20h ; ret 4
// engine/CTexture.h (PDB): +0x00 IDirect3DTexture9* PD3DTexture. Asks Direct3D for the level-0
// surface description (IDirect3DTexture9::GetLevelDesc, COM slot 17) and converts its D3DFORMAT
// (the first dword of D3DSURFACE_DESC) into a CPixelFormat through the constructor at
// 0x009E3830, built directly in the caller's hidden result slot.
// NF549 (2026-11-30; item 3, class move R522-7): was ?GetPixelFormat@CTexture_Methods@@QAE?AVCPixelFormat@@XZ (a row-local non-const
//   `_Methods` carrier with row-local IDirect3DTexture9 / D3DSURFACE_DESC / CPixelFormat models); now the const member engine/CTexture.h
//   declares in its retail branch (FABLE_RETAIL_CTEXTURE + _LEVELBYTELENGTH, as the landed 0x009FB750), on engine/Direct3DTexture9.h
//   (FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES, as the landed 0x009F9F70) and engine/CPixelFormat.h (FABLE_RETAIL_CPIXELFORMAT: the
//   CPixelFormat(_D3DFORMAT) constructor calling Initialise 0x009E3830). Ego_r.pdb ?GetPixelFormat@CTexture@@QBE?AVCPixelFormat@@XZ.
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_LEVELBYTELENGTH
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#include "fable_compiler.h"
#include "engine/Win32Types.h"
#include "engine/Direct3D9Types.h"
#include "engine/Direct3DTexture9.h"
#include "engine/CPixelFormat.h"
#include "engine/CTexture.h"

CPixelFormat CTexture::GetPixelFormat() const
{
    _D3DSURFACE_DESC desc;
    PD3DTexture->GetLevelDesc(0, &desc);
    return CPixelFormat(desc.Format);
}
