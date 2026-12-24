// CTCShop::OnCreate() -- no shopkeeper is available yet
// Leaf: ?OnCreate@CTCShop@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007720C0, 5 bytes, thiscall; slot 4 of the class table 0x0126A94C.
// Name: Ego_r.pdb and FableWin.pdb. Was "Clear".
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSHOP_VALIDSTOCK
#include "fable_string.h"
#include "engine/CTCShop.h"

void CTCShop::OnCreate()
{
    ShopKeeperAvailable = false;
}
