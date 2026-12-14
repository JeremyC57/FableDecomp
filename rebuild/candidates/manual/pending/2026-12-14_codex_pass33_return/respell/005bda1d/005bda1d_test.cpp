#define FABLE_TEST_LINK_SUBJECT
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_STLP_STRING_THROW_INLINE
#define FABLE_RETAIL_CWIDESTRING_TOCHARSTRING_BODY
#define FABLE_RETAIL_CWIDESTRING_REPLACE_PASS32
#define FABLE_RETAIL_STLP_CHAR_TRAITS_LENGTH
#define FABLE_RETAIL_NINVENTORY_CITEM_TRANSFERIN
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_ITEM_DESCRIPTION_PASS33
#define FABLE_RETAIL_HIGHLIGHTED_ITEM_PASS33
#define FABLE_RETAIL_INVENTORY_ORIGINAL_ALL_ITEMS_CHAIN_PASS22
#define FABLE_RETAIL_CTCINVENTORYBASE_CONFISCATED
#define FABLE_RETAIL_CTCINVENTORYBASE_ORIGINAL_COMPLETE_METHODS_PASS22
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CWIDESTRING_TEXT_EQ
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ
#include "fable_string.h"
class CGameDefinitionManager;
#include "engine/NGameText_CDataBank.h"
#include "engine/CMainGameComponent.h"
#include "engine/NInventory_CTCInventoryBase.h"

static NGameText::CDataBank* bank;
static unsigned long owner[(sizeof(CMainGameComponent)+3)/4];
CMainGameComponent* CMainGameComponent::PMainGameComponent = reinterpret_cast<CMainGameComponent*>(owner);
CCharString::~CCharString() {}
NInventory::CItem::CItem(long id, long count, const CPerItemData* p, long price)
    : ItemType(id), NumberOfItems(count), AverageBoughtPrice(price) { assert(!p); }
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

int main()
{
    unsigned long store[(sizeof(NGameText::CDataBank)+3)/4] = {0};
    bank = reinterpret_cast<NGameText::CDataBank*>(store);
    memcpy(owner+5,&bank,sizeof bank);
    unsigned long state[56] = {0};
    const CGameDefinitionManager* manager = reinterpret_cast<const CGameDefinitionManager*>(state);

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

        CWideString value = category->GetHighlightedItemText(*manager);
        bool isEmpty = kind != 3;
        bool hasFallback = isEmpty && lookupResult>0;
        assert(!wcscmp(value.GetAsCharArray(), hasFallback ? L"empty slot" : chosen));
        assert(comparisonsByCRC == unsigned(isEmpty) && lookup == comparisonsByCRC);
        assert(fallback == unsigned(hasFallback));
        assert(labels == 1 && comparisons == unsigned(kind>=2));
    }
    assert(!liveStrings);
    puts("005bda1d_TEST PASS 8192 highlighted slots, null and allocated empty text, signed lookup and fallback routes");
    return 0;
}
