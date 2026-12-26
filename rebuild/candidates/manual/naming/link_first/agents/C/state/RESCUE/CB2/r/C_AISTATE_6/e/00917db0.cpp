// Leaf: ?GetBuilding@CAIStateGroup_CleanWork@@MAEPAVCThingBuilding@@XZ
// CAIStateGroup_CleanWork::GetBuilding() -- the creature's work building, except that a shopkeeper whose shop is missing, closed or flagged at +0x50 has none
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00917DB0, length 119 bytes (+ int3 padding).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x0040F020 (inlined GetInterface, interface 0x90 =
// CTCShopKeeper: bitset word 4 bit 16 -> `test dword ptr [eax+30h],10000h`), CTCShopKeeper::GetShopTC @ 0x00798F50,
// CTCShop::IsOpeningHours @ 0x00773950, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (the creature's building
// pointer at +0x170, re-reached through PBrain->Creature).
// Shape: the landed GetInterface out-parameter template inside the `if`; the shop is a named local (esi); the
// three disqualifying tests share one `return 0` (`xor eax,eax`) placed before the fall-through tail that returns
// the building pointer (the creature is re-read for it); the member is reached through an inline
// accessor returning the item (`lea ecx,[eax+170h]`; direct member access or a pointer-returning accessor
// gives `mov ecx ; add ecx`).
// Model: local (no engine header for this class).
// Naming (NF198, 2026-11-20, q12058): the local CTCShopKeeper::GetShopTC is const (?GetShopTC@CTCShopKeeper@@QBEPAVCTCShop@@XZ, the self row
//   0x00798F50 leaf and the PDB spelling); respelled in place, was the non-const QAE form.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_CLEAN_CTOR
#define FABLE_RETAIL_CTCSHOPKEEPER_SHOP
#define FABLE_RETAIL_CTHINGAICREATURE_HOMEBUILDING
#define FABLE_RETAIL_CTHINGAICREATURE_SAVE
#define FABLE_RETAIL_CTHINGAICREATURE_WORKBUILDING
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCShopKeeper.h"
#include "engine/CAIStateGroup_CleanWork.h"

inline CThingBuilding* CThingAICreature::GetWorkBuilding() const { return WorkBuilding.Get(); }
class CTCShop { public:
    unsigned char _pad[0x50];
    unsigned char m_bClosedDown;                // +0x50
    bool IsOpeningHours() const;                    // 0x00773950
};

CThingBuilding* CAIStateGroup_CleanWork::GetBuilding()
{
    CTCShopKeeper* shop_keeper;
    if (GetCreature().GetTC(&shop_keeper)) {
        CTCShop* shop = shop_keeper->GetShopTC();
        if (shop == 0 || !shop->IsOpeningHours() || shop->m_bClosedDown)
            return 0;
    }
    return GetCreature().GetWorkBuilding();
}
