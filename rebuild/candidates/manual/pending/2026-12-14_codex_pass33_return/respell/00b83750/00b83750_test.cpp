#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_GETBONETRANSFORMATIONS
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE_RESETOCCLUSIONINFO
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_GETANIMATIONMANAGER
#define FABLE_RETAIL_C3DMESHINFO_GETMESHSTATS
#define FABLE_RETAIL_C3DMESHINFO_LOADSTATS
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_ORIGINAL_CACHE
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SKELETALMORPH
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEANIMATEDMESH_BONESCALINGS
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DMESH2_BONES
#define FABLE_RETAIL_STLP_MAP
// C3DBone2 (Ego_r.pdb, 60 bytes; no shared header): defined before C3DMesh2.h, whose inline GetBone indexes it.
class C3DBone2 {
public:
    unsigned long GetNameCRC() const { return NameCRC; }                // Ego_r ?GetNameCRC@C3DBone2@@QBEKXZ (inline)
    unsigned long NameCRC;                                               // +0x00
    long Parent;                                                         // +0x04
    long OriginalNoChildren;                                             // +0x08
    unsigned char LocalizationMatrix[48];                                // +0x0C CMatrix3x4
};
#include "rebuild_abi.h"
#include "engine/CIVCountedPointeeBase.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/C3DAnimationBlendState.h"
#include "engine/CEngineInternalPrimitiveAnimatedMesh.h"
#include "engine/C3DMesh2.h"



static unsigned long owner[128], meshData[128], startState[16], morph[4], header[4], item[8], values[32];
static unsigned calls;
static unsigned long addr(void* p) { return reinterpret_cast<unsigned long>(p); }
void CEngineInternalPrimitiveAnimatedMesh::InitialiseBoneScalings(const C3DMesh2& mesh) const
{
    assert(static_cast<const void*>(this)==owner && static_cast<const void*>(&mesh)==meshData);
    assert(!calls && startState[6]);
    ++calls;
    item[4]=++meshData[58];
    header[1]=addr(item);
}
int main()
{
    const CEngineInternalPrimitiveAnimatedMesh* subject=reinterpret_cast<const CEngineInternalPrimitiveAnimatedMesh*>(owner);
    owner[53]=addr(header);
    item[1]=addr(header);
    item[5]=addr(values);
    item[7]=addr(values+30);
    for (unsigned i=0;i<8192;++i) {
        calls=0;
        owner[30]=(i&1)?addr(startState):0;
        startState[6]=(i&2)?addr(morph):0;
        meshData[58]=i*2654435761ul;
        const bool hit=(i&4)!=0;
        item[4]=meshData[58]+(hit?0:1);
        header[1]=hit || (i&8)?addr(item):0;
        const unsigned length=(i>>4)%11;
        item[6]=addr(values+3*length);
        const C3DVector* result=subject->GetBoneScalings(*reinterpret_cast<const C3DMesh2*>(meshData));
        const bool active=(i&3)==3;
        assert(calls==unsigned(active && !hit));
        assert(static_cast<const void*>(result)==(active?(length?values:item+5):0));
    }
    puts("00b83750_TEST PASS 8192 bone scaling lookups");
    return 0;
}
