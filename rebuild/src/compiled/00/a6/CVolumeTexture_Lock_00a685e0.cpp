// 00a685e0 CVolumeTexture::Lock
// Leaf: ?Lock@CVolumeTexture@@QAE?AVCVolumeLockedBox@@KK@Z
// Flags:
// Re-port (2026-11-19): the local C3DExtentsI model replaced by the shared engine/C3DExtentsI.h, the local CCountedPointer by engine/CCountedPointer.h.
// Re-port (audit h3c2b, 2026-11-20; widened shared-header policy): the nine local class models (CBaseClassNonCopyable, CInitBaseClass,
//   CRenderStateManager, CRenderManagerCore, CRenderManager2D, CRenderManager, CDisplayManager, CSystemManager, CVolumeTexture) are gone:
//   the manager chain is the shared engine/CSystemManager.h / CDisplayManager.h / CRenderManager.h (the define set of the landed
//   0x009FB750 CTexture::LoadFromDataStreamToPreallocatedSurface, which reaches WaitWhileResourceIsBusy the same way), read through the
//   headers' inline accessors CSystemManager::GetDisplayManager() and FableWin.pdb's CDisplayManager::GetRenderManager() (the members
//   are private there; same bytes as the earlier `PDisplayManager.Data->PRenderManager->`); CVolumeTexture is engine/CVolumeTexture.h
//   (FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST declares Lock and GetDimensions; GetDimensions' inline body is defined here over this
//   row's IDirect3DVolumeTexture9 model, as row 0x00A68910 does); the D3D base interfaces are engine/Direct3DTexture9.h's.
//   Not shared (no header exists): CVolumeLockedBox, IDirect3DVolumeTexture9 and the three D3D volume structs.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CVolumeTexture::Lock strongly out of line, so the includers that
//   emit the shared header body as a pick-any COMDAT (Codex pass 32 row 0x00A68DE0, whose header set this row now uses) gave LNK2005 in
//   the /FORCE link. The row now includes that body and makes this object emit it out of line through an anonymous-namespace
//   helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x008C7A70).
#define FABLE_RETAIL_VOLUME_LOAD_FROM_STREAM_PASS32
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE
#define FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_INIT
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTEXTURE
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
#define FABLE_RETAIL_VOLUME_SAVE_LOCK_BODY_PASS30
#define FABLE_RETAIL_VOLUME_LOCKED_BOX_CTORS_PASS30
#include "stlport/fable_containers.h"
#include "engine/CVolumeTexture.h"
#include "engine/CVolumeTextureFileInfo.h"
#include "engine/CVolumeLockedBox.h"
#include "engine/CDataInputStream.h"
#include <string.h>
#ifdef _MSC_VER
#pragma intrinsic(memcpy)
#endif
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared CVolumeTexture::Lock out of line as a pick-any COMDAT (retail 0x00A685E0 is
// that out-of-line copy). Internal to this TU; never called.
CVolumeLockedBox (CVolumeTexture::* ReferenceLock())(unsigned long, unsigned long)
{
    return &CVolumeTexture::Lock;
}
}
