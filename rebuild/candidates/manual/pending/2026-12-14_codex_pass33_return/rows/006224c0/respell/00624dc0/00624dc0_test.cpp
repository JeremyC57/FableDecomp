#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_UISTATE_ALIGNED_HOST_PASS31
// Exercise the original state-vector persistence with independent stream and virtual-service fixtures.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PDCB_TYPED_MEMBERS
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_RETAIL_CUISTATEDEF_EXTERNAL_DTOR_WITH_OVERRIDES
#ifndef FABLE_TEST_LINK_STATE_FAMILY
#define FABLE_RETAIL_PASS31_CUISTATEDEF_CTOR_BODY
#endif
#include "engine/NUISystem_CUIStateDef.h"
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataInputStream.h"
#include "engine/CDataOutputStream.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CPersistContext.h"

#include <stdio.h>
#include <stdlib.h>
#include <new>

inline CResource::CResource() : ResourceList(0), PrevResource(0), NextResource(0), ResourceSize(0), LastUsedFrame(0) {IVRefCount=1;}
static unsigned resourceDeaths; static const CResource* watchedResource;
inline CResource::~CResource() { if(this==watchedResource) ++resourceDeaths; }

inline bool CResource::UnloadResource()  { return 0; }
inline unsigned long CResource::GetUnloadableMemory() const { return 0; }
inline bool CResource::IsResourceLoaded() const { return 0; }
inline void CResource::OnResourceLoaded()  {  }
inline bool CResource::CanAbortResourceLoad(long) const { return 0; }
inline void CResource::OnResourceLoadAborted()  {  }
inline unsigned long CResource::GetDebugMemoryInUse() const { return 0; }
inline void CResource::ResetDebugMemoryInUse()  {  }
inline bool CDefClassBase::UnloadResource()  { return 0; }
inline CDefString CDefClassBase::GetInstantiationName() const { return CDefString(); }
inline void CDefClassBase::SetInstantiationName(CDefString)  {  }
inline void CDefClassBase::AddSubDef(const CCharString&, long, long)  {  }
inline void CDefClassBase::RemoveSubDef(const CCharString&)  {  }
inline CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&)  { return 0; }
inline const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
inline bool CDefClassBase::IsParentDef() const { return 0; }
inline void CDefClassBase::PostTransfer()  {  }
inline void CDefClassBase::InternalSaveBinary(CDataOutputStream&)  {  }
inline void CDefClassBase::InternalLoadBinary(CDataInputStream&)  {  }
inline void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const {  }
inline CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap()  { return 0; }
inline CDefString CParentDefClassBase::GetInstantiationName() const { return CDefString(); }
inline void CParentDefClassBase::SetInstantiationName(CDefString)  {  }
inline void CParentDefClassBase::AddSubDef(const CCharString&, long, long)  {  }
inline void CParentDefClassBase::RemoveSubDef(const CCharString&)  {  }
inline CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&)  { return 0; }
inline const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
inline bool CParentDefClassBase::IsParentDef() const { return 0; }
inline void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&)  {  }
inline void CParentDefClassBase::InternalLoadBinary(CDataInputStream&)  {  }
inline CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CParentDefClassBase::GetPSubDefInfoMap()  { return 0; }

static unsigned transfers,checked,overflowCalls,resizeCalls,writeCalls;static long expectedCount;
static NUISystem::CUIStateDef* liveStates;
inline void NUISystem::CUIStateDef::Transfer(CPersistContext&) {
    if(liveStates && this!=liveStates+transfers)abort();
    ++transfers;
}
inline void NUISystem::CUIStateDef::Copy(const CDefClassBase*) {}
inline unsigned long NUISystem::CUIStateDef::GetSizeofClass() { return sizeof(*this); }
inline void CIVCountedPointeeBase::Delete() const { delete this; }
namespace std {
template<> inline void vector<NUISystem::CUIStateDef>::resize(unsigned count,const NUISystem::CUIStateDef& init) {
    if(!liveStates){if(count)abort();return;}
    if(count>3 || count!=expectedCount || init.StateChangeType!=NUISystem::STATE_CHANGE_SIMULTANEOUS || sizeof(init)!=124)abort();
    ++resizeCalls;
    NUISystem::CUIStateDef* range[3]={liveStates,liveStates+count,liveStates+3};
    memcpy(this,range,sizeof range);

}
}

static bool instantiateFixture() {
    class TestParent : public CParentDefClassBase {
    public:
        void Transfer(CPersistContext&) {}
        void Copy(const CDefClassBase*) {}
        unsigned long GetSizeofClass() {return sizeof(*this);}
    };
    TestParent parent;
    if(!parent.GetSizeofClass())return false;
    CResource resource;
    if(resource.ResourceSize!=0 || resource.IVRefCount!=1)return false;
    NUISystem::CUIStateDef state;
    CPersistContext context;
    std::vector<NUISystem::CUIStateDef> empty;
    empty.resize(0,state);
    state.NUISystem::CUIStateDef::Copy(0);
    state.NUISystem::CUIStateDef::Transfer(context);
    return state.NUISystem::CUIStateDef::GetSizeofClass()==124;
}


int main(){
    typedef NUISystem::CUIStateDef State;
    if(!instantiateFixture())return 1;
    for(unsigned sample=0;sample<8192;++sample) {
        union Backing {double alignment; unsigned char contents[sizeof(State)+16];} backing;
        memset(backing.contents,0xa5,sizeof backing.contents);
        State* state=new(backing.contents)State();
        for(unsigned i=0;i<(sample&7);++i)state->ChildrenNotAffected.push_back(i+sample);
        for(unsigned j=0;j<((sample>>4)&7);++j){
            std::pair<unsigned long,CDefClassBase::CSubDefInfo> info;
            info.first=sample+j;info.second.DefIndex=j;info.second.OriginalParentDefIndex=sample;
            state->SubDefInfoMap.push_back(info);
        }
        watchedResource=state;resourceDeaths=0;
        state->NUISystem::CUIStateDef::~CUIStateDef();
        watchedResource=0;
        if(resourceDeaths!=1)return 2;
        for(unsigned k=sizeof(State);k<sizeof backing.contents;++k)if(backing.contents[k]!=0xa5)return 3;
    }
    puts("00624dc0_TEST PASS 8192 UI state destructions with independent child and subdefinition buffers");
}
