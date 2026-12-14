#define FABLE_TEST_ITEM_RESOLVER
#define FABLE_TEST_NATIVE_WIDE_COMPARE
#define FABLE_RETAIL_STLP_STRING_THROW_INLINE
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_HIGHLIGHTED_ITEM_PASS33
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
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
#include "engine/CGameDefinitionManager.h"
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

static unsigned comparisons, comparisonsByCRC, lookup, fallback, labels;
static long lookupResult;
static unsigned indexExpected;
static unsigned kind;
static unsigned long inventoryData[(sizeof(NInventory::CTCInventoryBase)+3)/4];
static NInventory::CTCInventoryBase* inventory = reinterpret_cast<NInventory::CTCInventoryBase*>(inventoryData);
static const wchar_t* chosen;
static unsigned liveStrings;
static unsigned crcValue;
CCharString::CCharString(const char* text, long n) : PStringData(0)
{
    assert(n == -1);
    if (!strcmp(text, "CInventoryItemDef")) return;
    assert(!strcmp(text, "TXT_OBJT_EMPTY"));
    ++comparisonsByCRC;
}
unsigned long CCharString::GetCRC() const { return crcValue; }
unsigned long CBankFile::FindIndexBySymbolCRC(unsigned long crc) const
{
    assert(this == bank && crc == crcValue && comparisonsByCRC == 1);
    ++lookup;
    return lookupResult;
}
CWideString NInventory::CTCInventoryBase::GetInventoryText(long index) const
{
    assert(this == inventory && index == lookupResult && index > 0);
    ++fallback;
    return CWideString(L"empty slot");
}

CWideString::CWideString() : PStringData(0) {}
CWideString::CWideString(const CWideString& s) : PStringData(s.PStringData)
{
    if (PStringData) ++PStringData->NoRefs;
}
CWideString::CWideString(const wchar_t* s) : PStringData(new CWideStringData(s, wcslen(s))) { ++liveStrings; }
CWideString::~CWideString()
{
    if (PStringData && !--PStringData->NoRefs) {
        delete PStringData;
        --liveStrings;
    }
}
#ifndef FABLE_TEST_NATIVE_WIDE_COMPARE
namespace std {
template<> bool operator==(const basic_string<unsigned short>& s, const unsigned short* text)
{
    assert(!*text);
    ++comparisons;
    return !s.size();
}
}
#endif

#ifndef FABLE_TEST_ITEM_RESOLVER
CWideString NInventory::CItem::GetItemDescription() const
{
    assert(ItemType == indexExpected + 1);
    ++labels;
    return kind < 2 ? CWideString() : CWideString(chosen);
}
#endif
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

struct TestParent : CThingBaseDef {
    void Transfer(CPersistContext&) { abort(); }
    void Copy(const CDefClassBase*) { abort(); }
    unsigned long GetSizeofClass() { return sizeof(*this); }
    const CSubDefInfo* GetPSubDefInfo(const CCharString&) const
    {
        static CSubDefInfo info;
        info.DefIndex = 31;
        return &info;
    }
};
static TestParent* rootDef;
static CGameDefinitionManager* manager;
CDefPointer<const CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n) const
{
    assert(this==manager && indexExpected+1==n && !definitions);
    ++definitions;
    CDefPointer<const CDefClassBase> result;
    ++rootDef->IVRefCount;
    result.Object = rootDef;
    return result;
}
CDefPointer<CDefClassBase> CDefinitionManager::GetPDefFromGlobalIndex(long n)
{
    assert(this==manager && n==31 && definitions==1);
    CDefPointer<CDefClassBase> result;
    ++item->IVRefCount;
    result.Object = item;
    return result;
}
int main()
{
    unsigned long storage[(sizeof(NGameText::CDataBank)+3)/4]={0};
    bank = reinterpret_cast<NGameText::CDataBank*>(storage);
    memcpy(owner+5,&bank,sizeof bank);
    unsigned long state[56] = {0}, world[5] = {0};
    manager = reinterpret_cast<CGameDefinitionManager*>(state);
    world[4] = reinterpret_cast<unsigned long>(manager);
    owner[9] = reinterpret_cast<unsigned long>(world);
    TestParent parent;
    rootDef = &parent;
    parent.PDefManager = manager;
    CatalogDef record;
    Label label;
    item = &record;
    entry = &label;

    unsigned long categoryData[sizeof(NInventory::CCategory)/4] = {0};
    NInventory::CCategory* category = reinterpret_cast<NInventory::CCategory*>(categoryData);
    NInventory::CItem slots[4] = {
        NInventory::CItem(1,1,0,0), NInventory::CItem(2,1,0,0),
        NInventory::CItem(3,1,0,0), NInventory::CItem(4,1,0,0)
    };
    NInventory::CItem* edges[3] = {slots,slots+4,slots+4};
    memcpy(categoryData+2,edges,sizeof edges);
    memcpy(categoryData+6,&inventory,sizeof inventory);
    for (unsigned seed=0; seed<8192; ++seed) {
        indexExpected = seed%4;
        categoryData[9] = indexExpected;
        lookupResult = long(seed/16%5)-2;
        if (seed & 256) lookupResult = seed+100;
        kind = seed/4%4;
        chosen = kind == 3 ? ((seed & 128) ? L"plum" : L"peach") : L"";
        crcValue = 71*seed + 3;
        comparisons = comparisonsByCRC = lookup = fallback = labels = 0;
        assert(!liveStrings);
        slots[indexExpected].NumberOfItems = kind == 0 ? 0 : 2;
        expectedIndex = kind < 2 ? 0 : 21;
        record.ItemDescription = expectedIndex;
        priorItem = record.IVRefCount = seed%3;
        priorEntry = label.IVRefCount = (seed/11)%3;
        parent.IVRefCount = 1;
        phrase = chosen;
        definitions = texts = strings = deleted = 0;

        CWideString value = category->GetHighlightedItemText(*manager);
        bool isEmpty = kind != 3;
        bool hasFallback = isEmpty && lookupResult>0;
        assert(!wcscmp(value.GetAsCharArray(), hasFallback ? L"empty slot" : chosen));
        assert(comparisonsByCRC == unsigned(isEmpty) && lookup == comparisonsByCRC);
        assert(fallback == unsigned(hasFallback));
        assert(definitions == unsigned(kind!=0) && texts == unsigned(kind>=2) && texts == strings);
        assert(record.IVRefCount == priorItem && label.IVRefCount == priorEntry && parent.IVRefCount == 1);
        assert(deleted == unsigned((kind && !priorItem ? 1 : 0) + (kind>=2 && !priorEntry ? 2 : 0)));
    }
    assert(!liveStrings);
    puts("005bda1d_TEST PASS 8192 highlighted slots, null and allocated empty text, signed lookup and fallback routes");
    return 0;
}
