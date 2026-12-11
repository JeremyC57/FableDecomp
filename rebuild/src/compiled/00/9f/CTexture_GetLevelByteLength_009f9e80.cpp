// CTexture::GetLevelByteLength(long level) -- size in bytes of one mip level: the level's surface description (IDirect3DTexture9::GetLevelDesc, COM slot 17) for Width/Height, the texture's pixel format (an inline GetPixelFormat on level 0) for the bits per pixel, then bits * Width * Height / 8
// Leaf: ?GetLevelByteLength@CTexture@@QBEJJ@Z
// Name fix (NF93, round 8, q11272): Ego_r.pdb 0x00B6A2C0 / FableWin.pdb 0x030DBC20 ?GetLevelByteLength@CTexture@@QBEJJ@Z (long level, long
//   result); the landed 0x00B2BD80 and 0x009FD830 bind that spelling. Was QBEKK (unsigned long), the spelling of engine/CTexture.h's
//   FABLE_RETAIL_CTEXTURE_LEVELBYTELENGTH opt-in (0x009FB750), which needs a header claim. The product stays unsigned (`/ 8` = shr).
// Naming wave 25: CPixelFormat::Initialise 0x009E3830 is ?Initialise@CPixelFormat@@QAEXW4_D3DFORMAT@@@Z (Ego_r.pdb; no constructor:
//   the body returns nothing), the format a _D3DFORMAT; a CPixelFormat built from a format is the inline constructor calling it.
// Retail: Fable.exe @ 0x009F9E80, 82 bytes (+ int3 padding).
// Callees: IDirect3DTexture9::GetLevelDesc (`call [ecx+44h]`, `this` pushed) twice, CPixelFormat::CPixelFormat(D3DFORMAT)
// @ 0x009E3830 (labelled CPixelFormat::Initialise), CPixelFormat::GetColourDepth @ 0x009E3820 (bits per pixel).
// Shape: the sibling of the landed CVolumeTexture::GetByteLength (0x00A681F0): a 0x40-byte frame holding the two
// D3DSURFACE_DESCs (the level's at +0, level 0's at +0x20), the CPixelFormat temporary built in the DEAD slot of the
// `level` argument (`lea ecx,[esp+4Ch]`), `imul` by Height then Width (the source multiplies Width * Height), `shr 3`.
// Layout: PDB CTexture (PD3DTexture +0, the ByteLength/AllocationSource bitfield word +4); engine/CTexture.h flattens
// the bitfields into byte arrays, so the class is modelled locally with the PDB names.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CTexture::GetLevelByteLength strongly out of line, so the includers that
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
// Fidelity: scaffolding, not retail: makes this object emit the shared CTexture::GetLevelByteLength out of line as a pick-any COMDAT (retail 0x009F9E80 is
// that out-of-line copy). Internal to this TU; never called.
long (CTexture::* ReferenceGetLevelByteLength())(long) const
{
    return &CTexture::GetLevelByteLength;
}
}
