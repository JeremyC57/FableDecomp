// Flags: /Od /W3
#define FABLE_RETAIL_CENGINEGRAPHIC_CTOR
#include "engine/CEngineGraphic.h"
template<class T> class CDefPointer { public:T* Object; };
class CInventoryItemDef {};
class CTCInventoryItem {
    static bool __fastcall CacheDef(long defIndex);
public:
    static CDefPointer<const CInventoryItemDef> s_CachedItemDef;
    static bool CheckCache(long i) { return CacheDef(i); }
};
static unsigned char itemDefBytes[96];
CDefPointer<const CInventoryItemDef> CTCInventoryItem::s_CachedItemDef;
unsigned graphicRequests,graphicSeed;
inline bool __fastcall CTCInventoryItem::CacheDef(long defIndex) {
    ++graphicRequests;
    CEngineGraphic* graphic=reinterpret_cast<CEngineGraphic*>(itemDefBytes+0x25);
    graphic->BankIndex=(defIndex+graphicSeed)%3?defIndex+80:0;
    s_CachedItemDef.Object=reinterpret_cast<CInventoryItemDef*>(itemDefBytes);
    return (defIndex+graphicSeed)%3!=0;
}
extern bool testCache(long i);
bool testCache(long i) { return CTCInventoryItem::CheckCache(i); }
