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
inline unsigned long Element::GetSizeofClass() {return sizeof(Element);}

struct Sample : Element {};

struct Guarded {
    unsigned long prefix;
    unsigned char storage[sizeof(Element)];
    unsigned long suffix;
};

int main() {
    CResource resource;
    { CCharString empty; assert(live==1); }
    { Sample example; assert(live==2); }
    assert(!live);
    Guarded guard;
    for(unsigned i=0;i<4096;++i) {
        unsigned char fill=static_cast<unsigned char>(i);
        memset(&guard,fill,sizeof(guard));
        unsigned long untouched=guard.prefix;
        Element* item=new (guard.storage) Element;
        assert(live==2);
        CDefClassBase* base=item;
        assert(base->GetSizeofClass()==sizeof(Element));
        assert(!item->PDefManager && !item->Setup && !item->Template && !item->DefaultValsApplied);
        assert((guard.storage[0x24]&0xf8)==(fill&0xf8));
        assert(!memcmp(guard.storage+0x20,&untouched,sizeof(untouched)));
        assert(!memcmp(guard.storage+0x30,&untouched,sizeof(untouched)));
        assert(guard.prefix==untouched && guard.suffix==untouched);
        item->CHeroSoulsCreatureDef::~CHeroSoulsCreatureDef();
        assert(!live);
        base=new Element;
        assert(live==2 && base->GetSizeofClass()==sizeof(Element));
        delete base;
        assert(!live);
    }
    printf("00f27650_TEST PASS 4096 guarded constructions and 4096 virtual deletions\n");
    return 0;
}
