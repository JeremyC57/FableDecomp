#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFPOINTER_RESET
#include "engine/CFactionDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefString.h"
#include <stdlib.h>
#include <stdio.h>
CParentDefClassBase::~CParentDefClassBase() {}
CGameDefinitionManager::CGameDefinitionManager() {}
CGameDefinitionManager::~CGameDefinitionManager() {}
void CGameDefinitionManager::InitAndCompile() { abort(); }
CDefinitionManager::~CDefinitionManager() {}
CCharString::~CCharString() {}   // CFactionDef's vector<CCharString> members (empty here)
void CIVCountedPointeeBase::Delete() const { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::UnloadResource() { abort(); }
CResource::CResource() {}
CResource::~CResource() {}
CFailedAllocationHandler::~CFailedAllocationHandler() {}
CResourceList::~CResourceList() {}
bool CResourceList::HandleFailedAllocation(unsigned long) { abort(); }
CGameDefinitionManager& FABLE_FASTCALL CGameDefinitionManager::Get()
{
    static CGameDefinitionManager manager;
    return manager;
}

bool CDefClassBase::UnloadResource() { abort(); }
CDefString CDefClassBase::GetInstantiationName() const { abort(); }
void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CDefClassBase::AddSubDef(const CCharString&, long, long) { abort(); }
void CDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
bool CDefClassBase::IsParentDef() const { abort(); }
void CDefClassBase::PostTransfer() { abort(); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
void CDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&, const CCharString&) const { abort(); }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CDefClassBase::GetPSubDefInfoMap() { abort(); }
CDefString CParentDefClassBase::GetInstantiationName() const { abort(); }
void CParentDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long) { abort(); }
void CParentDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
bool CParentDefClassBase::IsParentDef() const { abort(); }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CParentDefClassBase::GetPSubDefInfoMap() { abort(); }

struct TestDef : CFactionDef {
    static unsigned int deleted;
    void Delete() const { ++deleted; }
    void Transfer(CPersistContext&) { abort(); }
    void Copy(const CDefClassBase*) { abort(); }
    unsigned long GetSizeofClass() { return sizeof(*this); }
};
unsigned int TestDef::deleted = 0;
static TestDef* returned;
static unsigned int lookups;
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long) const
{
    ++lookups;
    if (!returned) return CDefPointer<const CDefClassBase>();
    CDefPointer<const CDefClassBase> result;
    result.Reset(returned);
    return result;
}
int main()
{
    TestDef older, newer;
    for (unsigned int state=0;state<48;++state) {
        const long index=(long)(state%4)-1;
        returned=state&4 ? &newer : 0;
        TestDef* old=state&8 ? &older : (state&16 ? &newer : 0);
        older.IVRefCount=1;newer.IVRefCount=1;
        bool hit=index>0 && returned!=0;
        lookups=0;
        {
            CDefPointer<const CFactionDef> out;
            out.Reset(old);
            bool found=CGameDefinitionManager::Get().GetDef<CFactionDef>(index,&out);
            if(found!=hit || lookups!=(index>0?1U:0U) || out.InternalGetObject()!=(hit?returned:old)) return 1;
            if(older.GetRefCount()!=1+(out.InternalGetObject()==&older) || newer.GetRefCount()!=1+(out.InternalGetObject()==&newer))return 2;
        }
        if(older.GetRefCount()!=1||newer.GetRefCount()!=1||TestDef::deleted)return 3;
    }
    puts("006b9d90_TEST PASS 48 empty, replacement, repeated and missing definitions");
    return 0;
}
