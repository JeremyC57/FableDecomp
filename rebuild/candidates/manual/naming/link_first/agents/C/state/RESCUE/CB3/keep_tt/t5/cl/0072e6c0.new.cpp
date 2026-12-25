// CTCActionUseBuyHouse::~CTCActionUseBuyHouse() -- buy-house action-use component dtor: leave the global-update TC list, release the buy-house def, then the inline ~CTCActionUseBase (its action-use def) and ~CTCBase
// Leaf: ??1CTCActionUseBuyHouse@@UAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x0072E6C0.
// Identity: Ego_r.pdb ??1CTCActionUseBuyHouse@@UAE@XZ; base CTCActionUseBase (PActionUseDef +0xc, Usable +0x10, implicit dtor),
//   own PDef CDefPointer<const CBuyHouseDef> +0x14.
// Shape: `RemoveFromGlobalTCs();` then the def pointers released in reverse order and ~CTCBase.
#define FABLE_RETAIL_VT_CTCACTIONUSEBASE
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
#include "engine/CTCActionUseBase.h"
#include "engine/CTCActionUseBuyHouse.h"
class CCharString; class CThing;

class CActionUseDef;
class CBuyHouseDef;


enum EHouseQuestion { };

FABLE_STATIC_ASSERT(sizeof(CTCActionUseBuyHouse) == 0x20);

CTCActionUseBuyHouse::~CTCActionUseBuyHouse()
{
    RemoveFromGlobalTCs();
}