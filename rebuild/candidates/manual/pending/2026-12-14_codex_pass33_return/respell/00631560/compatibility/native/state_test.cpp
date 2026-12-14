#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#include <string.h>
#define FABLE_TEST_LINK_SUBJECT
#ifndef FABLE_TEST_NATIVE_STATE_DEFAULT
#define FABLE_RETAIL_PASS31_CUISTATEDEF_CTOR_BODY
#endif
#define FABLE_RETAIL_UISTATE_ALIGNED_HOST_PASS31
// 00625160 NUISystem::CUIStateDef scalar deleting destructor
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
// Leaf: ??_GCUIStateDef@NUISystem@@UAEPAXI@Z
// Flags: /Gr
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
#include "engine/NUISystem_CUIStateDef.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#include "engine/CPersistContext.h"

#include <stdio.h>
#include <stdlib.h>
#include <new>

static int destroyed;



static void destroyThroughBase(CResource* state) { delete state; }

namespace std {
typedef NUISystem::CUIStateDef State;
template<> State* __fastcall __uninitialized_copy(const State*,const State*,State*,const __false_type&);
}
static bool checkState(unsigned sample) {
    using NUISystem::CUIStateDef;
    CUIStateDef source;
    source.GraphicIndex=sample*271;source.StateChangeFlag=sample%27;source.StateChangeType=static_cast<NUISystem::EStateChangeType>(sample%3);
    source.Position.X=float(int(sample)-500);source.Position.Y=-source.Position.X;source.Zoom.X=1.0f+(sample%11)*0.25f;source.Zoom.Y=-source.Zoom.X;
    source.Colour.R=float(sample%7);source.Colour.G=float(sample%13);source.Colour.B=float(sample%5);source.Colour.A=float(sample%31);
    source.UpdateTime=0.125f*sample;source.LinearChange=(sample&2)!=0;source.GlobalIndex=sample+39;
    source.Setup=sample&1;source.Template=(sample>>1)&1;source.DefaultValsApplied=(sample>>2)&1;
    long tablePosition=23+sample;memcpy(&source.InstantiationName,&tablePosition,sizeof(tablePosition));
    for(unsigned i=0;i<sample%5;++i)source.ChildrenNotAffected.push_back(sample*13+i);
    for(unsigned j=0;j<(sample>>2)%4;++j) {
        std::pair<unsigned long,CDefClassBase::CSubDefInfo> item;
        item.first=sample+j;item.second.DefIndex=j*7+3;item.second.OriginalParentDefIndex=51-j;
        source.SubDefInfoMap.push_back(item);
    }
    unsigned rawCopy[31];
    const CUIStateDef* from=&source;
    CUIStateDef* output=reinterpret_cast<CUIStateDef*>(rawCopy);
    if (std::__uninitialized_copy(from,from+1,output,std::__false_type())!=output+1) return false;
    CUIStateDef& copy=*output;

    if(copy.GraphicIndex!=source.GraphicIndex || copy.StateChangeFlag!=source.StateChangeFlag ||
       copy.StateChangeType!=source.StateChangeType || copy.Position.X!=source.Position.X || copy.Position.Y!=source.Position.Y ||
       copy.Zoom.X!=source.Zoom.X || copy.Zoom.Y!=source.Zoom.Y || copy.Colour.R!=source.Colour.R ||
       copy.Colour.G!=source.Colour.G || copy.Colour.B!=source.Colour.B || copy.Colour.A!=source.Colour.A ||
       copy.UpdateTime!=source.UpdateTime || copy.LinearChange!=source.LinearChange || copy.GlobalIndex!=source.GlobalIndex ||
       copy.Setup!=source.Setup || copy.Template!=source.Template || copy.DefaultValsApplied!=source.DefaultValsApplied ||
       memcmp(&copy.InstantiationName,&source.InstantiationName,sizeof(CDefString))!=0 ||
       copy.ChildrenNotAffected.size()!=source.ChildrenNotAffected.size() || copy.SubDefInfoMap.size()!=source.SubDefInfoMap.size())return false;
    for(unsigned i=0;i<copy.ChildrenNotAffected.size();++i) {
       unsigned before=source.ChildrenNotAffected[i];if(copy.ChildrenNotAffected[i]!=before)return false;
       ++copy.ChildrenNotAffected[i];if(source.ChildrenNotAffected[i]!=before)return false;
    }
    for(unsigned j=0;j<copy.SubDefInfoMap.size();++j) {
       if(copy.SubDefInfoMap[j].first!=source.SubDefInfoMap[j].first || copy.SubDefInfoMap[j].second.DefIndex!=source.SubDefInfoMap[j].second.DefIndex ||
          copy.SubDefInfoMap[j].second.OriginalParentDefIndex!=source.SubDefInfoMap[j].second.OriginalParentDefIndex)return false;
       unsigned before=source.SubDefInfoMap[j].second.DefIndex;++copy.SubDefInfoMap[j].second.DefIndex;
       if(source.SubDefInfoMap[j].second.DefIndex!=before)return false;
    }
    copy.~CUIStateDef();
    return true;
}

static bool instantiateFixture();
int main() {
    if (!instantiateFixture())return 2;
    for (unsigned mask=0; mask<8192; ++mask)
        if (!checkState(mask)) return 1;
    puts("006250b0_TEST PASS 8192 fieldwise copies and independent child/map storage");
    return 0;
}

inline CResource::CResource() : ResourceList(0), PrevResource(0), NextResource(0), ResourceSize(0), LastUsedFrame(0) {IVRefCount=1;}
inline CResource::~CResource() { ++destroyed; }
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

inline void NUISystem::CUIStateDef::Transfer(CPersistContext&) {}
inline void NUISystem::CUIStateDef::Copy(const CDefClassBase*) {}
inline unsigned long NUISystem::CUIStateDef::GetSizeofClass() { return sizeof(*this); }
inline void CIVCountedPointeeBase::Delete() const { delete this; }
inline CDefClassBase::CDefClassBase(const CDefClassBase& source)
    : PDefManager(source.PDefManager), GlobalIndex(source.GlobalIndex), Setup(source.Setup),
      Template(source.Template), DefaultValsApplied(source.DefaultValsApplied) {}
template std::vector<unsigned long>::vector(const std::vector<unsigned long>&);
typedef std::pair<unsigned long,CDefClassBase::CSubDefInfo> QuestSubDef;
template std::vector<QuestSubDef>::vector(const std::vector<QuestSubDef>&);
namespace std {
template<> inline void vector<NUISystem::CUIStateDef>::resize(unsigned count,const NUISystem::CUIStateDef&) {
    if (count) abort();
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
    class BaseCopyProbe : public CDefClassBase {
    public:
        explicit BaseCopyProbe(const CDefClassBase& source) : CDefClassBase(source) {}
        void Transfer(CPersistContext&) {}
        void Copy(const CDefClassBase*) {}
        unsigned long GetSizeofClass() {return sizeof(*this);}
    };
    parent.GlobalIndex=217;BaseCopyProbe base(parent);
    if(base.GlobalIndex!=217)return false;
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

