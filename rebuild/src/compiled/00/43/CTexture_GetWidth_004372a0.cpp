// CTexture::GetWidth(unsigned long) const -- the width of a mip level, from GetDimensions
// Leaf: ?GetWidth@CTexture@@QBEKK@Z
// Retail: Fable.exe @ 0x004372A0, 26 bytes, `ret 4`. Catalog label CSubtitleRenderer::GetTextWidthFromText is wrong: the body is
// CTexture::GetDimensions(level) (0x009F9DB0, ?GetDimensions@CTexture@@QBE?AVC2DExtentsI@@K@Z, C2DExtentsI returned through a
// hidden pointer to an 8-byte local) and returns its X (+0x00). Ego_r.pdb ?GetWidth@CTexture@@QBEKK@Z. Callers are in
// CEnginePrimitiveManager2DSprites::RenderClockPrim (0x00BAFA00), with ecx = the texture.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CTexture::GetWidth strongly out of line, so the includers that
//   emit the shared header body as a pick-any COMDAT (Codex pass 32 row 0x00A68690, whose header set this row now uses) gave LNK2005 in
//   the /FORCE link. The row now includes that body and makes this object emit it out of line through an anonymous-namespace
//   helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x008C7A70).
//   Leaf: was the bare `GetWidth@CTexture`; now the mangled FableWin PDB spelling, which the object emits (strict leaf gate).
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_GETALLOCATIONSIZE
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_INIT
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_LOCK
#define FABLE_RETAIL_CTEXTURE_SWIZZLE_RECT
#define FABLE_RETAIL_CTEXTURE_EXTENTS_INLINE
#define FABLE_RETAIL_CTEXTURE_SIZED
#define FABLE_RETAIL_CTEXTURE_LEVELS
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LIFETIME
#define FABLE_RETAIL_CVOLUME_CTORS
#define FABLE_RETAIL_CVOLUME_HP7_DECLS
#define FABLE_RETAIL_CVOLUME_DTOR_BODY
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE
#define FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE_SLICES
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_GFGETNEXTPOWEROFTWO_FORCEINLINE
#define FABLE_RETAIL_GFGETTOPBIT_FORCEINLINE
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CVOLUMETEXTURE_CREATE_BODY
#define FABLE_RETAIL_CVOLUMETEXTURE_SLICE_BODIES
#include "fable_assert.h"
#include "engine/Direct3D9Types.h"
#include "engine/C2DExtentsI.h"
#include "engine/C3DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CTexture.h"
#include "engine/CVolume.h"
#include "engine/CVolumeTexture.h"
#include <string.h>
#pragma intrinsic(memcpy)
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared CTexture::GetWidth out of line as a pick-any COMDAT (retail 0x004372A0 is
// that out-of-line copy). Internal to this TU; never called.
unsigned long (CTexture::* ReferenceGetWidth())(unsigned long) const
{
    return &CTexture::GetWidth;
}
}
