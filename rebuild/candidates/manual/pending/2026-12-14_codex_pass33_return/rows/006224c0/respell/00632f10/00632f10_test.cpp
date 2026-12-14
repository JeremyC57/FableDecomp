#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_UISTATE_ALIGNED_HOST_PASS31
// Exercise the original state-vector persistence with independent stream and virtual-service fixtures.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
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
inline CResource::~CResource() { }
#ifndef FABLE_TEST_LINK_STATE_FAMILY

#endif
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
typedef NUISystem::CUIStateDef State;
static State* firstState;
static State* currentEnd;
static State* requestedEnd;
static const State* defaultState;
static unsigned shrinkCalls, growCalls;
namespace std {
template<> inline State* vector<State>::erase(State* first,State* last) {
    if(first!=requestedEnd || last!=currentEnd || first>last)abort();
    ++shrinkCalls;
    State* range[3]={firstState,first,firstState+6};memcpy(this,range,sizeof range);
    return first;
}
template<> inline void vector<State>::_M_fill_insert(State* where,unsigned count,const State& item) {
    if(where!=currentEnd || where+count!=requestedEnd || &item!=defaultState)abort();
    ++growCalls;
    State* range[3]={firstState,where+count,firstState+6};memcpy(this,range,sizeof range);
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

    state.NUISystem::CUIStateDef::Copy(0);
    state.NUISystem::CUIStateDef::Transfer(context);
    return state.NUISystem::CUIStateDef::GetSizeofClass()==124;
}


int main() {
    if(!instantiateFixture())return 1;
    State states[6], initial;
    firstState=states; requestedEnd=currentEnd=states; defaultState=&initial;
    std::vector<State> vector;
    vector._M_fill_insert(states,0,initial); // exercise no-op service boundaries at setup
    vector.erase(states,states);
    for(unsigned sample=0;sample<8192;++sample) {
        unsigned previous=(sample/7)%7, requested=sample%7;
        currentEnd=states+previous;requestedEnd=states+requested;
        State* range[3]={states,currentEnd,states+6};memcpy(&vector,range,sizeof range);
        shrinkCalls=growCalls=0;
        vector.resize(requested,initial);
        State* actualRange[3];memcpy(actualRange,&vector,sizeof actualRange);
        if(vector.begin()!=states||vector.end()!=requestedEnd||actualRange[2]!=states+6||
           shrinkCalls!=(requested<previous?1u:0u)||growCalls!=(requested>=previous?1u:0u))return 2;
    }
    memset(&vector,0,sizeof vector);
    puts("00632f10_TEST PASS 8192 UI state vector grow, shrink, equal-size and zero-size requests");
}
