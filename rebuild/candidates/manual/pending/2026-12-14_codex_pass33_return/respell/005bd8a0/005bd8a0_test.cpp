#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FROM_RAW
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#define FABLE_RETAIL_NGAMETEXT_GETPTEXTENTRY
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_ITEM_DESCRIPTION_PASS33
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_NINVENTORY_CITEM_GETINVENTORYITEMDEF
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLOTHING_DEFS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_NULLSTRING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CThingBaseDef.h"
#include "engine/CInventoryItemDef.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"
#include "engine/NInventory_CTCInventoryBase.h"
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
CDefString CParentDefClassBase::GetInstantiationName() const { return CDefString(); }
void CParentDefClassBase::SetInstantiationName(CDefString)  {  }
void CParentDefClassBase::AddSubDef(const CCharString&, long, long)  {  }
void CParentDefClassBase::RemoveSubDef(const CCharString&)  {  }
CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&)  { return 0; }
const CDefClassBase::CSubDefInfo* CParentDefClassBase::GetPSubDefInfo(const CCharString&) const { return 0; }
bool CParentDefClassBase::IsParentDef() const { return 0; }
void CParentDefClassBase::InternalSaveBinary(CDataOutputStream&)  {  }
void CParentDefClassBase::InternalLoadBinary(CDataInputStream&)  {  }
CVectorMap<unsigned long, CDefClassBase::CSubDefInfo, CKeyPairCompareLess<unsigned long, CDefClassBase::CSubDefInfo> >* CParentDefClassBase::GetPSubDefInfoMap()  { return 0; }
CSubDefClassBase::CSubDefClassBase() {}

CParentDefClassBase::~CParentDefClassBase() {}
CCharString::CCharString() : PStringData(0) {}
CCharString::~CCharString() {}
static unsigned definitions, texts, strings, deleted;
static unsigned priorItem, priorEntry;
static long expectedIndex;
static const wchar_t* phrase;
struct CatalogDef : CInventoryItemDef {
    void Transfer(CPersistContext&) { abort(); }
    void Copy(const CDefClassBase*) { abort(); }
    unsigned long GetSizeofClass() { return sizeof(*this); }
    void Delete() const { assert(!IVRefCount); ++deleted; }
};
struct Label : NGameText::CTextEntry {
    void Delete() const { assert(!IVRefCount); deleted += 2; }
};
static CatalogDef* item;
static Label* entry;
static NGameText::CDataBank* bank;
static unsigned long owner[(sizeof(CMainGameComponent)+3)/4];
CMainGameComponent* CMainGameComponent::PMainGameComponent = reinterpret_cast<CMainGameComponent*>(owner);

CWideString::CWideString() : PStringData(0) {}
CWideString::CWideString(const CWideString& s) : PStringData(s.PStringData) {}
CWideString::CWideString(const wchar_t* s) : PStringData(reinterpret_cast<CWideStringData*>(const_cast<wchar_t*>(s))) {}
CWideString::~CWideString() {}
const wchar_t* CWideString::GetAsCharArray() const { return reinterpret_cast<const wchar_t*>(PStringData); }
CWideString CWideString::NullString;

NInventory::CItem::CItem(long id, long count, const CPerItemData* p, long price)
    : ItemType(id), NumberOfItems(count), AverageBoughtPrice(price) { assert(!p); }
#ifndef FABLE_TEST_ITEM_RESOLVER
CDefPointer<const CInventoryItemDef> NInventory::CItem::GetInventoryItemDef() const
{
    assert(!definitions && NumberOfItems);
    ++definitions;
    ++item->IVRefCount;
    CDefPointer<const CInventoryItemDef> result;
    result.Object = item;
    return result;
}
#endif
template<> CIVCountedPointer<const NGameText::CTextEntry>::CIVCountedPointer(const NGameText::CTextEntry* text)
    : Object(const_cast<NGameText::CTextEntry*>(text)) {}
CIVCountedPointer<const NGameText::CTextEntry> NGameText::CDataBank::GetPTextEntry(unsigned long index, bool load) const
{
    assert(this==bank && index==expectedIndex && load);
    assert(!texts && definitions == 1 && item->IVRefCount == priorItem);
    ++texts;
    ++entry->IVRefCount;
    return CIVCountedPointer<const NGameText::CTextEntry>(entry);
}
CWideString NGameText::CTextEntry::GetText() const
{
    assert(this == entry && texts == 1 && entry->IVRefCount == priorEntry+1);
    ++strings;
    return CWideString(phrase);
}
int main()
{
    unsigned long storage[(sizeof(NGameText::CDataBank)+3)/4] = {0};
    bank = reinterpret_cast<NGameText::CDataBank*>(storage);
    memcpy(owner+5,&bank,sizeof bank);
    CatalogDef record;
    Label label;
    item = &record;
    entry = &label;
    for (unsigned seed=0; seed!=8192; ++seed) {
        long count = seed%4;
        NInventory::CItem slot(1+seed%8,count,0,47);
        expectedIndex = long(seed/4%5)-2;
        if (seed & 256) expectedIndex = 1000+seed;
        if (seed & 512) expectedIndex = -2147483647L-1;
        record.ItemDescription = static_cast<unsigned long>(expectedIndex);
        priorItem = record.IVRefCount = seed/7%3;
        priorEntry = label.IVRefCount = seed/13%3;
        phrase = (seed&16) ? L"apple" : L"pear";
        definitions = texts = strings = deleted = 0;
        CWideString description = slot.GetItemDescription();
        bool hasText = count && expectedIndex>0;
        assert(description.GetAsCharArray() == (hasText ? phrase : 0));
        assert(definitions == unsigned(count!=0) && texts == unsigned(hasText) && strings == texts);
        assert(record.IVRefCount == priorItem && label.IVRefCount == priorEntry);
        assert(deleted == unsigned((count && !priorItem ? 1 : 0) + (hasText && !priorEntry ? 2 : 0)));
    }
    puts("005bd8a0_TEST PASS 8192 empty slots, signed text indices, lookup and counted releases");
    return 0;
}
