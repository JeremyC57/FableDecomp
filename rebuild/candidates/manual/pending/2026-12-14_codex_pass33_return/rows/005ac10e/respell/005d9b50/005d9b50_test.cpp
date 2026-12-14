#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
class CInventoryItemDef { public: unsigned char prefix[0x5d];bool IsBuyable; };
template<class T>class CDefPointer { public:T* p; };
class CTCInventoryItem {
    static CDefPointer<const CInventoryItemDef> MostRecentInventoryItemDef;
    static bool __fastcall CacheDef(long);
public: static bool __fastcall IsBuyable(long);static void prepare(CInventoryItemDef* item) { MostRecentInventoryItemDef.p=item; } static void forceFixture(long n) { CacheDef(n); }
};
CDefPointer<const CInventoryItemDef> CTCInventoryItem::MostRecentInventoryItemDef;
static long expected;static bool present;static unsigned calls;
inline bool __fastcall CTCInventoryItem::CacheDef(long n) { assert(n==expected);++calls;return present; }
int main() {
    CInventoryItemDef item;
    for(unsigned n=0;n<8192;++n){expected=long((n*719)%19001)-300;present=(n&2)!=0;item.IsBuyable=(n&1)!=0;
        CTCInventoryItem::prepare(present?&item:0);unsigned before=calls;
        assert(CTCInventoryItem::IsBuyable(expected)==(present&&item.IsBuyable));assert(calls==before+1);}
    CTCInventoryItem::forceFixture(expected);
    puts("005d9b50_TEST PASS 8192 definition-cache availability and buyability cases");
}
