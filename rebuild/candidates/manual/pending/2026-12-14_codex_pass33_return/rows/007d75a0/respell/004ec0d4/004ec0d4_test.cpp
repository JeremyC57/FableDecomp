#define FABLE_TEST_LINK_SUBJECT
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CCardDef.h"
static unsigned teardowns,frees;
static void* watched;
void __cdecl operator delete(void* address){if(address==watched)++frees;std::free(address);}
inline bool CResource::UnloadResource() { abort(); }
inline unsigned long CResource::GetUnloadableMemory() const { abort(); }
inline bool CResource::IsResourceLoaded() const { abort(); }
inline void CResource::OnResourceLoaded() { abort(); }
inline bool CResource::CanAbortResourceLoad(long) const { abort(); }
inline void CResource::OnResourceLoadAborted() { abort(); }
inline unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
inline void CResource::ResetDebugMemoryInUse() { abort(); }
inline bool CDefClassBase::UnloadResource() { abort(); }
inline CDefString CDefClassBase::GetInstantiationName() const { abort(); }
inline void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
inline void CDefClassBase::AddSubDef(const CCharString&, long, long) { abort(); }
inline void CDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
inline CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
inline const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
inline bool CDefClassBase::IsParentDef() const { abort(); }
inline void CDefClassBase::PostTransfer() { abort(); }
inline void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
inline void CDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
inline void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { abort(); }
inline CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap() { abort(); }
inline void CCardDef::Transfer(CPersistContext&) { abort(); }
inline void CCardDef::Copy(const CDefClassBase*) { abort(); }
inline unsigned long CCardDef::GetSizeofClass() { return sizeof(*this); }
inline CResource::CResource() : ResourceList(0),PrevResource(0),NextResource(0),ResourceSize(0),LastUsedFrame(0) { IVRefCount = 1; }
inline CResource::~CResource() {}
inline void CIVCountedPointeeBase::Delete() const { abort(); }
inline CDefString CParentDefClassBase::GetInstantiationName() const { abort(); }
inline void CParentDefClassBase::SetInstantiationName(CDefString) { abort(); }
inline void CParentDefClassBase::AddSubDef(const CCharString&, long, long) { abort(); }
inline void CParentDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
inline CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
inline const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
inline bool CParentDefClassBase::IsParentDef() const { abort(); }
inline void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
inline void CParentDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
inline CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CParentDefClassBase::GetPSubDefInfoMap() { abort(); }
inline CParentDefClassBase::CParentDefClassBase(const CParentDefClassBase& other):CDefClassBase(other){}
inline CDefClassBase::CDefClassBase(const CDefClassBase& other) { (void)other; }
inline CParentDefClassBase::~CParentDefClassBase(){if(this==watched)++teardowns;}
typedef void* (__fastcall* ScalarDestructor)(CCardDef*,void*,unsigned);
int main(){
    unsigned char source[sizeof(CCardDef)]={0};
    for(unsigned i=0;i<8192;++i){
        void* buffer=std::malloc(sizeof(CCardDef));if(!buffer)return 1;
        CCardDef* value=new(buffer) CCardDef(*reinterpret_cast<const CCardDef*>(source));
        watched=buffer;frees=teardowns=0;
        ScalarDestructor slot=*reinterpret_cast<ScalarDestructor**>(value)[0];
        void* result=slot(value,0,i&1);
        if(result!=buffer || teardowns!=1 || frees!=(i&1))return 2;
        watched=0;if(!(i&1))std::free(buffer);
    }
    std::puts("004ec0d4_TEST PASS 8192 native scalar deletions with both ownership flags");return 0;
}
