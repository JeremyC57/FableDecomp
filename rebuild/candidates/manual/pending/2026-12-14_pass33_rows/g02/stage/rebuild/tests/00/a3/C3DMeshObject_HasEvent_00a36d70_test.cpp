#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_C3DANIMATIONSTATE_ORIGINAL_CTORS_PASS23
#define FABLE_RETAIL_MESH_HAS_EVENT_PASS33
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CBASECLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DMESHOBJECT_INLINE
#define FABLE_RETAIL_C3DMESHSTATS_ISANIMATED
#define FABLE_RETAIL_C3DANIMATIONSTATE
#define FABLE_RETAIL_C3DANIMATIONSTATEBASE_VIRTUALS
#define FABLE_RETAIL_C3DANIMATIONSTATE_ACCESSORS
#define FABLE_RETAIL_C3DANIMATIONSTATEALPHA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_TYPED_DATA
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_SHAREDDATA
#define FABLE_RETAIL_C3DANIMATIONBLENDSTATE_ACCESSORS
#define FABLE_RETAIL_C3DANIMATIONMANAGER_PEEKMESHBANK
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_PEEKANIMATION
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/C3DAnimationInfo.h"
#include "engine/C3DAnimationStats.h"
#include "engine/C3DAnimationState.h"
#include "engine/C3DAnimationBlendState.h"
#include "engine/C3DAnimationManager.h"
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshObject.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

namespace {
template<class T> union Image { double aligned; unsigned char bytes[sizeof(T)]; };
Image<C3DMeshObject> mesh;
Image<C3DMeshStats> data;
Image<C3DAnimationManager> manager;
Image<C3DAnimationBlendState> blend;
Image<C3DAnimationInfo> info;
Image<C3DAnimationStats> stats;
Image<CMeshDataBank> bank;
Image<CCharString> eventName;
Image<C3DAnimationState> first;
unsigned long id;
unsigned refs;
int step,errors;
bool found;
CCPPointerInfo* counter;
void FABLE_FASTCALL release(void* p)
{
    if (step!=4 || p!=stats.bytes) ++errors;
    step=5;
}
struct TestState : C3DAnimationStateBase {
    EType GetType() const { abort(); }
    const C3DAnimationState& FindFirstAnimation() const {
        if (step++!=0) ++errors;
        return *reinterpret_cast<const C3DAnimationState*>(first.bytes);
    }
    const C3DAnimationState& FindDominantAnimation() const {abort();}
    void Validate() {abort();}
};
void store(unsigned char* dest,void* value) {memcpy(dest,&value,sizeof(value));}
}

inline void CIVCountedPointeeBase::Delete() const {delete this;}
inline const C3DAnimationInfo* CMeshDataBank::PeekAnimation(unsigned long index) const
{
    if (step++!=1 || index!=id || static_cast<const void*>(this)!=bank.bytes) ++errors;
    return reinterpret_cast<const C3DAnimationInfo*>(info.bytes);
}
CCountedPointer<const C3DAnimationStats> C3DAnimationInfo::GetAnimationStats() const
{
    if (step++!=2 || static_cast<const void*>(this)!=info.bytes) ++errors;
    CCountedPointer<const C3DAnimationStats> result;
    result.Data = reinterpret_cast<const C3DAnimationStats*>(stats.bytes);
    counter = refs ? new CCPPointerInfo(refs,release,stats.bytes) : 0;
    result.Info=counter;
    return result;
}
inline bool C3DAnimationStats::HasEvent(const CCharString& name) const
{
    if (step++!=3 || static_cast<const void*>(this)!=stats.bytes ||
        static_cast<const void*>(&name)!=eventName.bytes || (counter && counter->RefCount!=refs)) ++errors;
    return found;
}
int main()
{
    step=1;
    if (reinterpret_cast<CMeshDataBank*>(bank.bytes)->PeekAnimation(id)!=reinterpret_cast<C3DAnimationInfo*>(info.bytes)) return 2;
    step=3;
    if (reinterpret_cast<C3DAnimationStats*>(stats.bytes)->HasEvent(*reinterpret_cast<CCharString*>(eventName.bytes)) || step!=4 || errors) return 3;
    TestState sequence;
    unsigned long shared[4]={0};
    store(mesh.bytes+8,data.bytes);
    store(manager.bytes+4,bank.bytes);
    store(blend.bytes+4,shared);
    store(reinterpret_cast<unsigned char*>(shared+2),&sequence);

    for(unsigned trial=0;trial<8192;++trial) {
        bool animated=(trial&1)!=0;
        data.bytes[0x7a]=animated;
        found=(trial&2)!=0;
        refs=(trial>>2)%7;
        id=trial*2654435761UL;
        memcpy(first.bytes+8,&id,4);
        step=0;
        counter=0;
        bool result=reinterpret_cast<C3DMeshObject*>(mesh.bytes)->HasEvent(
            *reinterpret_cast<CCharString*>(eventName.bytes),
            *reinterpret_cast<C3DAnimationBlendState*>(blend.bytes),
            *reinterpret_cast<C3DAnimationManager*>(manager.bytes));
        if(errors || result!=(animated && found) || step!=(animated ? (refs==1 ? 5 : 4) : 0)) return 1;
        if(animated && refs>1) {
            if(!counter || counter->RefCount!=refs-1) return 2;
            delete counter;
        }
    }
    puts("00a36d70_TEST PASS");
    return 0;
}
