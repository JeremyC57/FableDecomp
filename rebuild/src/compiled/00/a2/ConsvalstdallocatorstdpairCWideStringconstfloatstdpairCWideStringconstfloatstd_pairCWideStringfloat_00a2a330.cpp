// std::_Construct(CMeshDataBank::CLipSyncEntry* p, const CMeshDataBank::CLipSyncEntry& value) -- copy-construct one element in place (STLport stl/_construct.h)
// Leaf: ??$_Construct@VCLipSyncEntry@CMeshDataBank@@V12@@std@@YIXPAVCLipSyncEntry@CMeshDataBank@@ABV12@@Z
// Retail: Fable.exe @ 0x00A2A330, __fastcall (p in ecx, value in edx), nothing for a null p.
// Name: FableWin.pdb has std::_Construct of this class in lib_mesh_data_bank.obj (0x03161930). Ego_r.pdb: 8 bytes, PhonemeName +0, AnimationIndex +4. The rows around it are of the same file (C3DMeshInfo, C3DAnimationInfo, the map of CArray<CLipSyncEntry>).
// Copies the phoneme name, then the animation index. Callee: CCharString::CCharString(const CCharString&) @ 0x0099EC30.
// Form: explicit instantiation of the shared STLport header on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
#define FABLE_RETAIL_CARRAY_PUSHBACK_VALUE_DECL_PASS27
#define FABLE_RETAIL_CARRAY_AT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETMINMAX
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_ORIGINAL_READ_SCOPE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
#include "engine/C3DAnimationInfo.h"
template void __fastcall std::_Construct(CMeshDataBank::CLipSyncEntry*, const CMeshDataBank::CLipSyncEntry&);
