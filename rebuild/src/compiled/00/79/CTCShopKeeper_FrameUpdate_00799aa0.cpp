// CTCShopKeeper::FrameUpdate() -- every 15th frame (staggered by the thing's unique id): take a new customer when one is needed, then repress or release the keeper's opinions as the village's hero-criminal state changes
// Leaf: FrameUpdate
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00799AA0, 206 bytes (plain `ret`); CTCShopKeeper vtable 0x0126C154 slot 9.
// Callees: CWorld::GetWorldFrame (static) @ 0x0049D870, _aullrem @ 0x00BFEBB0 (compiler helper), CTCShopKeeper::GetShopTC
// @ 0x00798F50, RequiresNewCustomer @ 0x007990C0, AcquireNewCustomer @ 0x00799900, RepressOpinions(bool) @ 0x007996B0, the
// interface LowerBound @ 0x0040F020, CTCVillageMember::GetPVillage const @ 0x007EE540, CTCVillage::IsHeroCriminal @ 0x0065BFCE.
// Layout: CThing UniqueID (unsigned __int64) +0x18, interface bitset +0x20 (0x23 = bit 3 of the second word), map +0x44;
// CTCShopKeeper RepressedOpinions +0x42; CTCShop StockState +0x0c.
// Shape: the id is read into a local before the frame call (`frame + id`, unsigned 64-bit remainder); HasTC + one-ternary
// GetTC on the re-read ParentThing; the flag byte is loaded once for both arms of the criminal test.
class CTCBase;
#define FABLE_RETAIL_CTHING
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CWorld { public:
    static long __fastcall GetFrame();                        // 0x0049D870
};
class CTCVillage { public:
    bool IsHeroCriminal();                              // 0x0065BFCE
};
class CTCVillageMember { public:
    CTCVillage* GetPVillage() const;                    // 0x007EE540
};
class CTCShop { public:
    unsigned char _pad00[0x0c];
    long StockState;                                    // +0x0c ESTOCK_STATE
};
// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared CTCBase (its engine header under the landed
// define block below, copied from the landed includer 00/75/CTCCameraPointDefinitionBase_CTCCameraPointDefinitionBase_0075c180.cpp). CTCShopKeeper stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"

class CTCShopKeeper : public CTCBase  {
    unsigned char _pad_0xc[0x42 - 0xc];   // NF484: the derived model's bytes from the end of its bases
 public:
    bool RepressedOpinions;                             // +0x42
    CTCShop* GetShopTC() const;                         // 0x00798F50
    bool RequiresNewCustomer();                         // 0x007990C0
    void RepressOpinions(bool repress);                 // 0x007996B0
    void AcquireNewCustomer();                          // 0x00799900
    void FrameUpdate();
};

void CTCShopKeeper::FrameUpdate()
{
    unsigned __int64 id = ParentThing->GetUniqueID();
    if ((CWorld::GetFrame() + id) % 15 == 0) {
        if (GetShopTC() && RequiresNewCustomer())
            AcquireNewCustomer();
        if (ParentThing->HasTC(TCI_VILLAGE_MEMBER)) {
            CTCVillage* village = ((CTCVillageMember*)((CTCVillageMember*)&ParentThing->GetTC(TCI_VILLAGE_MEMBER)))->GetPVillage();
            if (village) {
                if (village->IsHeroCriminal()) {
                    if (RepressedOpinions)
                        RepressOpinions(false);
                } else if (!RepressedOpinions && GetShopTC() && GetShopTC()->StockState == 0)
                    RepressOpinions(true);
            }
        }
    }
}