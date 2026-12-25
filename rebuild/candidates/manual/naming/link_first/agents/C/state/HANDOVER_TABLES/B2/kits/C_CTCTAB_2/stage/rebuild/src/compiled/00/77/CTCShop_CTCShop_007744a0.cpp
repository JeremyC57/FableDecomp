// CTCShop::CTCShop(CThing* thing) -- CTCBase(thing), the shop vtable, stock state 1, an empty shopkeeper pointer, shopper and goods-place lists and stock map; then the stock map is filled from the thing's shop def (every stock item copied, its quantity raised to at least the maximum stock) and the last-checked day set 30 days back
// Leaf: ??0CTCShop@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCShop@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007744A0, 361 bytes (`ret 4`).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800; CBaseIntelligentPointer() 0x00A01B10 (then the
//          CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8); malloc 0x00BFEA0E (the 0x30-byte map header node);
//          CTCBase::GetDefinitionManager() const 0x006869D0; CDefinitionManager::GetDef<CThingBaseDef> 0x0042AF3C and
//          CDefClassBase::GetSubDef<CShopDef> 0x005130A0 (pushes "CShopDef"); CShopDef::Test() const 0x007773A0
//          (FableWin.pdb; the catalog name; a walk of the def's maps with its checks compiled out); map<long, CShopItem>::operator[](const long&) 0x00778280;
//          CTCBase::GetWorld 0x00686A70; the defs' slot 1 on release.
// Layout (retail CTCShop, Ego_r.pdb with 12-byte containers): vtable 0x0126A94C; StockState +0x0c, PShopKeeper +0x10,
//          Shoppers +0x18, ShopKeeperAvailable +0x24 (left unset), GoodsPlaces +0x28, Stock +0x34 (STLport tree: header,
//          node count, key compare), SpecialItem +0x40, DaysSinceSpecialItemPlaced +0x44, DayLastChecked +0x48,
//          GoldDonated +0x4c, StallLike +0x50, Alarm +0x54; CThing DefIndex word +0x8c; CShopDef DefaultStock +0x40
//          (STLport vector of 0x48-byte CShopItemDef: Type +0x28, CShopItem +0x2c); CShopItem Quantity +0x00, MaxStock +0x08; the world's game
//          time manager +0x1c, day +0x14.
// Shape: both defs are null-tested CDefPointer locals with GetDef/GetSubDef stand-ins (landed GetName idiom), the shop def
//        out pointer in the dead `thing` argument slot; the stock copy is a 28-byte struct assignment (`rep movsd`) and the
//        quantity is STLport `max` (`a < b ? b : a` over references).
extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E

template <class T> inline const T& Max(const T& a, const T& b) { return a < b ? b : a; }

#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32   // ??_G of CIntelligentPointer<CThingCreatureBase> 0x004D6915 is size code
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CSHOPITEMDEF
#define FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CShopItem.h"
#include "engine/CDefPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CThingBaseDef.h"
#include "engine/CShopItemDef.h"
#include "engine/CShopDef.h"

// GetDef<CThingBaseDef> 0x0042AF3C: the shared template's text (engine/CDefinitionManager.h) as a strong definition, as this row had one;
// other landed rows still define the symbol strongly.
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
template <> __declspec(noinline) bool CDefinitionManager::GetDef<CThingBaseDef>(long index, CDefPointer<const CThingBaseDef>* out) const
{
    if (index > 0) {
        CDefPointer<const CDefClassBase> def = GetPDefFromGlobalIndex(index);
        if (def.Get()) {
            out->SetDynamicCast(def);
            return true;
        }
    }
    return false;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif

class CThing { public:
    unsigned char  _pad00[0x8c];
    unsigned short DefIndex;                    // +0x8c
};
class CGameTimeManager { public:
    unsigned char _pad[0x14];
    long          m_day;                        // +0x14
};
class CWorld { public:
    unsigned char     _pad[0x1c];
    CGameTimeManager* m_pGameTimeManager;       // +0x1c
};

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;

// NF120 (PRIORITY q4270): the local SStockNode / CStockTreeBase / CStockTree / CStockMap stand-ins replaced by the shared STLport
//   std::map<long, CShopItem> (stlport/fable_map.h); its operator[] 0x00778280 is
//   ??A?$map@JVCShopItem@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCShopItem@@@std@@@3@@std@@QAEAAVCShopItem@@ABJ@Z (the spelling the
//   landed 0x00774730 / 0x00774D20 / 0x00775C60 and the self row bind).
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CRightHandedSet.h"
class CPersistContext;
// The virtual functions as both PDBs have them.
class CTCShop : public CTCBase { public:                      // vtable 0x0126A94C
    virtual ~CTCShop();   // the compiler's own in both PDBs; a call in the deleting destructor 0x007783D0, so its home 0x007783F0 is only declared here
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual bool IsComponentSerialisable() const;
    virtual void OnSerialise(CPersistContext&, bool);
    struct GoodsPlace { C3DVector pos; CRightHandedSet rhset; };   // Ego_r.pdb, 36 bytes
    long          StockState;                   // +0x0c
    CIntelligentPointer<CThingCreatureBase> PShopKeeper;   // +0x10
    std::vector<CIntelligentPointer<CThingCreatureBase> > Shoppers;   // +0x18
    bool          ShopKeeperAvailable;          // +0x24
    std::vector<GoodsPlace> GoodsPlaces;        // +0x28
    std::map<long, CShopItem> Stock;            // +0x34
    long          SpecialItem;                  // +0x40
    long          DaysSinceSpecialItemPlaced;   // +0x44
    long          DayLastChecked;               // +0x48
    long          GoldDonated;                  // +0x4c
    bool          StallLike;                    // +0x50
    unsigned long Alarm;                        // +0x54
    CTCShop(CThing& thing);
};

CTCShop::CTCShop(CThing& thing)
    : CTCBase(thing), StockState(1), SpecialItem(-1), DaysSinceSpecialItemPlaced(0), GoldDonated(0), StallLike(false),
      Alarm(0)
{
    CDefPointer<const CThingBaseDef> thingDef;
    GetDefinitionManager().GetDef(ParentThing->DefIndex, &thingDef);
    CDefPointer<const CShopDef> shopDef;
    if (thingDef->GetSubDef(&shopDef)) {
        shopDef->Test();
        for (std::vector<CShopItemDef>::const_iterator it = shopDef->DefaultStock.begin(); it != shopDef->DefaultStock.end(); ++it) {
            CShopItem& item = Stock[it->Type];
            item = it->Item;
            item.Quantity = Max(item.Quantity, item.MaxStock);
        }
    }
    DayLastChecked = GetWorld().m_pGameTimeManager->m_day - 30;
}
