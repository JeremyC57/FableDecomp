from b3 import *
from b17 import JD
J=JD.replace('#define FABLE_RETAIL_CTCPHYSICSBASE\n#define FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON\n','')
J=J[:J.index('#define FABLE_RETAIL_CTHINGAICREATURE')]+'%s'
wr('00773c00','''// CTCShop::SetStockState(ESTOCK_STATE state) -- on a change: stores it, tells the keeper's CTCShopKeeper to hold back opinions unless the shop has no stock, then renews the markers of the player's map
// Leaf: ?SetStockState@CTCShop@@QAEXW4ESTOCK_STATE@1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00773C00, 142 bytes (`ret 4`; the last call is a jump).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (three times), CVectorMap::LowerBound 0x0040F020 (GetTC expanded, 0x90), CTCShopKeeper::RepressOpinions 0x007996B0, CPlayerGui::UpdateMiniMapMarkers 0x004378C0.
// Data: CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass 0x013B8790.
// Classes: the shared headers; CTCShopKeeper is written here because engine/CTCShopKeeper.h does not declare RepressOpinions.
'''+J%'''#define FABLE_RETAIL_CTCSHOP_STOCKSTATE
#define FABLE_RETAIL_CPLAYERGUI
'''+'''#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCShop.h"
#include "engine/CPlayerGui.h"
class CTCShopKeeper { public:
    void RepressOpinions(bool repress);             // 0x007996B0
};

inline bool IS_THING_ALIVE(const CIntelligentPointer<CThingCreatureBase>& thing)
{
    if (thing.Get() != 0) {
        if (!thing->IsDead())
            return true;
    }
    return false;
}

void CTCShop::SetStockState(ESTOCK_STATE state)
{
    if (state != StockState) {
        StockState = state;
        if (IS_THING_ALIVE(PShopKeeper)) {
            CTCShopKeeper* keeper;
            if (PShopKeeper->GetTC(TCI_SHOP_KEEPER, &keeper))
                keeper->RepressOpinions(state != STOCKED_NO);
        }
        CPlayerGui::Get().UpdateMiniMapMarkers(false);
    }
}''')
