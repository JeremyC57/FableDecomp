// CTexture::GetNoLevels() const -- returns the Direct3D texture's mip level count
// Retail: Fable.exe 0x009F9DF0, 9 bytes: `mov eax,[ecx] ; mov ecx,[eax] ; push eax ; call [ecx+34h] ; ret`.
// Identity: catalog name; Ego_r.pdb ?GetNoLevels@CTexture@@QBEJXZ. PD3DTexture (+0x00, engine/CTexture.h) is an
// IDirect3DTexture9; vtable slot 13 (+0x34) is IDirect3DBaseTexture9::GetLevelCount (IUnknown 0-2,
// IDirect3DResource9 3-10, SetLOD 11, GetLOD 12), a __stdcall COM call.
// Leaf: ?GetNoLevels@CTexture@@QBEJXZ
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CTexture::GetNoLevels strongly out of line, so the includers that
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
// Fidelity: scaffolding, not retail: makes this object emit the shared CTexture::GetNoLevels out of line as a pick-any COMDAT (retail 0x009F9DF0 is
// that out-of-line copy). Internal to this TU; never called.
long (CTexture::* ReferenceGetNoLevels())() const
{
    return &CTexture::GetNoLevels;
}
}
