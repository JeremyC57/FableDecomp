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
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CTexture::GetPixelFormat strongly out of line, so the includers that
//   emit the shared header body as a pick-any COMDAT (Codex pass 32 row 0x009FB110, whose header set this row now uses) gave LNK2005 in
//   the /FORCE link. The row now includes that body and makes this object emit it out of line through an anonymous-namespace
//   helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x008C7A70).
//   Inferred: FableWin.pdb keeps this function in lib_texture.obj and the retail address lies in the CTexture block, so retail may have
//   defined it non-inline in lib_texture.cpp with its caller as a TU-mate; one row per TU cannot express that, and the shared header
//   carries it as an inline (Codex pass 32). Object mode revisits it.
#define FABLE_RETAIL_TEXTURE_STREAM_LOAD_PASS30
#define FABLE_RETAIL_TEXTURE_STREAM_SAVE_PASS32
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_LOCK
#define FABLE_RETAIL_CTEXTURE_LOADFROMDATASTREAM
#define FABLE_RETAIL_CTEXTURE_LEVELBYTELENGTH
#define FABLE_RETAIL_CTEXTURE_GETNOLEVELS
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_INIT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_PASS22_CORE_COMPLETE_ORIGINAL_DECLARATION
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CRENDERMANAGER2D
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DExtentsI.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CPixelFormat.h"
#include "engine/CTexture.h"
#include "engine/CDataOutputStream.h"
#include "engine/CTextureFileInfo.h"
#include "engine/Direct3DTexture9.h"
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"
#include "engine/CTextureStreamLoad.h"
#include <string.h>
#ifdef _MSC_VER
#pragma intrinsic(memcpy)
#endif
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared CTexture::GetPixelFormat out of line as a pick-any COMDAT (retail 0x009F9D80 is
// that out-of-line copy). Internal to this TU; never called.
CPixelFormat (CTexture::* ReferenceGetPixelFormat())() const
{
    return &CTexture::GetPixelFormat;
}
}
