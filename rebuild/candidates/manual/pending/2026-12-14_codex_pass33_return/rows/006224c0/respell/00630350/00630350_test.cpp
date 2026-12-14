#define FABLE_TEST_LINK_SUBJECT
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
static int scalarDeletes;
static void* watched;

#if defined(_MSC_VER) && !defined(FABLE_TEST_LINK_STATE_FAMILY)
void operator delete(void* p) {
    if (p == watched) ++scalarDeletes;
    free(p);
}

#endif

static void destroyThroughBase(CResource* state) { delete state; }

static bool checkState(unsigned mask) {
    using NUISystem::CUIStateDef;
    const bool heap = (mask & 1) != 0;
    union Storage { double alignment; unsigned char data[sizeof(CUIStateDef)]; } storage;
    CUIStateDef* state = heap ? new CUIStateDef() : new(storage.data) CUIStateDef();
    if(state->GetSizeofClass()!=124 || state->StateChangeType!=NUISystem::STATE_CHANGE_SIMULTANEOUS ||
       state->IVRefCount!=1 || state->ResourceList || state->PrevResource || state->NextResource || state->ResourceSize ||
       state->LastUsedFrame || !state->ChildrenNotAffected.empty() || !state->SubDefInfoMap.empty())return false;
    watched = state;
    destroyed = scalarDeletes = 0;
    if (state->GraphicIndex || state->StateChangeFlag != 7 || state->LinearChange ||
        state->Position.X || state->Position.Y || state->Zoom.X != 1 || state->Zoom.Y != 1 ||
        state->UpdateTime != -1 || state->Colour.A != 1 || state->Colour.R != 1 ||
        state->Colour.G != 1 || state->Colour.B != 1) return false;
    if (mask & 2) state->ChildrenNotAffected.push_back(17);
    if (mask & 4) {
        std::pair<unsigned long,CDefClassBase::CSubDefInfo> entry;
        entry.first = 15;
        entry.second.DefIndex = 4;
        entry.second.OriginalParentDefIndex = 8;
        state->SubDefInfoMap.push_back(entry);
    }
    if (heap) destroyThroughBase(state);
    else state->~CUIStateDef();
    watched = 0;
#ifdef _MSC_VER
    return destroyed == 1 && scalarDeletes == (heap ? 1 : 0);
#else
    return destroyed == 1;
#endif
}

static bool instantiateFixture();
int main() {
    if (!instantiateFixture())return 2;
    for (unsigned mask=0; mask<8192; ++mask)
        if (!checkState(mask)) return 1;
    puts("00630350_TEST PASS 8192 construction and ownership cases");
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

