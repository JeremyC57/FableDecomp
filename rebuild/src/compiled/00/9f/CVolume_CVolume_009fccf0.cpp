// Reconstruction of CVolume::~CVolume (retail 0x009fccf0)
// Leaf: ??1CVolume@@UAE@XZ
// Pattern: set vtable, call a member cleanup helper with arg 1, tail-call base dtor.
// Header port (HP5, 2026-11-29; RHP4-4): the local CVolume model (CBaseClass base, the Uninitialise(bool) declaration) is replaced by
//   engine/CVolume.h (FABLE_RETAIL_CVOLUME: the Ego_r layout, Uninitialise 0x00A67460 ?Uninitialise@CVolume@@QAEX_N@Z). The destructor
//   is defined out of line here, as before (no FABLE_RETAIL_CVOLUME_DTOR_BODY).
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CVolume::~CVolume strongly out of line, so the includers that
//   emit the shared header body as a pick-any COMDAT (Codex pass 32 row 0x00A68690, whose header set this row now uses) gave LNK2005 in
//   the /FORCE link. The row now includes that body and makes this object emit it out of line through an anonymous-namespace
//   helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x008C7A70).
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
// Fidelity: scaffolding, not retail: makes this object emit the shared CVolume::~CVolume out of line as a pick-any COMDAT (retail 0x009FCCF0 is
// that out-of-line copy). Internal to this TU; never called.
#pragma inline_depth(0)
void EmitCVolumeDestructor(CVolume* volume)
{
    volume->CVolume::~CVolume();
}
#pragma inline_depth()
}
