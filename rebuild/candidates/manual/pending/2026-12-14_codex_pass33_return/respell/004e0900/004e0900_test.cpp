#define FABLE_TEST_LINK_SUBJECT
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_CHEROSUITDEF_COPY
#define FABLE_RETAIL_CHEROSUITDEF_DEF_OVERRIDES
#define FABLE_RETAIL_STLP_MAP
#ifdef FABLE_TEST_REAL_POINTERS
#define FABLE_RETAIL_STLP_FLASH_MAP_CTOR_DECL_PASS30
#endif
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CHeroSuitDef.h"

static unsigned created, released;
CResource::CResource()
    : ResourceList(0), PrevResource(0), NextResource(0), ResourceSize(0), LastUsedFrame(0)
{
    ++created;
}
CResource::~CResource() { ++released; }
void CIVCountedPointeeBase::Delete() const { abort(); }
bool CResource::UnloadResource() { abort(); }
unsigned long CResource::GetUnloadableMemory() const { abort(); }
bool CResource::IsResourceLoaded() const { abort(); }
void CResource::OnResourceLoaded() { abort(); }
bool CResource::CanAbortResourceLoad(long) const { abort(); }
void CResource::OnResourceLoadAborted() { abort(); }
unsigned long CResource::GetDebugMemoryInUse() const { abort(); }
void CResource::ResetDebugMemoryInUse() { abort(); }
bool CDefClassBase::UnloadResource() { abort(); }
CDefString CDefClassBase::GetInstantiationName() const { abort(); }
void CDefClassBase::SetInstantiationName(CDefString) { abort(); }
void CDefClassBase::AddSubDef(const CCharString&,long,long) { abort(); }
void CDefClassBase::RemoveSubDef(const CCharString&) { abort(); }
CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) { abort(); }
const CDefClassBase::CSubDefInfo* CDefClassBase::GetPSubDefInfo(const CCharString&) const { abort(); }
bool CDefClassBase::IsParentDef() const { return false; }
void CDefClassBase::PostTransfer() { abort(); }
void CDefClassBase::InternalSaveBinary(CDataOutputStream&) { abort(); }
void CDefClassBase::InternalLoadBinary(CDataInputStream&) { abort(); }
void CDefClassBase::Validate(const CValidateDefinitionInitBase&,const CCharString&) const { abort(); }
CVectorMap<unsigned long,CDefClassBase::CSubDefInfo,CKeyPairCompareLess<unsigned long,CDefClassBase::CSubDefInfo> >*
CDefClassBase::GetPSubDefInfoMap() { abort(); }
void CHeroSuitDef::Transfer(CPersistContext&) { abort(); }
void CHeroSuitDef::Copy(const CDefClassBase*) { abort(); }
unsigned long CHeroSuitDef::GetSizeofClass() { return sizeof(CHeroSuitDef); }
#ifndef FABLE_TEST_REAL_POINTERS
CSubDefClassBase::CSubDefClassBase() {}
#endif
int main(){
#ifndef FABLE_TEST_REAL_POINTERS
    {std::map<EClothingSuitPart,long> m;assert(!m.size());}
#endif
    for(unsigned trial=0;trial<4096;++trial){
        union { double align; unsigned char bytes[56]; } memory;
        memset(memory.bytes,0xf1,sizeof(memory));
        CHeroSuitDef* suit=(trial&1)?new CHeroSuitDef:new(memory.bytes) CHeroSuitDef;
        CDefClassBase* def=suit;
        assert(def->GetSizeofClass()==52 && !def->IsParentDef());
        assert(created==trial+1 && released==trial);
        assert(!suit->SuitParts.size());
        std::_Rb_tree_node_base* head=0;
        memcpy(&head,&suit->SuitParts,4);
        assert(head && !head->_M_parent && head->_M_left==head && head->_M_right==head);
        if(trial&1) delete def;
        else def->~CDefClassBase();
        assert(created==released);
        for(int j=52;j<56;++j)assert(memory.bytes[j]==0xf1);
    }
    puts("004e0900_TEST PASS 4096 suit definition lifetimes");
    return 0;
}
