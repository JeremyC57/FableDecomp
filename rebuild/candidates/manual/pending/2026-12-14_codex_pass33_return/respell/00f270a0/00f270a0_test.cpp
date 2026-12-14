#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_OPERATOR_ASSIGN
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_COPY
#include "engine/CHeroSoulsCreatureDef.h"
#include "engine/CDefString.h"
#include <new>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cassert>

typedef CHeroSoulsCreatureDef Element;
static int live=0;
inline void CIVCountedPointeeBase::Delete() const { std::abort(); }
inline CResource::CResource() : ResourceList(0),PrevResource(0),NextResource(0),ResourceSize(0),LastUsedFrame(0) { IVRefCount=0; }
inline CResource::~CResource() {}
inline bool CResource::UnloadResource(){std::abort();}
inline unsigned long CResource::GetUnloadableMemory()const{std::abort();}
inline bool CResource::IsResourceLoaded()const{std::abort();}
inline void CResource::OnResourceLoaded(){std::abort();}
inline bool CResource::CanAbortResourceLoad(long)const{std::abort();}
inline void CResource::OnResourceLoadAborted(){std::abort();}
inline unsigned long CResource::GetDebugMemoryInUse()const{std::abort();}
inline void CResource::ResetDebugMemoryInUse(){std::abort();}
inline bool CDefClassBase::UnloadResource(){std::abort();}
inline CDefString CDefClassBase::GetInstantiationName()const{std::abort();}
inline void CDefClassBase::SetInstantiationName(CDefString){std::abort();}
inline void CDefClassBase::AddSubDef(const CCharString&,long,long){std::abort();}
inline void CDefClassBase::RemoveSubDef(const CCharString&){std::abort();}
inline CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&){std::abort();}
inline const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&)const{std::abort();}
inline bool CDefClassBase::IsParentDef()const{std::abort();}
inline void CDefClassBase::PostTransfer(){std::abort();}
inline void CDefClassBase::InternalSaveBinary(CDataOutputStream&){std::abort();}
inline void CDefClassBase::InternalLoadBinary(CDataInputStream&){std::abort();}
inline void CDefClassBase::Validate(const CValidateDefinitionInitBase&,const CCharString&)const{std::abort();}
inline CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap(){std::abort();}


inline CCharString::CCharString():PStringData(0) {++live;}
inline CCharString::~CCharString() {--live;}
inline Element::~CHeroSoulsCreatureDef() {}
inline void Element::Transfer(CPersistContext&) {std::abort();}
inline void Element::Copy(const CDefClassBase*) {std::abort();}

inline Element::CHeroSoulsCreatureDef() : NumCreatures(0) {GlobalIndex=0;}

int main() {
    for(unsigned i=0;i<4096;++i) {
        Element sample;
        sample.NumCreatures=i*7; sample.GlobalIndex=i*13;
        sample.SetDefaultValsApplied((i&1)!=0);
        CDefClassBase* base=&sample;
        assert(base->GetSizeofClass()==52);
        assert(sample.CHeroSoulsCreatureDef::GetSizeofClass()==sizeof(Element));
        assert(sample.NumCreatures==long(i*7) && sample.GlobalIndex==i*13);
        assert(sample.AreDefaultValsApplied()==((i&1)!=0));
        assert(live==2);
    }
    assert(!live);
    printf("00f270a0_TEST PASS 4096 direct and virtual size calls\n");
    return 0;
}
